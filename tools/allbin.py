#!/usr/bin/env python3
"""List and extract entries from Homeland's all.bin archive.

all.bin has no header or names. Its index lives in main.dol .rodata
(see docs/disc_layout.md):
  - offset table: u32[N+1] file offsets at 0x800E52D4 (N = 0x3C0F entries)
  - group table:  {u16 first, u16 count}[2295] at 0x800E2EF8
    (first == 0xFFFF means an empty group)

Input is either the disc image (main.dol and all.bin are located via the FST)
or an already extracted main.dol + all.bin pair.

Usage:
  tools/allbin.py [--iso ISO | --dol DOL --allbin BIN] info
  tools/allbin.py [...] list [--csv]
  tools/allbin.py [...] extract OUTDIR [--raw | --split] [--ids 0-99,120]

extract writes one file per entry plus manifest.csv. COMP entries are
decompressed unless --raw is given. Files are named <id>.<ext>, where ext
comes from the (decompressed) content's magic; an unpacked COMP payload with
no known magic is written as <id>.unc. Every unpacked COMP payload seen so far
is a sub-archive (u32 count, u32 offsets[count + 1]); --split writes its
members as <id>/NNN.<ext> instead.
"""

import argparse
import csv
import os
import signal
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from comp import decompress  # noqa: E402

DEFAULT_ISO = os.path.join(
    os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
    "orig", "GHEE91", "homeland.iso",
)

OFFSET_TABLE = 0x800E52D4
ENTRY_COUNT = 0x3C0F
GROUP_TABLE = 0x800E2EF8
GROUP_COUNT = 2295

KINDS = [
    (b"COMP", "comp"),
    (b"CNDY", "cndy"),
    (b"\x00\x20\xaf\x30", "tpl"),
    (b"HVQM", "h4m"),
    (b"RIFF", "riff"),
]


def kind_of(data: bytes) -> str:
    for magic, name in KINDS:
        if data.startswith(magic):
            return name
    return "bin"


class Source:
    """Random access to main.dol and all.bin, from an ISO or loose files."""

    def __init__(self, iso=None, dol=None, allbin=None):
        if iso:
            self.f = open(iso, "rb")
            hdr = self._read(0, 0x440)
            dol_off, fst_off, fst_size = struct.unpack(">III", hdr[0x420:0x42C])
            self.dol = self._read_dol(dol_off)
            self.allbin_off, self.allbin_size = self._fst_lookup(fst_off, fst_size, "all.bin")
        else:
            with open(dol, "rb") as fh:
                self.dol = fh.read()
            self.f = open(allbin, "rb")
            self.allbin_off = 0
            self.allbin_size = os.path.getsize(allbin)

    def _read(self, off, size):
        self.f.seek(off)
        return self.f.read(size)

    def _read_dol(self, off):
        hdr = self._read(off, 0x100)
        offs = struct.unpack(">18I", hdr[0x00:0x48])
        sizes = struct.unpack(">18I", hdr[0x90:0xD8])
        end = max(o + s for o, s in zip(offs, sizes) if s)
        return self._read(off, end)

    def _fst_lookup(self, fst_off, fst_size, name):
        fst = self._read(fst_off, fst_size)
        n = struct.unpack(">I", fst[8:12])[0]
        strtab = n * 12
        for i in range(1, n):
            e = fst[i * 12:i * 12 + 12]
            if e[0] != 0:
                continue  # directory
            name_off = int.from_bytes(e[1:4], "big")
            nm = fst[strtab + name_off:fst.index(b"\0", strtab + name_off)].decode("ascii", "replace")
            if nm == name:
                return struct.unpack(">II", e[4:12])
        raise SystemExit(f"{name} not found in FST")

    def dol_bytes(self, addr, size):
        offs = struct.unpack(">18I", self.dol[0x00:0x48])
        addrs = struct.unpack(">18I", self.dol[0x48:0x90])
        sizes = struct.unpack(">18I", self.dol[0x90:0xD8])
        for o, a, s in zip(offs, addrs, sizes):
            if s and a <= addr and addr + size <= a + s:
                return self.dol[o + addr - a:o + addr - a + size]
        raise SystemExit(f"address {addr:#x} not in main.dol")

    def entry(self, off, size):
        return self._read(self.allbin_off + off, size)


def load_index(src: Source):
    raw = src.dol_bytes(OFFSET_TABLE, 4 * (ENTRY_COUNT + 1))
    offsets = struct.unpack(f">{ENTRY_COUNT + 1}I", raw)
    if any(b <= a for a, b in zip(offsets, offsets[1:])):
        raise SystemExit("offset table is not increasing; wrong main.dol?")
    if offsets[-1] > src.allbin_size:
        raise SystemExit("offset table runs past end of all.bin; wrong disc?")

    raw = src.dol_bytes(GROUP_TABLE, 4 * GROUP_COUNT)
    group_of = [None] * ENTRY_COUNT
    for g in range(GROUP_COUNT):
        first, count = struct.unpack(">HH", raw[g * 4:g * 4 + 4])
        if first == 0xFFFF:
            continue
        for i in range(first, first + count):
            group_of[i] = g
    return offsets, group_of


def split_pack(data: bytes):
    """Split an unpacked COMP payload: u32 count, u32 offsets[count + 1].

    offsets[0] is the header size and offsets[count] the payload size.
    Returns the member byte strings, or None if the header doesn't fit.
    """
    if len(data) < 8:
        return None
    n = struct.unpack(">I", data[:4])[0]
    hdr = 4 + 4 * (n + 1)
    if n == 0 or hdr > len(data):
        return None
    o = struct.unpack(f">{n + 1}I", data[4:hdr])
    if o[0] != hdr or o[-1] != len(data) or any(b < a for a, b in zip(o, o[1:])):
        return None
    return [data[a:b] for a, b in zip(o, o[1:])]


