#!/usr/bin/env python3
"""Export and re-import GameCube TPL textures (all.bin entries).

TPL layout: u32 magic 0x0020AF30, u32 image count, u32 image table offset;
the table holds {u32 image header offset, u32 palette header offset} per
image; an image header starts u16 height, u16 width, u32 format, u32 data
offset. Pixel data is stored in tiles (blocks) whose size depends on the
format.

Supported for export (decode): I4, I8, IA4, IA8, RGB565, RGB5A3, RGBA8,
CMPR, C4/C8/C14X2 (palettized).
Supported for import (encode): I4, I8, IA4, IA8, RGB565, RGB5A3, RGBA8,
CMPR. An imported PNG must have the same size as the image it replaces; the
data is re-encoded in the original format and written in place, so the TPL
keeps its size.

Usage:
  tools/tpl.py export ENTRY OUTDIR [--iso ISO]
      Writes OUTDIR/<entry>_<n>.png for every image in all.bin entry ENTRY.
  tools/tpl.py import ENTRY OUTDIR N=PNG [N=PNG ...] [--iso ISO]
      Writes OUTDIR/<entry>.tpl with image N replaced by PNG; put OUTDIR's
      files in build-iso's REPLACE_DIR.
"""

import argparse
import os
import struct
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

MAGIC = 0x0020AF30
# format: (block width, block height, bits per pixel)
BLOCK = {0: (8, 8, 4), 1: (8, 4, 8), 2: (8, 4, 8), 3: (4, 4, 16), 4: (4, 4, 16),
         5: (4, 4, 16), 6: (4, 4, 32), 8: (8, 8, 4), 9: (8, 4, 8), 10: (4, 4, 16),
         14: (8, 8, 4)}
NAMES = {0: "I4", 1: "I8", 2: "IA4", 3: "IA8", 4: "RGB565", 5: "RGB5A3", 6: "RGBA8",
         8: "C4", 9: "C8", 10: "C14X2", 14: "CMPR"}


# --- helpers ---------------------------------------------------------------

def padded(w, h, fmt):
    bw, bh, _ = BLOCK[fmt]
    return (w + bw - 1) // bw * bw, (h + bh - 1) // bh * bh


def data_size(w, h, fmt):
    W, H = padded(w, h, fmt)
    return W * H * BLOCK[fmt][2] // 8


