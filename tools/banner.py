#!/usr/bin/env python3
"""Render English area-name banners in the style of Homeland's originals.

The original banners (IA4 textures, 24 px tall) put each kana on its own
white rounded tile with a black glyph, the tiles bobbing up and down. English
names are longer, so this draws one white rounded tile per word instead,
with the same bob, shrinking the font until the name fits the texture's
fixed width.

Usage:
  tools/banner.py render "Clotz Plains" WIDTH HEIGHT OUT.png
  tools/banner.py batch translation/banners.tsv OUTDIR [--iso ISO]
      Renders every banner listed (entry, img, japanese, english) into its
      texture and writes OUTDIR/<entry>.tpl for build-iso's REPLACE_DIR.
"""

import argparse
import os
import sys

from PIL import Image, ImageDraw, ImageFont

FONT = os.environ.get("BANNER_FONT", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf")
PAD_X, GAP, RADIUS = 3, 2, 4
BOB = (0, -2, 1, -1)  # vertical offset per word, cycling like the originals


def layout(words, size):
    font = ImageFont.truetype(FONT, size)
    widths = [font.getbbox(w)[2] - font.getbbox(w)[0] for w in words]
    total = sum(widths) + 2 * PAD_X * len(words) + GAP * (len(words) - 1)
    return font, widths, total


def best_size(words, w, h):
    size = h - 9
    while size > 6:
        if layout(words, size)[2] <= w - 2:
            return size
        size -= 1
    return None


def render(text, w, h):
    words = text.split()
    size = best_size(words, w, h)
    # On narrow banners one tile for the whole name leaves room for a larger font.
    joined = best_size([text], w, h)
    if joined and (size is None or joined > size + 1):
        words, size = [text], joined
    if size is None:
        raise SystemExit(f'"{text}" does not fit in {w}x{h} even at the smallest size')
    font, widths, total = layout(words, size)
    img = Image.new("RGBA", (w, h), (255, 255, 255, 0))
    d = ImageDraw.Draw(img)
    x = (w - total) // 2
    tile_h = min(h - 4, size + 7)
    for i, (word, ww) in enumerate(zip(words, widths)):
        y0 = (h - tile_h) // 2 + BOB[i % len(BOB)]
        y0 = max(0, min(h - tile_h, y0))
        tw = ww + 2 * PAD_X
        d.rounded_rectangle([x, y0, x + tw - 1, y0 + tile_h - 1], RADIUS, fill=(255, 255, 255, 255))
        bb = font.getbbox(word)
        ty = y0 + (tile_h - (bb[3] - bb[1])) // 2 - bb[1]
        d.text((x + PAD_X - bb[0], ty), word, font=font, fill=(0, 0, 0, 255))
        x += tw + GAP
    return img


def batch(tsv, outdir, iso):
    """Render every row of TSV (entry, img, japanese, english) into its TPL."""
    import csv
    import struct

    import numpy as np

    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from allbin import DEFAULT_ISO, Source, load_index
    from tpl import data_size, encode_image, images

    src = Source(iso=iso or DEFAULT_ISO)
    offsets, _ = load_index(src)
    jobs = {}
    with open(tsv, encoding="utf-8", newline="") as fh:
        for row in csv.DictReader(fh, delimiter="\t"):
            if row["english"].strip():
                jobs.setdefault(int(row["entry"]), []).append((int(row["img"]), row["english"].strip()))
    os.makedirs(outdir, exist_ok=True)
    for entry, imgs in sorted(jobs.items()):
        d = bytearray(src.entry(offsets[entry], offsets[entry + 1] - offsets[entry]))
        info = {i: (w, h, fmt, do) for i, w, h, fmt, do, _, _ in images(bytes(d))}
        for n, text in imgs:
            w, h, fmt, do = info[n]
            enc = encode_image(np.array(render(text, w, h)), w, h, fmt)
            assert len(enc) == data_size(w, h, fmt)
            d[do:do + len(enc)] = enc
        with open(os.path.join(outdir, f"{entry:05d}.tpl"), "wb") as fh:
            fh.write(d)
    print(f"wrote {len(jobs)} textures to {outdir}")


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("render")
    r.add_argument("text")
    r.add_argument("width", type=int)
    r.add_argument("height", type=int)
    r.add_argument("out")
    b = sub.add_parser("batch", help="render a TSV of banners into TPL files")
    b.add_argument("tsv", help="columns: entry, img, japanese, english")
    b.add_argument("outdir")
    b.add_argument("--iso")
    a = p.parse_args()
    if a.cmd == "render":
        render(a.text, a.width, a.height).save(a.out)
        print(f"wrote {a.out}")
    else:
        batch(a.tsv, a.outdir, a.iso)


if __name__ == "__main__":
    main()
