#!/usr/bin/env python3
"""Dump, disassemble and reinsert text in Homeland CNDY event scripts.

CNDY scripts are all.bin entries (see docs/disc_layout.md). Layout, all
big-endian, from the alone loader fn_2_119C28 and chunk parser fn_2_11E11C:

    "CNDY"
    u32 sym_count, u32 sym_size, char syms[sym_size]      NUL-terminated names
    u8  sym_hash[sym_count] (padded to 4)                 sorted ascending
    u32 sym_offset[sym_count]                             offsets into syms
    u32 str_count                                         distinct referenced strings
    u32 str_size, char strs[str_size]                     Shift-JIS, padded to 4
    u32 chunk_count (<= 0xC0), u32 chunk_size[]           low 16 bits used
    chunks: u32 name, parent, f0c,
            nA, u32[nA],
            nB, {sym, argc, code_off}[nB],
            mbase, nM, {sym, argc, code_off}[nM],
            code_size, u8 code[code_size]

Bytecode: a 1-byte opcode (< 0x3F) followed by operands, per the table in
alone .rodata 0x2CF04 (b = u8, s = u16, i/v = u32). Ops 0x13-0x15 are also
followed by u8 n and n u32 values.

Values are tagged u32s. A string is ((base + strs_offset) << 2) | 3, where
base = 1000000 for ordinary scripts and 0 for the global script (which is
loaded into a fixed slot and resolves ids < 1000000). 0xFFFFFFFF is nil.
Strings appear only as op 0x01 operands and in the 0x13-0x15 arrays, so text
can change length freely: rebuild strs and rewrite those values. Code,
chunk sizes and jump offsets are untouched.

Text encoding in dumps: Shift-JIS decoded to Unicode, plus tags
    {FE:xx} {FD:xx}  control code + 1 arg byte (FE args look like waits)
    {xx}             any other byte that doesn't round-trip as text,
                     including literal '{', '\\', tab and control bytes
In strings.tsv a newline is written as \\n.

Usage:
  tools/cndy.py dump OUTDIR [--iso ISO] [INPUT ...]
      Writes OUTDIR/<id>.txt per script and OUTDIR/strings.tsv
      (script, offset, text). Only strings the bytecode references are
      listed, keyed by their offset in strs. With no INPUT (.cndy files or
      directories of them), scripts are read from all.bin on the ISO.
  tools/cndy.py insert TSV OUTDIR [--iso ISO] [INPUT ...]
      Applies the text in TSV (same columns as dump) and writes rebuilt
      <id>.cndy files to OUTDIR for every script whose text changed.
  tools/cndy.py dis FILE.cndy
      Disassembles a script.
"""

import argparse
import csv
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

LOCAL = 1000000
STR_LIMIT = 0x500000
NIL = 0xFFFFFFFF
# The global script is loaded into a fixed buffer (alone fn_2_119E78: 0x50000 - 0x2800);
# fn_2_119C28 hangs if the contents exceed it.
GLOBAL_BUFFER = 0x4D800
# Whatever buffer local scripts use must hold the largest original one (entry 06859).
LARGEST_LOCAL = 0x1B408

# Operand formats per opcode (alone .rodata 0x2CF04).
FMT = (["", "v", "", "", "", "b", "b", "b", "b", "b", "", "", "b", "b", "", "bs", "bs",
        "", "", "b", "b", "b"]
       + [""] * 15 + ["i", "i", "i", "ib", "ib", "iib", "ib", "ib", "ib", "b"]
       + [""] * 15 + ["b"])
assert len(FMT) == 0x3F
SIZE = {"b": 1, "s": 2, "i": 4, "v": 4}
INLINE_ARRAY = (0x13, 0x14, 0x15)


def u32(d, p):
    return struct.unpack_from(">I", d, p)[0]


def symhash(name: bytes) -> int:
    h = 0
    for c in name:
        h = h * 0x53 + c
        h = (h ^ (h >> 8)) & 0xFF
    return h


