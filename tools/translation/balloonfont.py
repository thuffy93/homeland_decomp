#!/usr/bin/env python3
"""Draw half-width English glyphs into the speech-balloon font.

The balloon font (all.bin entry 15175, image 12: an IA4 atlas of 18x18 glyph
cells on a 20 px grid, 25 per row) has only full-width Latin glyphs. The
ASCII patch in dol.py maps plain English to those cells, but the game
advances single-byte characters by half a cell, so the wide full-width art
crowds together. This redraws the cells that ASCII maps to (Ａ-Ｚ, ａ-ｚ,
０-９ and the punctuation in dol.py's table) with narrow glyphs drawn in the
left half of the cell, in the font's style (white fill, 1 px black outline),
so each character fills exactly its half-width slot.

Usage:
  tools/translation/balloonfont.py OUTDIR [--iso ISO] [--base TPL] [--preview PNG]
      Writes OUTDIR/15175.tpl. --base starts from an already-edited
      15175.tpl (e.g. uitext.py's output with the EQUIP tag) instead of the
      disc's copy.
"""

import argparse
import os
import struct
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy import ndimage

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))  # tools/

ENTRY, IMAGE = 15175, 12
FONT = os.environ.get("BALLOON_FONT", "/usr/share/fonts/truetype/ubuntu/UbuntuSans[wdth,wght].ttf")
CELL, GRID, COLS = 18, 20, 25
SLOT = 10          # half-width slot, including outline
BASELINE = 15      # ink baseline inside the 18 px cell
# SJIS code ranges -> first glyph index (from main.dol lbl_800F44D0)
RANGES = [(0x8140, 0x817E, 0x00), (0x8180, 0x81AC, 0x3F), (0x824F, 0x8258, 0x6C),
          (0x8260, 0x8279, 0x76), (0x8281, 0x829A, 0x90)]


def glyph_index(sjis):
    for lo, hi, base in RANGES:
        if lo <= sjis <= hi:
            return base + sjis - lo
    return None


def load_font(size):
    f = ImageFont.truetype(FONT, size)
    try:
        f.set_variation_by_axes([75, 650])  # narrowest width, semibold
    except (OSError, AttributeError):
        pass
    return f


def draw_glyph(ch, font):
    """18x18 RGBA cell with ch in the left SLOT pixels: white, black outline."""
    canvas = Image.new("L", (40, 40), 0)
    ImageDraw.Draw(canvas).text((10, 10), ch, font=font, fill=255, anchor="ls" if False else None)
    a = np.array(canvas) >= 110
    cell = np.zeros((CELL, CELL, 4), np.uint8)
    if not a.any():
        return cell
    ys, xs = np.where(a)
    ink = a[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    # keep the vertical position relative to the font's baseline
    asc = font.getbbox("H")
    top_in_canvas = ys.min() - (10 + asc[1])
    h, w = ink.shape
    maxw = SLOT - 2
    if w > maxw:
        ink = np.array(Image.fromarray(ink.astype(np.uint8) * 255).resize((maxw, h), Image.LANCZOS)) >= 110
        h, w = ink.shape
    cap = asc[3] - asc[1]
    y0 = BASELINE - cap + top_in_canvas
    y0 = max(1, min(CELL - 1 - h, y0))
    x0 = 1 + (maxw - w) // 2
    fill = np.zeros((CELL, CELL), bool)
    fill[y0:y0 + h, x0:x0 + w] = ink
    outline = ndimage.binary_dilation(fill, structure=np.ones((3, 3))) & ~fill
    cell[fill] = (255, 255, 255, 255)
    cell[outline] = (0, 0, 0, 255)
    return cell


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("outdir")
    p.add_argument("--iso")
    p.add_argument("--base")
    p.add_argument("--preview")
    args = p.parse_args()

    from allbin import DEFAULT_ISO, Source, load_index
    from dol import _ascii_to_sjis
    from tpl import data_size, decode_image, encode_image, images

    if args.base:
        d = bytearray(open(args.base, "rb").read())
    else:
        src = Source(iso=args.iso or DEFAULT_ISO)
        offsets, _ = load_index(src)
        d = bytearray(src.entry(offsets[ENTRY], offsets[ENTRY + 1] - offsets[ENTRY]))
    info = {i: (w, h, fmt, do, ih, ph) for i, w, h, fmt, do, ih, ph in images(bytes(d))}
    w, h, fmt, do, ih, ph = info[IMAGE]
    atlas = decode_image(bytes(d), ih, ph).copy()

    font = load_font(16)
    done = 0
    for c in range(0x21, 0x7F):
        idx = glyph_index(_ascii_to_sjis(c))
        if idx is None:
            continue
        u, v = (idx % COLS) * GRID + 1, (idx // COLS) * GRID + 1
        if v + CELL > h:
            continue
        atlas[v:v + CELL, u:u + CELL] = draw_glyph(chr(c), font)
        done += 1
    enc = encode_image(atlas, w, h, fmt)
    assert len(enc) == data_size(w, h, fmt)
    d[do:do + len(enc)] = enc
    os.makedirs(args.outdir, exist_ok=True)
    with open(os.path.join(args.outdir, f"{ENTRY:05d}.tpl"), "wb") as fh:
        fh.write(d)
    if args.preview:
        Image.fromarray(atlas).save(args.preview)
    print(f"redrew {done} glyphs; wrote {args.outdir}/{ENTRY:05d}.tpl")


if __name__ == "__main__":
    main()
