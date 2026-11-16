#!/usr/bin/env python3
"""Dump text from Homeland CNDY event scripts (all.bin entries).

Layout (big-endian), as read by the loader at alone fn_2_119C28:
    "CNDY"
    u32 sym_count
    u32 sym_size          ; NUL-terminated symbol names, padded
    char syms[sym_size]
    u8  sym_flags[sym_count], padded to 4
    u32 sym_values[sym_count]
    u32 str_count         ; not the number of NUL-terminated strings (meaning unconfirmed)
    u32 str_size
    char strs[str_size]   ; Shift-JIS strings, NUL-terminated; dialogue lives here
    u32 chunk_count       ; <= 0xC0
    u32 chunk_sizes[chunk_count]  ; low 16 bits used
    u8  chunks[]          ; bytecode, not decoded here

Strings are identified by their byte offset in strs (how the bytecode refers
to them is unconfirmed). In decoded text, bytes outside Shift-JIS are written
as tags:
    {FE:xx}  control code 0xFE + 1 arg byte (args 05/0A/14/1E… look like waits)
    {FD:xx}  control code 0xFD + 1 arg byte
    {xx}     any other byte that isn't valid Shift-JIS (or a control char)
A newline is written as a real newline in .txt and as \\n in the TSV.

Usage:
  tools/cndy.py dump OUTDIR [--iso ISO] [INPUT ...]
    INPUT: .cndy files or directories of them (e.g. from allbin.py extract).
    With no INPUT, scripts are read straight from all.bin on the ISO.
    Writes OUTDIR/<id>.txt per script and OUTDIR/strings.tsv
    (columns: script, offset, text).
"""

import argparse
import csv
import glob
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


class Cndy:
    def __init__(self, data: bytes):
        if data[:4] != b"CNDY":
            raise ValueError("not a CNDY file")
        self.data = data
        p = 4

        def u32():
            nonlocal p
            v = struct.unpack(">I", data[p:p + 4])[0]
            p += 4
            return v

        n = u32()
        size = u32()
        self.symbols = [s.decode("cp932", "replace") for s in data[p:p + size].split(b"\0")[:n]]
        p += size
        self.sym_flags = data[p:p + n]
        p += (n + 3) & ~3
        self.sym_values = struct.unpack(f">{n}I", data[p:p + 4 * n])
        p += 4 * n
        self.str_count = u32()
        size = u32()
        self.str_blob = data[p:p + size]
        p += size
        n = u32()
        if n > 0xC0:
            raise ValueError(f"chunk count {n:#x} > 0xC0")
        self.chunk_sizes = [u32() & 0xFFFF for _ in range(n)]
        self.chunk_offset = p
        p += sum(self.chunk_sizes)
        if p != len(data):
            raise ValueError(f"parsed {p:#x} bytes, file is {len(data):#x}")

    def strings(self):
        """Yield (offset, raw bytes) for each NUL-terminated string."""
        blob = self.str_blob
        start = 0
        while start < len(blob):
            end = blob.find(b"\0", start)
            if end < 0:
                end = len(blob)
            if end > start:
                yield start, blob[start:end]
            start = end + 1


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
        elif is_lead(c) and i + 1 < len(raw):
            try:
                out.append(raw[i:i + 2].decode("cp932"))
            except UnicodeDecodeError:
                out.append(f"{{{c:02X}}}{{{raw[i + 1]:02X}}}")
            i += 2
        elif c == 0x0A or 0x20 <= c < 0x7F or 0xA1 <= c <= 0xDF:
            out.append(raw[i:i + 1].decode("cp932"))
            i += 1
        else:
            out.append(f"{{{c:02X}}}")
            i += 1
    return "".join(out)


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
    from allbin import DEFAULT_ISO, Source, load_index, ENTRY_COUNT
    src = Source(iso=iso or DEFAULT_ISO)
    offsets, _ = load_index(src)
    for i in range(ENTRY_COUNT):
        off, size = offsets[i], offsets[i + 1] - offsets[i]
        if src.entry(off, 4) == b"CNDY":
            yield f"{i:05d}", src.entry(off, size)


def cmd_dump(args):
    os.makedirs(args.outdir, exist_ok=True)
    source = iter_inputs(args.inputs) if args.inputs else iter_iso(args.iso)
    nscripts = nstrings = 0
    with open(os.path.join(args.outdir, "strings.tsv"), "w", newline="", encoding="utf-8") as tf:
        tsv = csv.writer(tf, delimiter="\t", lineterminator="\n")
        tsv.writerow(["script", "offset", "text"])
        for name, data in source:
            c = Cndy(data)
            nscripts += 1
            lines = [f"# {name}.cndy",
                     f"# symbols ({len(c.symbols)}):"]
            for s, fl, v in zip(c.symbols, c.sym_flags, c.sym_values):
                lines.append(f"#   {s}  flags={fl:#04x} value={v:#x}")
            lines.append(f"# str_count={c.str_count} chunks={len(c.chunk_sizes)}")
            lines.append("")
            for off, raw in c.strings():
                text = decode(raw)
                nstrings += 1
                lines.append(f"[{off:#06x}]")
                lines.append(text)
                lines.append("")
                tsv.writerow([name, f"{off:#x}", text.replace("\n", "\\n")])
            with open(os.path.join(args.outdir, f"{name}.txt"), "w", encoding="utf-8") as fh:
                fh.write("\n".join(lines))
    print(f"dumped {nstrings} strings from {nscripts} scripts to {args.outdir}")


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    dp = sub.add_parser("dump", help="write per-script .txt and strings.tsv")
    dp.add_argument("outdir")
    dp.add_argument("inputs", nargs="*", help=".cndy files or directories")
    dp.add_argument("--iso", help="disc image to read all.bin from (when no INPUT)")
    args = p.parse_args()
    cmd_dump(args)


if __name__ == "__main__":
    main()
