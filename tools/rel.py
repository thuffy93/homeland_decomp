"""Minimal GameCube REL (version 1-3) reader for string repointing.

Parses the header, section table, import table and relocation lists, keeping
the file offset of each relocation entry so it can be edited in place.
"""

import struct

R_PPC_ADDR32 = 1
R_PPC_ADDR16_LO = 4
R_PPC_ADDR16_HI = 5
R_PPC_ADDR16_HA = 6
R_DOLPHIN_NOP = 201
R_DOLPHIN_SECTION = 202
R_DOLPHIN_END = 203
DATA_RELOCS = (R_PPC_ADDR32, R_PPC_ADDR16_LO, R_PPC_ADDR16_HI, R_PPC_ADDR16_HA)


class Reloc:
    __slots__ = ("pos", "type", "target_sec", "addend", "src_sec", "src_off", "module")

    def __init__(self, pos, rtype, target_sec, addend, src_sec, src_off, module):
        self.pos = pos            # file offset of the 8-byte entry
        self.type = rtype
        self.target_sec = target_sec
        self.addend = addend
        self.src_sec = src_sec
        self.src_off = src_off
        self.module = module      # module id the entry targets


class Rel:
    def __init__(self, data: bytes):
        self.data = data
        (self.id, _, _, self.num_sections, self.section_info, self.name_off, self.name_size,
         self.version, self.bss_size, self.rel_off, self.imp_off, self.imp_size) = \
            struct.unpack_from(">12I", data, 0)
        if self.version >= 3:
            self.fix_size = struct.unpack_from(">I", data, 0x48)[0]
        self.sections = []  # (file offset, size, executable)
        for i in range(self.num_sections):
            off, size = struct.unpack_from(">II", data, self.section_info + 8 * i)
            self.sections.append((off & ~1, size, bool(off & 1)))
        self.imports = [struct.unpack_from(">II", data, self.imp_off + 8 * i)
                        for i in range(self.imp_size // 8)]
        self.relocs = []
        for module, off in self.imports:
            self._read_list(module, off)

    def _read_list(self, module, pos):
        d = self.data
        sec = None
        cur = 0
        while True:
            delta, rtype, target, addend = struct.unpack_from(">HBBI", d, pos)
            if rtype == R_DOLPHIN_END:
                return
            cur += delta
            if rtype == R_DOLPHIN_SECTION:
                sec = target
                cur = 0
            elif rtype != R_DOLPHIN_NOP:
                self.relocs.append(Reloc(pos, rtype, target, addend, sec, cur, module))
            pos += 8

    def section_bytes(self, i):
        off, size, _ = self.sections[i]
        return self.data[off:off + size] if off else b""

    def self_relocs(self):
        return [r for r in self.relocs if r.module == self.id]

    def append_to_section(self, sec, payload: bytes) -> bytes:
        """New file with payload appended to section sec (which must be the
        last section stored before the import/relocation tables), and the
        tables and header offsets shifted to match. Returns new bytes; the
        caller patches relocation entries afterwards (their positions move
        by the same delta when they lie after the insertion point)."""
        off, size, _ = self.sections[sec]
        end = off + size
        if end > self.imp_off or end > self.rel_off:
            raise ValueError("section is not directly before the import/relocation tables")
        for i, (o, s, _) in enumerate(self.sections):
            if o and i != sec and o >= end:
                raise ValueError(f"section {i} is stored after section {sec}")
        pad = (-(len(payload)) % 8)
        payload = payload + b"\0" * pad
        delta = len(payload)
        d = bytearray(self.data[:end] + payload + self.data[end:])

        def shift(field_off):
            v = struct.unpack_from(">I", d, field_off)[0]
            if v >= end:
                struct.pack_into(">I", d, field_off, v + delta)

        shift(0x24)  # relOffset
        shift(0x28)  # impOffset
        if self.version >= 3:
            shift(0x48)  # fixSize
        struct.pack_into(">I", d, self.section_info + 8 * sec + 4, size + delta)
        imp_off = self.imp_off + delta if self.imp_off >= end else self.imp_off
        for i in range(len(self.imports)):
            shift(imp_off + 8 * i + 4)
        return bytes(d), end, delta
