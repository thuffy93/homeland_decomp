#!/usr/bin/env python3
"""Replace the Japanese place labels on Homeland's minimap tiles.

The minimap tiles (CMPR textures, 320x200) carry place names in white
rounded speech bubbles with black text. `find` locates the bubbles, saves a
cropped image of each one and lists them in a TSV to be transcribed and
translated. `apply` redraws each bubble with its English label (white rounded
bubble, black text, one or two lines), widening it around its centre if
needed, and re-encodes the tiles.

Usage:
  tools/translation/maplabels.py find ENTRY [ENTRY...] OUTDIR [--iso ISO]
      Writes OUTDIR/labels.tsv (entry, label, x, y, w, h, japanese, english)
      and OUTDIR/crops/<entry>_<label>.png (4x scaled).
  tools/translation/maplabels.py apply LABELS.tsv OUTDIR [--iso ISO]
      Writes OUTDIR/<entry>.tpl for every entry with translated labels.
"""

import argparse
import csv
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy import ndimage

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))  # tools/

FONT = os.environ.get("LABEL_FONT", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf")


def load_tile(src, offsets, entry):
    from tpl import decode_image, images
    d = src.entry(offsets[entry], offsets[entry + 1] - offsets[entry])
    for i, w, h, fmt, do, ih, ph in images(d):
        return d, i, w, h, fmt, do, decode_image(d, ih, ph)


def find_bubbles(img):
    """Bounding boxes (x, y, w, h) of white rounded bubbles holding dark text."""
    rgb = img[..., :3].astype(int)
    white = (rgb.min(-1) > 215)
    filled = ndimage.binary_closing(white, iterations=2)
    filled = ndimage.binary_fill_holes(filled)
    lab, n = ndimage.label(filled)
    out = []
    for sl in ndimage.find_objects(lab):
        ys, xs = sl
        h, w = ys.stop - ys.start, xs.stop - xs.start
        if w < 18 or h < 9 or w > 140 or h > 45:
            continue
        region = rgb[ys, xs]
        dark = (region.max(-1) < 90).sum()
        whiteish = (region.min(-1) > 215).mean()
        if dark < 8 or whiteish < 0.45:
            continue
        out.append((xs.start, ys.start, w, h))
    return sorted(out, key=lambda b: (b[1], b[0]))


def cmd_find(args):
    from allbin import DEFAULT_ISO, Source, load_index
    src = Source(iso=args.iso or DEFAULT_ISO)
    offsets, _ = load_index(src)
    os.makedirs(os.path.join(args.outdir, "crops"), exist_ok=True)
    seen = {}
    rows = []
    for e in args.entries:
        entry = int(e)
        d, _, w, h, fmt, do, img = load_tile(src, offsets, entry)
        key = img.tobytes()
        dup = seen.get(key)
        seen.setdefault(key, entry)
        for n, (x, y, bw, bh) in enumerate(find_bubbles(img)):
            rows.append([f"{entry:05d}", n, x, y, bw, bh, f"(same as {dup:05d})" if dup else "", ""])
            if dup is None:
                crop = Image.fromarray(img[max(0, y - 2):y + bh + 2, max(0, x - 2):x + bw + 2])
                crop.resize((crop.width * 4, crop.height * 4), Image.NEAREST).save(
                    os.path.join(args.outdir, "crops", f"{entry:05d}_{n}.png"))
    with open(os.path.join(args.outdir, "labels.tsv"), "w", encoding="utf-8", newline="") as fh:
        wr = csv.writer(fh, delimiter="\t", lineterminator="\n")
        wr.writerow(["entry", "label", "x", "y", "w", "h", "japanese", "english"])
        wr.writerows(rows)
    print(f"{len(rows)} labels in {len(args.entries)} tiles ({len(seen)} distinct) -> {args.outdir}")


def fit_font(lines, maxw, maxh):
    for size in range(11, 5, -1):
        font = ImageFont.truetype(FONT, size)
        lw = [font.getbbox(l)[2] - font.getbbox(l)[0] for l in lines]
        lh = size + 1
        if max(lw) <= maxw and lh * len(lines) <= maxh:
            return font, lw, lh
    font = ImageFont.truetype(FONT, 6)
    return font, [font.getbbox(l)[2] - font.getbbox(l)[0] for l in lines], 7


def draw_label(img, x, y, w, h, text):
    lines = text.split("\\n")
    W, H = img.size
    font, lw, lh = fit_font(lines, W - 8, max(h - 4, 10))
    bw = max(w, max(lw) + 8)
    bh = max(h, lh * len(lines) + 4)
    cx, cy = x + w / 2, y + h / 2
    x0 = int(max(0, min(W - bw, cx - bw / 2)))
    y0 = int(max(0, min(H - bh, cy - bh / 2)))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle([x0 - 1, y0 - 1, x0 + bw, y0 + bh], 5, fill=(70, 50, 30, 255))
    d.rounded_rectangle([x0, y0, x0 + bw - 1, y0 + bh - 1], 5, fill=(255, 255, 255, 255))
    ty = y0 + (bh - lh * len(lines)) // 2
    for line, width in zip(lines, lw):
        bb = font.getbbox(line)
        d.text((x0 + (bw - width) // 2 - bb[0], ty - bb[1] + 1), line, font=font, fill=(0, 0, 0, 255))
        ty += lh


def cmd_apply(args):
    from allbin import DEFAULT_ISO, Source, load_index
    from tpl import data_size, encode_image
    src = Source(iso=args.iso or DEFAULT_ISO)
    offsets, _ = load_index(src)
    by_entry, text = {}, {}
    with open(args.tsv, encoding="utf-8", newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            by_entry.setdefault(int(r["entry"]), []).append(r)
            if r["english"].strip():
                text[(r["entry"], r["label"])] = r["english"].strip()
    os.makedirs(args.outdir, exist_ok=True)
    done = 0
    for entry, rows in sorted(by_entry.items()):
        labels = []
        for r in rows:
            t = r["english"].strip()
            if not t and r["japanese"].startswith("(same as "):
                t = text.get((r["japanese"][9:14], r["label"]), "")
            if t:
                labels.append((int(r["x"]), int(r["y"]), int(r["w"]), int(r["h"]), t))
        if not labels:
            continue
        d, _, w, h, fmt, do, img = load_tile(src, offsets, entry)
        im = Image.fromarray(img).convert("RGBA")
        for lab in labels:
            draw_label(im, *lab)
        enc = encode_image(np.array(im), w, h, fmt)
        assert len(enc) == data_size(w, h, fmt)
        d = bytearray(d)
        d[do:do + len(enc)] = enc
        with open(os.path.join(args.outdir, f"{entry:05d}.tpl"), "wb") as fh:
            fh.write(d)
        done += 1
    print(f"wrote {done} tiles to {args.outdir}")


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    f = sub.add_parser("find")
    f.add_argument("entries", nargs="+")
    f.add_argument("outdir")
    f.add_argument("--iso")
    a = sub.add_parser("apply")
    a.add_argument("tsv")
    a.add_argument("outdir")
    a.add_argument("--iso")
    args = p.parse_args()
    {"find": cmd_find, "apply": cmd_apply}[args.cmd](args)


if __name__ == "__main__":
    main()