def parse_ids(spec, limit):
    ids = set()
    for part in spec.split(","):
        if "-" in part:
            a, b = part.split("-")
            ids.update(range(int(a, 0), int(b, 0) + 1))
        else:
            ids.add(int(part, 0))
    bad = [i for i in ids if not 0 <= i < limit]
    if bad:
        raise SystemExit(f"ids out of range: {sorted(bad)[:5]}")
    return sorted(ids)


def rows(src, offsets, group_of, ids):
    for i in ids:
        off, size = offsets[i], offsets[i + 1] - offsets[i]
        yield i, off, size, kind_of(src.entry(off, 4)), group_of[i]


def cmd_info(src, offsets, group_of, _args):
    counts = {}
    for _, _, size, kind, _ in rows(src, offsets, group_of, range(ENTRY_COUNT)):
        c = counts.setdefault(kind, [0, 0])
        c[0] += 1
        c[1] += size
    print(f"all.bin: {src.allbin_size:#x} bytes, {ENTRY_COUNT} entries, "
          f"{sum(g is not None for g in group_of)} in {GROUP_COUNT} groups")
    for kind, (n, size) in sorted(counts.items(), key=lambda kv: -kv[1][1]):
        print(f"  {kind:5} {n:6} entries {size / 2**20:9.1f} MiB")


def cmd_list(src, offsets, group_of, args):
    w = csv.writer(sys.stdout) if args.csv else None
    if w:
        w.writerow(["id", "offset", "size", "kind", "group"])
    for i, off, size, kind, g in rows(src, offsets, group_of, range(ENTRY_COUNT)):
        gs = "" if g is None else g
        if w:
            w.writerow([i, f"{off:#x}", size, kind, gs])
        else:
            print(f"{i:5} {off:#010x} {size:9} {kind:5} {gs}")


def cmd_extract(src, offsets, group_of, args):
    ids = parse_ids(args.ids, ENTRY_COUNT) if args.ids else range(ENTRY_COUNT)
    os.makedirs(args.outdir, exist_ok=True)
    errors = 0
    with open(os.path.join(args.outdir, "manifest.csv"), "w", newline="") as mf:
        w = csv.writer(mf)
        w.writerow(["id", "offset", "size", "kind", "group", "file", "unpacked_size"])
        for n, i in enumerate(ids):
            off, size = offsets[i], offsets[i + 1] - offsets[i]
            data = src.entry(off, size)
            kind = kind_of(data)
            unpacked = ""
            if kind == "comp" and not args.raw:
                try:
                    data = decompress(data)
                    unpacked = len(data)
                    kind = kind_of(data)
                    ext = kind if kind != "bin" else "unc"
                except ValueError as e:
                    print(f"{i}: COMP decode failed ({e}); writing raw", file=sys.stderr)
                    errors += 1
                    ext = "comp"
            else:
                ext = kind
            members = split_pack(data) if args.split and ext == "unc" else None
            if members is not None:
                name = f"{i:05d}"
                os.makedirs(os.path.join(args.outdir, name), exist_ok=True)
                for k, m in enumerate(members):
                    with open(os.path.join(args.outdir, name, f"{k:03d}.{kind_of(m)}"), "wb") as fh:
                        fh.write(m)
            else:
                name = f"{i:05d}.{ext}"
                with open(os.path.join(args.outdir, name), "wb") as fh:
                    fh.write(data)
            g = group_of[i]
            w.writerow([i, f"{off:#x}", size, kind_of(src.entry(off, 4)),
                        "" if g is None else g, name, unpacked])
            if n % 1000 == 999:
                print(f"  {n + 1}/{len(ids)}", file=sys.stderr)
    print(f"extracted {len(ids)} entries to {args.outdir}"
          + (f" ({errors} COMP errors)" if errors else ""))


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("--iso", help=f"disc image (default {DEFAULT_ISO})")
    p.add_argument("--dol", help="extracted main.dol (use with --allbin)")
    p.add_argument("--allbin", help="extracted all.bin (use with --dol)")
    sub = p.add_subparsers(dest="cmd", required=True)
    sub.add_parser("info", help="summary by entry kind")
    lp = sub.add_parser("list", help="one line per entry")
    lp.add_argument("--csv", action="store_true")
    ep = sub.add_parser("extract", help="write entries to a directory")
    ep.add_argument("outdir")
    ep.add_argument("--raw", action="store_true", help="don't decompress COMP entries")
    ep.add_argument("--split", action="store_true",
                    help="split unpacked COMP sub-archives into <id>/NNN.<ext> folders")
    ep.add_argument("--ids", help="e.g. 0-99,120")
    args = p.parse_args()
    if hasattr(signal, "SIGPIPE"):
        signal.signal(signal.SIGPIPE, signal.SIG_DFL)  # quiet `| head`

    if bool(args.dol) != bool(args.allbin):
        p.error("--dol and --allbin go together")
    if args.dol and args.iso:
        p.error("use either --iso or --dol/--allbin")
    src = Source(iso=None if args.dol else (args.iso or DEFAULT_ISO),
                 dol=args.dol, allbin=args.allbin)
    offsets, group_of = load_index(src)
    {"info": cmd_info, "list": cmd_list, "extract": cmd_extract}[args.cmd](
        src, offsets, group_of, args)


if __name__ == "__main__":
    main()