def untile(px, w, h, bw, bh):
    W, H = (w + bw - 1) // bw * bw, (h + bh - 1) // bh * bh
    c = px.shape[-1]
    a = px[:W * H].reshape(H // bh, W // bw, bh, bw, c).transpose(0, 2, 1, 3, 4).reshape(H, W, c)
    return a[:h, :w]


def tile(img, bw, bh):
    """(H, W, C) image (already padded) -> pixels in block order (N, C)."""
    H, W, c = img.shape
    return img.reshape(H // bh, bh, W // bw, bw, c).transpose(0, 2, 1, 3, 4).reshape(-1, c)


def pad_image(rgba, w, h, fmt):
    W, H = padded(w, h, fmt)
    out = np.zeros((H, W, 4), np.uint8)
    out[:h, :w] = rgba
    if W > w:
        out[:h, w:] = rgba[:, -1:]
    if H > h:
        out[h:] = out[h - 1:h]
    return out


def c565(v):
    v = v.astype(np.int32)
    r, g, b = (v >> 11) & 31, (v >> 5) & 63, v & 31
    return np.stack([(r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2),
                     np.full_like(r, 255)], -1).astype(np.uint8)


def c5a3(v):
    v = v.astype(np.int32)
    op = (v & 0x8000) != 0
    r = np.where(op, ((v >> 10) & 31) * 255 // 31, ((v >> 8) & 15) * 17)
    g = np.where(op, ((v >> 5) & 31) * 255 // 31, ((v >> 4) & 15) * 17)
    b = np.where(op, (v & 31) * 255 // 31, (v & 15) * 17)
    a = np.where(op, 255, ((v >> 12) & 7) * 255 // 7)
    return np.stack([r, g, b, a], -1).astype(np.uint8)


def cia8(v):
    v = v.astype(np.int32)
    a, i = (v >> 8) & 255, v & 255
    return np.stack([i, i, i, a], -1).astype(np.uint8)


def luma(px):
    p = px[:, :3].astype(np.int32)
    return (p[:, 0] * 299 + p[:, 1] * 587 + p[:, 2] * 114 + 500) // 1000


# --- decode -----------------------------------------------------------------

def decode_cmpr(d, w, h):
    W, H = padded(w, h, 14)
    out = np.zeros((H, W, 4), np.uint8)
    p = 0
    for by in range(0, H, 8):
        for bx in range(0, W, 8):
            for sy in (0, 4):
                for sx in (0, 4):
                    c0, c1, idx = struct.unpack_from(">HHI", d, p)
                    p += 8
                    cc = c565(np.array([c0, c1])).astype(np.int32)
                    if c0 > c1:
                        pal = [cc[0], cc[1], (2 * cc[0] + cc[1]) // 3, (cc[0] + 2 * cc[1]) // 3]
                    else:
                        pal = [cc[0], cc[1], (cc[0] + cc[1]) // 2, np.zeros(4, np.int32)]
                    for i in range(16):
                        out[by + sy + i // 4, bx + sx + i % 4] = pal[(idx >> (30 - 2 * i)) & 3]
    return out[:h, :w]


def decode_image(d, ih, ph):
    h, w, fmt, do = struct.unpack_from(">HHII", d, ih)
    bw, bh, _ = BLOCK[fmt]
    raw = np.frombuffer(d[do:do + data_size(w, h, fmt)], np.uint8)
    if fmt == 14:
        return decode_cmpr(raw.tobytes(), w, h)
    if fmt == 2:
        a, i = (raw >> 4) * 17, (raw & 15) * 17
        return untile(np.stack([i, i, i, a], -1).astype(np.uint8), w, h, bw, bh)
    if fmt == 6:
        r = raw.reshape(-1, 2, 16, 2)
        px = np.stack([r[:, 0, :, 1], r[:, 1, :, 0], r[:, 1, :, 1], r[:, 0, :, 0]], -1).reshape(-1, 4)
        return untile(px, w, h, 4, 4)
    if fmt in (0, 8):
        v = np.stack([raw >> 4, raw & 15], -1).reshape(-1).astype(np.int32)
    elif fmt in (1, 9):
        v = raw.astype(np.int32)
    else:
        v = raw.view(">u2").astype(np.int32)
    if fmt == 0:
        px = np.stack([v * 17] * 3 + [np.full_like(v, 255)], -1).astype(np.uint8)
    elif fmt == 1:
        px = np.stack([v] * 3 + [np.full_like(v, 255)], -1).astype(np.uint8)
    elif fmt == 3:
        px = cia8(v)
    elif fmt == 4:
        px = c565(v)
    elif fmt == 5:
        px = c5a3(v)
    else:
        n, _, pf, pdo = struct.unpack_from(">HBxII", d, ph)
        pal = [cia8, c565, c5a3][pf](np.frombuffer(d[pdo:pdo + 2 * n], ">u2").astype(np.int32))
        if fmt == 10:
            v = v & 0x3FFF
        px = pal[np.clip(v, 0, n - 1)]
    return untile(px, w, h, bw, bh)


def images(d):
    if struct.unpack_from(">I", d, 0)[0] != MAGIC:
        raise ValueError("not a TPL")
    n, table = struct.unpack_from(">II", d, 4)
    for i in range(n):
        ih, ph = struct.unpack_from(">II", d, table + 8 * i)
        h, w, fmt, do = struct.unpack_from(">HHII", d, ih)
        yield i, w, h, fmt, do, ih, ph


# --- encode -----------------------------------------------------------------

def enc_cmpr_block(px):
    """16 RGBA pixels -> 8 bytes (c0, c1, indices)."""
    transparent = px[:, 3] < 128
    rgb = px[:, :3].astype(np.float64)
    opaque = rgb[~transparent] if (~transparent).any() else rgb
    mean = opaque.mean(0)
    cov = np.cov((opaque - mean).T) if len(opaque) > 1 else np.eye(3)
    try:
        axis = np.linalg.eigh(cov)[1][:, -1]
    except np.linalg.LinAlgError:
        axis = np.array([1.0, 1.0, 1.0]) / np.sqrt(3)
    proj = (opaque - mean) @ axis
    lo, hi = mean + axis * proj.min(), mean + axis * proj.max()

    def to565(c):
        c = np.clip(np.round(c), 0, 255).astype(np.int32)
        return ((c[0] >> 3) << 11) | ((c[1] >> 2) << 5) | (c[2] >> 3)

    a, b = to565(hi), to565(lo)
    if transparent.any():
        c0, c1 = min(a, b), max(a, b)  # c0 <= c1: 3 colours + transparent
        cc = c565(np.array([c0, c1])).astype(np.int32)[:, :3]
        pal = np.array([cc[0], cc[1], (cc[0] + cc[1]) // 2])
    else:
        if a == b:
            a = a + 1 if a < 0xFFFF else a
            b = a - 1
        c0, c1 = max(a, b), min(a, b)  # c0 > c1: 4 colours
        cc = c565(np.array([c0, c1])).astype(np.int32)[:, :3]
        pal = np.array([cc[0], cc[1], (2 * cc[0] + cc[1]) // 3, (cc[0] + 2 * cc[1]) // 3])
    dist = ((rgb[:, None, :] - pal[None, :, :]) ** 2).sum(-1)
    idx = dist.argmin(1)
    if transparent.any():
        idx[transparent] = 3
    bits = 0
    for i in range(16):
        bits |= int(idx[i]) << (30 - 2 * i)
    return struct.pack(">HHI", c0, c1, bits)


def encode_cmpr(img):
    H, W, _ = img.shape
    out = bytearray()
    for by in range(0, H, 8):
        for bx in range(0, W, 8):
            for sy in (0, 4):
                for sx in (0, 4):
                    out += enc_cmpr_block(img[by + sy:by + sy + 4, bx + sx:bx + sx + 4].reshape(16, 4))
    return bytes(out)


def to5a3(px):
    r, g, b, a = (px[:, k].astype(np.int32) for k in range(4))
    opaque = (r >> 3 << 10) | (g >> 3 << 5) | (b >> 3) | 0x8000
    trans = ((a * 7 + 127) // 255 << 12) | (((r + 8) // 17) << 8) | (((g + 8) // 17) << 4) | ((b + 8) // 17)
    use_opaque = a >= 0xF8
    # Opaque pixels can also be stored in the 4-bit mode with alpha 7; keep
    # that form when it reproduces the colour exactly and the 5-bit one doesn't.
    exact_trans = (a == 255) & (r % 17 == 0) & (g % 17 == 0) & (b % 17 == 0)
    exact_opaque = (np.abs(c5a3(opaque)[:, :3].astype(np.int32) - px[:, :3]).max(-1) == 0)
    use_opaque &= ~(exact_trans & ~exact_opaque)
    return np.where(use_opaque, opaque, trans).astype(">u2")


def encode_image(rgba, w, h, fmt):
    if fmt not in (0, 1, 2, 3, 4, 5, 6, 14):
        raise SystemExit(f"encoding {NAMES.get(fmt, fmt)} is not supported")
    img = pad_image(rgba, w, h, fmt)
    if fmt == 14:
        return encode_cmpr(img)
    bw, bh, _ = BLOCK[fmt]
    px = tile(img, bw, bh)
    if fmt == 6:
        b = px.reshape(-1, 16, 4)
        ar = np.stack([b[:, :, 3], b[:, :, 0]], -1)
        gb = np.stack([b[:, :, 1], b[:, :, 2]], -1)
        return np.stack([ar, gb], 1).astype(np.uint8).tobytes()
    y = luma(px)
    if fmt == 0:
        q = (y + 8) // 17
        return ((q[0::2] << 4) | q[1::2]).astype(np.uint8).tobytes()
    if fmt == 1:
        return y.astype(np.uint8).tobytes()
    if fmt == 2:
        return ((((px[:, 3].astype(np.int32) + 8) // 17) << 4) | ((y + 8) // 17)).astype(np.uint8).tobytes()
    if fmt == 3:
        return ((px[:, 3].astype(np.int32) << 8) | y).astype(">u2").tobytes()
    if fmt == 4:
        r, g, b = (px[:, k].astype(np.int32) for k in range(3))
        return ((r >> 3 << 11) | (g >> 2 << 5) | (b >> 3)).astype(">u2").tobytes()
    return to5a3(px).tobytes()


# --- commands ---------------------------------------------------------------

def load_entry(args, entry):
    from allbin import DEFAULT_ISO, Source, load_index
    src = Source(iso=args.iso or DEFAULT_ISO)
    offsets, _ = load_index(src)
    i = int(entry)
    return src.entry(offsets[i], offsets[i + 1] - offsets[i])


def cmd_export(args):
    d = load_entry(args, args.entry)
    os.makedirs(args.outdir, exist_ok=True)
    for i, w, h, fmt, *_ in images(d):
        ih, ph = struct.unpack_from(">II", d, struct.unpack_from(">I", d, 8)[0] + 8 * i)
        img = decode_image(d, ih, ph)
        path = os.path.join(args.outdir, f"{int(args.entry):05d}_{i}.png")
        Image.fromarray(img).save(path)
        print(f"{path}: {w}x{h} {NAMES.get(fmt, fmt)}")


def cmd_import(args):
    d = bytearray(load_entry(args, args.entry))
    info = {i: (w, h, fmt, do) for i, w, h, fmt, do, _, _ in images(bytes(d))}
    for spec in args.images:
        n, _, path = spec.partition("=")
        n = int(n)
        if n not in info:
            raise SystemExit(f"entry {args.entry} has no image {n}")
        w, h, fmt, do = info[n]
        im = Image.open(path).convert("RGBA")
        if im.size != (w, h):
            raise SystemExit(f"{path} is {im.size[0]}x{im.size[1]}, image {n} is {w}x{h}")
        enc = encode_image(np.array(im), w, h, fmt)
        assert len(enc) == data_size(w, h, fmt)
        d[do:do + len(enc)] = enc
        print(f"image {n}: {w}x{h} {NAMES[fmt]} replaced from {path}")
    os.makedirs(args.outdir, exist_ok=True)
    out = os.path.join(args.outdir, f"{int(args.entry):05d}.tpl")
    with open(out, "wb") as fh:
        fh.write(d)
    print(f"wrote {out}")


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    e = sub.add_parser("export")
    e.add_argument("entry")
    e.add_argument("outdir")
    e.add_argument("--iso")
    i = sub.add_parser("import")
    i.add_argument("entry")
    i.add_argument("outdir")
    i.add_argument("images", nargs="+", metavar="N=PNG")
    i.add_argument("--iso")
    args = p.parse_args()
    {"export": cmd_export, "import": cmd_import}[args.cmd](args)


if __name__ == "__main__":
    main()
