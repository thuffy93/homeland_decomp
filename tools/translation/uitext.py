#!/usr/bin/env python3
"""Replace Japanese labels drawn on UI textures (buttons, tabs, tags).

For each label a box is given that sits inside the button/tab and around the
Japanese text. Inside the box, pixels that stand out from the box's dominant
colour are taken as text; they are filled with the background colour of
their own column (keeping vertical shading), and the English label is drawn
centred in the original text colour.

Usage:
  tools/translation/uitext.py apply LABELS.tsv OUTDIR [--iso ISO] [--preview DIR]
      LABELS.tsv columns: entry, img, x, y, w, h, english, and optional
      size (font px) and colour (hex RRGGBB) to override the automatic choice.
      Writes OUTDIR/<entry>.tpl; --preview also saves edited images as PNG.
"""

import argparse
import csv
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))  # tools/

FONT = os.environ.get("UI_FONT", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf")


def erase_and_draw(img, x, y, w, h, text, size=None, colour=None, grow=3):
    from scipy import ndimage
    a = np.array(img).astype(int)
    H, W = a.shape[:2]
    gx0, gy0 = max(0, x - grow), max(0, y - grow)
    gx1, gy1 = min(W, x + w + grow), min(H, y + h + grow)
    box = a[gy0:gy1, gx0:gx1]
    rgb = box[..., :3]
    lum = rgb.mean(-1)
    # dominant background: the most common quantized colour in the core box
    core = a[y:y + h, x:x + w, :3]
    q = (core // 16).reshape(-1, 3)
    vals, counts = np.unique(q, axis=0, return_counts=True)
    bg_lum = (vals[counts.argmax()] * 16 + 8).mean()
    strong = np.abs(lum - bg_lum) > 90
    mask = np.abs(lum - bg_lum) > 30
    # only keep soft pixels that touch strong (text) pixels; grow by 1 for the halo
    lab, _ = ndimage.label(mask)
    keep = np.isin(lab, np.unique(lab[strong & (lab > 0)]))
    inner = np.zeros_like(keep)
    inner[y - gy0:y - gy0 + h, x - gx0:x - gx0 + w] = True
    mask = ndimage.binary_dilation(keep & inner, iterations=1)
    if not mask.any():
        raise SystemExit(f"no text found in box {x},{y},{w},{h}")
    if colour is None:
        c = rgb[strong & inner]
        colour = tuple(int(v) for v in (c.mean(0) if len(c) else rgb[mask].mean(0)))
    out = box.copy()
    for cx in range(box.shape[1]):
        ys = np.where(~mask[:, cx])[0]
        for cy in np.where(mask[:, cx])[0]:
            if len(ys):
                # blend the nearest clean pixels above and below to keep the shading
                above, below = ys[ys < cy], ys[ys > cy]
                if len(above) and len(below):
                    ta, tb = above[-1], below[0]
                    f = (cy - ta) / (tb - ta)
                    out[cy, cx] = box[ta, cx] * (1 - f) + box[tb, cx] * f
                else:
                    out[cy, cx] = box[ys[np.abs(ys - cy).argmin()], cx]
    a[gy0:gy1, gx0:gx1] = out
    im = Image.fromarray(a.astype(np.uint8))
    d = ImageDraw.Draw(im)
    sizes = [size] if size else range(h, 5, -1)
    for sz in sizes:
        font = ImageFont.truetype(FONT, sz)
        bb = font.getbbox(text)
        if size or (bb[2] - bb[0] <= w and bb[3] - bb[1] <= h):
            break
    tx = x + (w - (bb[2] - bb[0])) // 2 - bb[0]
    ty = y + (h - (bb[3] - bb[1])) // 2 - bb[1]
    d.text((tx, ty), text, font=font, fill=tuple(colour) + (255,))
    return im


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("apply")
    a.add_argument("tsv")
    a.add_argument("outdir")
    a.add_argument("--iso")
    a.add_argument("--preview")
    args = p.parse_args()

    from allbin import DEFAULT_ISO, Source, load_index
    from tpl import data_size, decode_image, encode_image, images
    src = Source(iso=args.iso or DEFAULT_ISO)
    offsets, _ = load_index(src)
    jobs = {}
    with open(args.tsv, encoding="utf-8", newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            jobs.setdefault(int(r["entry"]), []).append(r)
    os.makedirs(args.outdir, exist_ok=True)
    for entry, rows in sorted(jobs.items()):
        d = bytearray(src.entry(offsets[entry], offsets[entry + 1] - offsets[entry]))
        info = {i: (w, h, fmt, do, ih, ph) for i, w, h, fmt, do, ih, ph in images(bytes(d))}
        for n in sorted({int(r["img"]) for r in rows}):
            w, h, fmt, do, ih, ph = info[n]
            im = Image.fromarray(decode_image(bytes(d), ih, ph))
            for r in rows:
                if int(r["img"]) == n:
                    size = int(r["size"]) if r.get("size") else None
                    col = tuple(int(r["colour"][k:k + 2], 16) for k in (0, 2, 4)) if r.get("colour") else None
                    im = erase_and_draw(im, int(r["x"]), int(r["y"]), int(r["w"]), int(r["h"]),
                                        r["english"], size, col)
            enc = encode_image(np.array(im.convert("RGBA")), w, h, fmt)
            assert len(enc) == data_size(w, h, fmt)
            d[do:do + len(enc)] = enc
            if args.preview:
                os.makedirs(args.preview, exist_ok=True)
                im.save(os.path.join(args.preview, f"{entry:05d}_{n}.png"))
        with open(os.path.join(args.outdir, f"{entry:05d}.tpl"), "wb") as fh:
            fh.write(d)
    print(f"wrote {len(jobs)} textures to {args.outdir}")


if __name__ == "__main__":
    main()