class Cndy:
    def __init__(self, data: bytes):
        if data[:4] != b"CNDY":
            raise ValueError("not a CNDY file")
        self.data = d = data
        p = 4
        n = u32(d, p)
        size = u32(d, p + 4)
        p += 8
        self.sym_blob = d[p:p + size]
        p += size
        self.sym_hash = d[p:p + n]
        p += (n + 3) & ~3
        self.sym_offset = struct.unpack_from(f">{n}I", d, p)
        p += 4 * n
        self.str_header = p
        self.str_count = u32(d, p)
        size = u32(d, p + 4)
        p += 8
        self.str_start = p
        self.str_blob = d[p:p + size]
        p += size
        nc = u32(d, p)
        p += 4
        if nc > 0xC0:
            raise ValueError(f"chunk count {nc:#x} > 0xC0")
        sizes = [u32(d, p + 4 * i) & 0xFFFF for i in range(nc)]
        p += 4 * nc
        self.chunks = []
        for cs in sizes:
            self.chunks.append(self._chunk(p, cs))
            p += cs
        if p != len(d):
            raise ValueError(f"parsed {p:#x} bytes, file is {len(d):#x}")
        self.base = self._detect_base()

    def _chunk(self, p, size):
        d = self.data
        q = p

        def rd():
            nonlocal q
            v = u32(d, q)
            q += 4
            return v

        c = {"name": rd(), "parent": rd(), "f0c": rd()}
        n = rd()
        c["A"] = [u32(d, q + 4 * i) for i in range(n)]
        q += 4 * n
        n = rd()
        c["B"] = [struct.unpack_from(">III", d, q + 12 * i) for i in range(n)]
        q += 12 * n
        c["mbase"] = rd()
        n = rd()
        c["M"] = [struct.unpack_from(">III", d, q + 12 * i) for i in range(n)]
        q += 12 * n
        c["code_size"] = rd()
        c["code"] = q
        if q + c["code_size"] != p + size:
            raise ValueError(f"chunk at {p:#x}: code doesn't end at chunk end")
        return c

    def walk(self, c):
        """Yield (pc, opcode, [(file_offset, size, value), ...]) for a chunk."""
        d = self.data
        pc = c["code"]
        end = pc + c["code_size"]
        while pc < end:
            op = d[pc]
            at = pc - c["code"]
            pc += 1
            if op >= len(FMT):
                raise ValueError(f"bad opcode {op:#x} at {at:#x}")
            ops = []
            for ch in FMT[op]:
                n = SIZE[ch]
                ops.append((pc, n, int.from_bytes(d[pc:pc + n], "big")))
                pc += n
            if op in INLINE_ARRAY:
                cnt = d[pc]
                ops.append((pc, 1, cnt))
                pc += 1
                for _ in range(cnt):
                    ops.append((pc, 4, u32(d, pc)))
                    pc += 4
            yield at, op, ops
        if pc != end:
            raise ValueError(f"overran chunk end by {pc - end}")

    def values(self):
        """Yield (file_offset, value) for every tagged-value operand."""
        for c in self.chunks:
            for _, op, ops in self.walk(c):
                if op == 0x01:
                    yield ops[0][0], ops[0][2]
                elif op in INLINE_ARRAY:
                    for foff, _, v in ops[2:]:
                        yield foff, v

    def _detect_base(self):
        idx = [v >> 2 for _, v in self.values() if v & 3 == 3 and v != NIL]
        return 0 if idx and all(i < LOCAL for i in idx) else LOCAL

    def str_target(self, v):
        """strs offset for a tagged value referencing this file's strings."""
        if v & 3 != 3 or v == NIL:
            return None
        i = v >> 2
        if self.base == LOCAL and LOCAL <= i < STR_LIMIT:
            return i - LOCAL
        if self.base == 0 and i < LOCAL:
            return i
        return None

    def string_sites(self):
        """[(file_offset_of_value, strs_offset)] for every string reference."""
        out = []
        for foff, v in self.values():
            o = self.str_target(v)
            if o is not None:
                out.append((foff, o))
        return out

    def cstr(self, o):
        return self.str_blob[o:self.str_blob.index(b"\0", o)]

    def symname(self, sid):
        if sid == NIL:
            return "-"
        if sid >= LOCAL:
            o = sid - LOCAL
            return self.sym_blob[o:self.sym_blob.index(b"\0", o)].decode("cp932", "replace")
        return f"g:{sid:#x}"

    def rebuild(self, texts: dict) -> bytes:
        """New file with strings replaced. texts maps strs offset -> bytes."""
        sites = self.string_sites()
        olds = sorted({o for _, o in sites})
        blob = bytearray()
        remap = {}
        for o in olds:
            s = texts.get(o, self.cstr(o))
            if b"\0" in s:
                raise ValueError(f"string at {o:#x} contains NUL")
            remap[o] = len(blob)
            blob += s + b"\0"
        while len(blob) % 4:
            blob += b"\0"
        out = bytearray(self.data)
        for foff, o in sites:
            struct.pack_into(">I", out, foff, ((self.base + remap[o]) << 2) | 3)
        head = out[:self.str_header]
        tail = out[self.str_start + len(self.str_blob):]
        return bytes(head + struct.pack(">II", len(olds), len(blob)) + blob + tail)


