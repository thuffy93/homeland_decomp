"""Minimal GameCube DOL reader/writer for Homeland's main.dol string patching.

main.dol has no relocation table, so references to a string are found by
scanning: aligned 32-bit pointer words in data sections, and lis/addi (or
lis/ori) pairs and r13/r2 small-data references in code.
"""

import struct

TEXT_SLOTS = range(0, 7)
DATA_SLOTS = range(7, 18)

# Homeland GHEE91 specifics (see docs/game/translation.md).
SDA_BASE = 0x804DD320    # r13
SDA2_BASE = 0x804E1020   # r2
ARENA_LO = 0x804EC780    # __ArenaLo
ARENA_LO_PAIR = 0x8004B484  # OSInit: lis r3, __ArenaLo@ha; addi r3, r3, __ArenaLo@l
STACK_ARENA_PAIR = 0x8004B4BC  # OSInit debug path: lis/addi _stack_addr, rounded up to 32
BOOTINFO_ARENA_BNE = 0x8004B480  # OSInit: bne -> use BootInfo->arenaLo instead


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
        """Make every OSInit path start the heap at value (32-byte aligned).

        OSInit picks the arena start three ways: BootInfo->arenaLo if set,
        else __ArenaLo; then, if the BI2 debug flag is < 2 (as Dolphin and
        retail boots leave it), _stack_addr rounded up. That last one is
        below the new section, so all three are redirected to value."""
        if self.u32(STACK_ARENA_PAIR) != 0x3C60804F or self.u32(STACK_ARENA_PAIR + 4) != 0x3863A780 \
                or self.u32(BOOTINFO_ARENA_BNE) != 0x40820010:
            raise ValueError("unexpected OSInit arena code; wrong main.dol?")
        lo = value & 0xFFFF
        ha = ((value >> 16) + (1 if lo & 0x8000 else 0)) & 0xFFFF
        for pair in (ARENA_LO_PAIR, STACK_ARENA_PAIR):
            self.write_u32(pair, 0x3C600000 | ha)
            self.write_u32(pair + 4, 0x38630000 | lo)
        self.write_u32(BOOTINFO_ARENA_BNE, 0x60000000)  # nop: always use our constant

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


# --- ASCII support for the bitmap font ------------------------------------
#
# fn_8002E5A0 (main, Font) maps a Shift-JIS character to a glyph cell in the
# game's own bitmap font (all.bin entry 15175, used by speech balloons). It
# only looks up two-byte characters; any single byte draws as a blank cell,
# so plain-ASCII English shows up as an empty balloon. The patch below sends
# printable ASCII through the same lookup as its full-width equivalent
# (A -> Ａ) and advances the text pointer by one byte instead of two.

FONT_SINGLE_BRANCH = 0x8002E654   # beq .L_8002E6FC  (single byte -> blank glyph)
FONT_SINGLE_ORIG = 0x418200A8
FONT_LOOKUP_LOOP = 0x8002E6E8     # glyph table search; expects r7 = code, r4 = 0
FONT_DOUBLE_CONT = 0x8002E658     # original double-byte path
FONT_DEFAULT = 0x8002E6FC         # blank-glyph path
FONT_ADVANCE = 0x8002E6B8         # addi r26, r26, 2  (after a glyph is found)
FONT_ADVANCE_ORIG = 0x3B5A0002


def _b(pc, target):
    return 0x48000000 | ((target - pc) & 0x03FFFFFC)


def _ascii_to_sjis(c):
    special = {0x20: 0x8140, 0x22: 0x8168, 0x27: 0x8166, 0x2D: 0x817C, 0x5C: 0x815F,
               0x7E: 0x8160}
    if c in special:
        return special[c]
    try:
        return int.from_bytes(chr(c + 0xFEE0).encode("cp932"), "big")
    except UnicodeEncodeError:
        return 0x8140


