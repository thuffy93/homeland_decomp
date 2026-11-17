"""Minimal GameCube DOL reader/writer for Homeland's main.dol string patching.

main.dol has no relocation table, so references to a string are found by
scanning: aligned 32-bit pointer words in data sections, and lis/addi (or
lis/ori) pairs and r13/r2 small-data references in code.
"""

import struct

TEXT_SLOTS = range(0, 7)
DATA_SLOTS = range(7, 18)

# Homeland GHEE91 specifics (see docs/translation.md).
SDA_BASE = 0x804DD320    # r13
SDA2_BASE = 0x804E1020   # r2
ARENA_LO = 0x804EC780    # __ArenaLo
ARENA_LO_PAIR = 0x8004B484  # OSInit: lis r3, __ArenaLo@ha; addi r3, r3, __ArenaLo@l


class Dol:
    def __init__(self, data: bytes):
        self.data = bytearray(data)
        h = struct.unpack_from(">18I18I18I", data, 0)
        self.offsets, self.addrs, self.sizes = list(h[0:18]), list(h[18:36]), list(h[36:54])
        self.bss_addr, self.bss_size, self.entry = struct.unpack_from(">III", data, 0xD8)

    def sections(self, slots=range(18)):
        for i in slots:
            if self.sizes[i]:
                yield i, self.offsets[i], self.addrs[i], self.sizes[i]

    def file_offset(self, addr, size=1):
        for _, o, a, s in self.sections():
            if a <= addr and addr + size <= a + s:
                return o + addr - a
        return None

    def read(self, addr, size):
        o = self.file_offset(addr, size)
        return None if o is None else bytes(self.data[o:o + size])

    def u32(self, addr):
        return struct.unpack(">I", self.read(addr, 4))[0]

    def write_u32(self, addr, value):
        o = self.file_offset(addr, 4)
        struct.pack_into(">I", self.data, o, value)

    def data_range(self, addr):
        """(start, end) of the data section holding addr, or None."""
        for _, _, a, s in self.sections(DATA_SLOTS):
            if a <= addr < a + s:
                return a, a + s
        return None

    def pointer_words(self):
        """{target address: [address of word]} for aligned words in data
        sections whose value lands inside a data section."""
        out = {}
        for _, o, a, s in self.sections(DATA_SLOTS):
            for k in range(0, s - 3, 4):
                v = struct.unpack_from(">I", self.data, o + k)[0]
                if 0x80000000 <= v < 0x81800000 and self.data_range(v):
                    out.setdefault(v, []).append(a + k)
        return out

    def code_refs(self):
        """{address: [(kind, insn_addr, extra)]} for address-forming code:
        ('pair', lis_addr, lo_addr) and ('sda', insn_addr, base_reg)."""
        out = {}
        for _, o, a, s in self.sections(TEXT_SLOTS):
            last_lis = {}  # reg -> (insn index, imm)
            for k in range(0, s, 4):
                ins = struct.unpack_from(">I", self.data, o + k)[0]
                op = ins >> 26
                rd = (ins >> 21) & 31
                ra = (ins >> 16) & 31
                imm = ins & 0xFFFF
                here = a + k
                if op == 15 and ra == 0:  # lis rd, imm
                    last_lis[rd] = (k, imm)
                    continue
                if op in (14, 24, 32, 34, 36, 38, 40, 44, 48, 52):  # addi ori lwz lbz stw stb lhz sth lfs stfs
                    if ra in (2, 13):
                        base = SDA_BASE if ra == 13 else SDA2_BASE
                        sv = imm - 0x10000 if imm & 0x8000 else imm
                        out.setdefault((base + sv) & 0xFFFFFFFF, []).append(("sda", here, ra))
                    elif ra in last_lis and k - last_lis[ra][0] <= 64 and op in (14, 24):
                        hi = last_lis[ra][1] << 16
                        lo = imm if op == 24 else (imm - 0x10000 if imm & 0x8000 else imm)
                        tgt = (hi + lo) & 0xFFFFFFFF if op == 14 else hi | imm
                        out.setdefault(tgt, []).append(("pair", a + last_lis[ra][0], here, op))
                if op in (14, 24) and rd in last_lis and rd != ra:
                    last_lis.pop(rd, None)  # rd overwritten
                if op == 18 or op == 16 or op == 19:  # branches end a basic block
                    last_lis.clear()
        return out

    def arena_lo(self):
        hi = self.u32(ARENA_LO_PAIR)
        lo = self.u32(ARENA_LO_PAIR + 4)
        if hi >> 16 != 0x3C60 or lo >> 16 != 0x3863:
            raise ValueError("unexpected code at the OSInit __ArenaLo pair; wrong main.dol?")
        v = ((hi & 0xFFFF) << 16) + ((lo & 0xFFFF) - 0x10000 if lo & 0x8000 else lo & 0xFFFF)
        return v & 0xFFFFFFFF

    def set_arena_lo(self, value):
        lo = value & 0xFFFF
        ha = ((value >> 16) + (1 if lo & 0x8000 else 0)) & 0xFFFF
        self.write_u32(ARENA_LO_PAIR, 0x3C600000 | ha)
        self.write_u32(ARENA_LO_PAIR + 4, 0x38630000 | lo)

    def add_data_section(self, addr, payload: bytes):
        """Append payload as a new data section loaded at addr."""
        slot = next((i for i in DATA_SLOTS if self.sizes[i] == 0), None)
        if slot is None:
            raise ValueError("no free DOL data section slot")
        payload = payload + b"\0" * (-len(payload) % 32)
        while len(self.data) % 32:
            self.data.append(0)
        self.offsets[slot] = len(self.data)
        self.addrs[slot] = addr
        self.sizes[slot] = len(payload)
        self.data += payload
        struct.pack_into(">18I18I18I", self.data, 0, *self.offsets, *self.addrs, *self.sizes)
        return slot, len(payload)


def patch_pair(dol: Dol, lis_addr, lo_addr, op, value):
    """Rewrite a lis/addi (op 14) or lis/ori (op 24) pair to form value."""
    lo = value & 0xFFFF
    hi = (value >> 16) + (1 if (op == 14 and lo & 0x8000) else 0)
    ins = dol.u32(lis_addr)
    dol.write_u32(lis_addr, (ins & 0xFFFF0000) | (hi & 0xFFFF))
    ins = dol.u32(lo_addr)
    dol.write_u32(lo_addr, (ins & 0xFFFF0000) | lo)