# --- text encoding -------------------------------------------------------

def is_lead(c):
    return 0x81 <= c <= 0x9F or 0xE0 <= c <= 0xFC


def decode(raw: bytes) -> str:
    out = []
    i = 0
    while i < len(raw):
        c = raw[i]
        if c in (0xFD, 0xFE) and i + 1 < len(raw):
            out.append(f"{{{c:02X}:{raw[i + 1]:02X}}}")
            i += 2
            continue
        if is_lead(c) and i + 1 < len(raw):
            pair = raw[i:i + 2]
            try:
                ch = pair.decode("cp932")
                if ch.encode("cp932") == pair:
                    out.append(ch)
                    i += 2
                    continue
            except UnicodeError:
                pass
        if c == 0x0A or (0x20 <= c < 0x7F and c not in (0x7B, 0x5C)) or 0xA1 <= c <= 0xDF:
            out.append(raw[i:i + 1].decode("cp932"))
        else:
            out.append(f"{{{c:02X}}}")
        i += 1
    return "".join(out)


TAG = re.compile(r"\{(F[DE]):([0-9A-Fa-f]{2})\}|\{([0-9A-Fa-f]{2})\}")


def encode(text: str) -> bytes:
    out = bytearray()
    pos = 0
    for m in TAG.finditer(text):
        out += text[pos:m.start()].encode("cp932")
        if m.group(1):
            out += bytes([int(m.group(1), 16), int(m.group(2), 16)])
        else:
            out.append(int(m.group(3), 16))
        pos = m.end()
    out += text[pos:].encode("cp932")
    return bytes(out)


def tsv_escape(s):
    return s.replace("\n", "\\n")


def tsv_unescape(s):
    return s.replace("\\n", "\n")


# --- inputs --------------------------------------------------------------

def iter_inputs(paths):
    files = []
    for p in paths:
        if os.path.isdir(p):
            files += sorted(glob.glob(os.path.join(p, "*.cndy")))
        else:
            files.append(p)
    for f in files:
        with open(f, "rb") as fh:
            yield os.path.splitext(os.path.basename(f))[0], fh.read()


def iter_iso(iso):
    from allbin import DEFAULT_ISO, ENTRY_COUNT, Source, load_index
    src = Source(iso=iso or DEFAULT_ISO)
    offsets, _ = load_index(src)
    for i in range(ENTRY_COUNT):
        off, size = offsets[i], offsets[i + 1] - offsets[i]
        if src.entry(off, 4) == b"CNDY":
            yield f"{i:05d}", src.entry(off, size)


def scripts(args):
    return iter_inputs(args.inputs) if args.inputs else iter_iso(args.iso)


# --- commands ------------------------------------------------------------

def cmd_dump(args):
    os.makedirs(args.outdir, exist_ok=True)
    nscripts = nstrings = 0
    with open(os.path.join(args.outdir, "strings.tsv"), "w", newline="", encoding="utf-8") as tf:
        tsv = csv.writer(tf, delimiter="\t", lineterminator="\n", quoting=csv.QUOTE_NONE,
                         escapechar=None, quotechar=None)
        tsv.writerow(["script", "offset", "text"])
        for name, data in scripts(args):
            c = Cndy(data)
            nscripts += 1
            syms = sorted(zip(c.sym_offset, c.sym_hash))
            lines = [f"# {name}.cndy  ({'global' if c.base == 0 else 'local'} script, "
                     f"{len(c.chunks)} chunks)",
                     "# symbols: " + " ".join(c.symname(LOCAL + o) for o, _ in syms), ""]
            for o in sorted({o for _, o in c.string_sites()}):
                text = decode(c.cstr(o))
                nstrings += 1
                lines += [f"[{o:#06x}]", text, ""]
                tsv.writerow([name, f"{o:#x}", tsv_escape(text)])
            with open(os.path.join(args.outdir, f"{name}.txt"), "w", encoding="utf-8") as fh:
                fh.write("\n".join(lines))
    print(f"dumped {nstrings} strings from {nscripts} scripts to {args.outdir}")