def ascii_font_patch(dol: "Dol", base):
    """Patch fn_8002E5A0 and return the code+table blob to load at base."""
    if dol.u32(FONT_SINGLE_BRANCH) != FONT_SINGLE_ORIG or dol.u32(FONT_ADVANCE) != FONT_ADVANCE_ORIG:
        raise ValueError("unexpected code in the font lookup; wrong or already patched main.dol?")
    cave1 = base
    code = []

    def emit(ins):
        code.append(ins)

    def pc():
        return base + 4 * len(code)

    # cave1: reached instead of "beq blank" with cr0 from clrlwi. r3 (1 = two-byte)
    emit(0x41820008)                              # beq +8         (single byte)
    emit(_b(pc(), FONT_DOUBLE_CONT))              # b double-byte path
    emit(0x281F0020)                              # cmplwi r31, 0x20
    i_blt = len(code); emit(0)                    # blt default
    emit(0x281F007E)                              # cmplwi r31, 0x7e
    i_bgt = len(code); emit(0)                    # bgt default
    i_lis = len(code); emit(0)                    # lis r7, table@ha
    i_addi = len(code); emit(0)                   # addi r7, r7, table@l
    emit(0x389FFFE0)                              # addi r4, r31, -0x20
    emit(0x5484083C)                              # slwi r4, r4, 1
    emit(0x7CE7222E)                              # lhzx r7, r7, r4
    emit(0x38800000)                              # li r4, 0
    emit(_b(pc(), FONT_LOOKUP_LOOP))              # b lookup loop
    default = pc()
    emit(_b(pc(), FONT_DEFAULT))                  # default: b blank-glyph path
    # cave2: replaces "addi r26, r26, 2" after a glyph is found
    cave2 = pc()
    emit(0x3B5A0001)                              # addi r26, r26, 1
    emit(0x281F0080)                              # cmplwi r31, 0x80
    emit(0x41800008)                              # blt +8
    emit(0x3B5A0001)                              # addi r26, r26, 1
    emit(_b(pc(), FONT_ADVANCE + 4))              # b back

    code[i_blt] = 0x41800000 | ((default - (base + 4 * i_blt)) & 0xFFFC)
    code[i_bgt] = 0x41810000 | ((default - (base + 4 * i_bgt)) & 0xFFFC)
    table = base + 4 * len(code)
    lo = table & 0xFFFF
    ha = ((table >> 16) + (1 if lo & 0x8000 else 0)) & 0xFFFF
    code[i_lis] = 0x3CE00000 | ha
    code[i_addi] = 0x38E70000 | lo

    blob = struct.pack(f">{len(code)}I", *code)
    blob += struct.pack(">95H", *(_ascii_to_sjis(c) for c in range(0x20, 0x7F)))
    blob += b"\0" * (-len(blob) % 4)

    dol.write_u32(FONT_SINGLE_BRANCH, _b(FONT_SINGLE_BRANCH, cave1))
    dol.write_u32(FONT_ADVANCE, _b(FONT_ADVANCE, cave2))
    return blob


# --- Lower-case letters on the soft keyboard ------------------------------
#
# The name/chat soft keyboard is a phone-style multi-tap pad. Each key's
# cycle is a list of 2-byte characters ending in a zero unit, reached through
# a pointer table (the first at 0x800E2C58; a second, similar one at
# 0x800E2C98). In ABC mode the letter keys cycle through upper-case
# full-width letters only. This repoints the eight letter keys of the first
# table to cycles that continue into lower case (ＡＢＣ -> ＡＢＣａｂｃ).

KEYBOARD_TABLE = 0x800E2C58
KEYBOARD_LETTER_KEYS = {  # pointer word address -> original cycle
    0x800E2C60: "ＡＢＣ", 0x800E2C64: "ＤＥＦ", 0x800E2C6C: "ＧＨＩ", 0x800E2C70: "ＪＫＬ",
    0x800E2C74: "ＭＮＯ", 0x800E2C7C: "ＰＱＲＳ", 0x800E2C80: "ＴＵＶ", 0x800E2C84: "ＷＸＹＺ",
}


def keyboard_patch(dol: "Dol", base):
    """Return the new cycle strings (to load at base) and repoint the keys."""
    blob = bytearray()
    for word, upper in KEYBOARD_LETTER_KEYS.items():
        cur = dol.u32(word)
        if dol.read(cur, len(upper.encode("cp932"))) != upper.encode("cp932"):
            raise ValueError(f"unexpected keyboard cycle at {word:#x}; wrong main.dol?")
        lower = "".join(chr(ord(c) + 0x20) for c in upper)  # Ａ (FF21) -> ａ (FF41)
        while len(blob) % 4:
            blob.append(0)
        dol.write_u32(word, base + len(blob))
        blob += (upper + lower).encode("cp932") + b"\0\0"
    while len(blob) % 4:
        blob.append(0)
    return bytes(blob)


def patch_pair(dol: Dol, lis_addr, lo_addr, op, value):
    """Rewrite a lis/addi (op 14) or lis/ori (op 24) pair to form value."""
    lo = value & 0xFFFF
    hi = (value >> 16) + (1 if (op == 14 and lo & 0x8000) else 0)
    ins = dol.u32(lis_addr)
    dol.write_u32(lis_addr, (ins & 0xFFFF0000) | (hi & 0xFFFF))
    ins = dol.u32(lo_addr)
    dol.write_u32(lo_addr, (ins & 0xFFFF0000) | lo)