def read_tsv(path):
    edits = {}
    with open(path, encoding="utf-8", newline="") as fh:
        rows = csv.reader(fh, delimiter="\t", quoting=csv.QUOTE_NONE)
        header = next(rows)
        if header[:3] != ["script", "offset", "text"]:
            raise SystemExit(f"{path}: expected header script/offset/text")
        for n, row in enumerate(rows, 2):
            if not row:
                continue
            if len(row) != 3:
                raise SystemExit(f"{path}:{n}: expected 3 columns, got {len(row)}")
            try:
                raw = encode(tsv_unescape(row[2]))
            except UnicodeEncodeError as e:
                raise SystemExit(f"{path}:{n}: can't encode as Shift-JIS: {e}")
            edits.setdefault(row[0], {})[int(row[1], 0)] = raw
    return edits


def cmd_insert(args):
    edits = read_tsv(args.tsv)
    os.makedirs(args.outdir, exist_ok=True)
    written = 0
    seen = set()
    for name, data in scripts(args):
        if name not in edits:
            continue
        seen.add(name)
        c = Cndy(data)
        mine = edits[name]
        valid = {o for _, o in c.string_sites()}
        bad = sorted(set(mine) - valid)
        if bad:
            raise SystemExit(f"{name}: offsets not referenced by the script: "
                             + ", ".join(f"{o:#x}" for o in bad[:5]))
        changed = {o: s for o, s in mine.items() if s != c.cstr(o)}
        if not changed:
            continue
        new = c.rebuild(changed)
        check = Cndy(new)  # must re-parse and walk
        for (_, o_old), (_, o_new) in zip(c.string_sites(), check.string_sites()):
            if check.cstr(o_new) != changed.get(o_old, c.cstr(o_old)):
                raise SystemExit(f"{name}: verification failed at {o_old:#x}")
        if c.base == 0 and len(new) > GLOBAL_BUFFER:
            raise SystemExit(f"{name}: {len(new):#x} bytes exceeds the global script buffer "
                             f"({GLOBAL_BUFFER:#x}); the loader would hang")
        if c.base != 0 and len(new) > LARGEST_LOCAL:
            print(f"warning: {name} is {len(new):#x} bytes, larger than any original local "
                  f"script ({LARGEST_LOCAL:#x}); it may not fit the loader's buffer", file=sys.stderr)
        with open(os.path.join(args.outdir, f"{name}.cndy"), "wb") as fh:
            fh.write(new)
        written += 1
    missing = sorted(set(edits) - seen)
    if missing:
        print(f"warning: no script found for {', '.join(missing[:5])}", file=sys.stderr)
    print(f"wrote {written} changed scripts to {args.outdir}")


def cmd_dis(args):
    with open(args.file, "rb") as fh:
        c = Cndy(fh.read())
    print(f"; {'global' if c.base == 0 else 'local'} script")
    for ch in c.chunks:
        print(f"class {c.symname(ch['name'])} parent={c.symname(ch['parent'])} "
              f"f0c={ch['f0c']:#x} mbase={ch['mbase']:#x}")
        for label, table in (("field", ch["B"]), ("method", ch["M"])):
            for sym, argc, off in table:
                print(f"  {label} {c.symname(sym)} argc={argc} @{off:#x}")
        for at, op, ops in c.walk(ch):
            s = " ".join(f"{v:#x}" for _, _, v in ops)
            note = ""
            if op == 0x01 or op in INLINE_ARRAY:
                for _, n, v in ops:
                    o = c.str_target(v) if n == 4 else None
                    if o is not None:
                        note += "  ; " + decode(c.cstr(o)).replace("\n", "\\n")[:60]
            if op in (0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D):
                note += f"  ; {c.symname(ops[0][2])}"
            print(f"    {at:05x}: {op:02x} {s}{note}")


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    dp = sub.add_parser("dump", help="write per-script .txt and strings.tsv")
    dp.add_argument("outdir")
    dp.add_argument("inputs", nargs="*", help=".cndy files or directories")
    dp.add_argument("--iso", help="disc image to read all.bin from (when no INPUT)")
    ip = sub.add_parser("insert", help="rebuild scripts from an edited strings.tsv")
    ip.add_argument("tsv")
    ip.add_argument("outdir")
    ip.add_argument("inputs", nargs="*", help=".cndy files or directories")
    ip.add_argument("--iso", help="disc image to read all.bin from (when no INPUT)")
    xp = sub.add_parser("dis", help="disassemble a script")
    xp.add_argument("file")
    args = p.parse_args()
    {"dump": cmd_dump, "insert": cmd_insert, "dis": cmd_dis}[args.cmd](args)


if __name__ == "__main__":
    main()
