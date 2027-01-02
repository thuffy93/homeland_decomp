#!/usr/bin/env python3
"""The game's music files: turns a .wav into a pair of .dsp files, and back.

    tools/dsp.py encode IN.wav OUT [--loop START END]    writes OUT_L.dsp and OUT_R.dsp
    tools/dsp.py decode NAME OUT.wav [--iso ISO]         NAME of a tune on the disc, or of a pair of files

A tune is two files in sound/BGM/, one per side, each with a header of 0x60 bytes and DSP
ADPCM: frames of 8 bytes that hold 14 samples. Loop times are in seconds; they are moved
by less than a thousandth, as the game loops in steps of 56 samples. Without --loop a tune
plays once. An area's mod.json takes a .wav itself ("music" in tools/area.py).
"""

import argparse
import os
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402

HEADER = 0x60
STEP = 56  # samples in 32 bytes, the game's smallest piece
BUFFER = 0x6B40 // 8 * 14  # samples the game reads at once
RATES = range(8000, 48001)


def read_wav(path):
    """(rate, samples as [n, 2] of -32768 to 32767)."""
    from scipy.io import wavfile
    rate, a = wavfile.read(path)
    if a.dtype.kind == "f":
        a = a * 32767.0
    elif a.dtype == np.uint8:
        a = (a.astype(float) - 128) * 256
    elif a.dtype == np.int32:
        a = a / 65536.0
    a = np.asarray(a, float).reshape(len(a), -1)
    if rate not in RATES:
        raise SystemExit(f"{path}: {rate} samples a second; the game takes up to 48000")
    return rate, np.clip(np.round(a[:, [0, -1]]), -32768, 32767).astype(int)


def predictors(x):
    """Eight pairs of coefficients that suit the sound, the last for frames that don't look back."""
    frames = np.concatenate([[0, 0], x])
    n = (len(x)) // 14
    now = x[:n * 14].reshape(n, 14).astype(float)
    one, two = (frames[k:k + n * 14].reshape(n, 14).astype(float) for k in (1, 0))
    # What each frame needs for the best prediction: sums of products.
    s = {k: (a * b).sum(1) for k, a, b in (("11", one, one), ("12", one, two), ("22", two, two), ("01", now, one), ("02", now, two), ("00", now, now))}
    loud = s["00"] > 14 * 16
    s = {k: v[loud] / (s["00"][loud] + 1) for k, v in s.items()}  # so that quiet frames count as well
    if loud.sum() < 8:
        return np.zeros((8, 2), int)

    def solve(pick):
        a, b, c, d, e = (s[k][pick].sum() for k in ("11", "12", "22", "01", "02"))
        det = a * c - b * b + 1e-9 * (a * c + 1e-12)
        return np.array([(d * c - e * b) / det, (a * e - b * d) / det])
    error = lambda p: (s["00"] - 2 * p[0] * s["01"] - 2 * p[1] * s["02"] + p[0] ** 2 * s["11"]  # noqa: E731
                       + 2 * p[0] * p[1] * s["12"] + p[1] ** 2 * s["22"])
    first = solve(slice(None))
    found = [first * k for k in (1, 0.9, 0.7, 0.5, 0.3, 0.1, -0.2)]
    for _ in range(25):
        best = np.argmin([error(p) for p in found], axis=0)
        found = [solve(best == k) if (best == k).sum() > 4 else p for k, p in enumerate(found)]
    return np.clip(np.round(np.array(found + [[0, 0]]) * 2048), -4096, 4095).astype(int)


def encode(x, alone=None):
    """(coefficients, the frames). alone: a frame that is not to depend on what was before it."""
    x = np.concatenate([x, np.zeros(-len(x) % 14, int)])
    coefs = predictors(x)
    before = np.concatenate([[0, 0], x])
    now = x.reshape(-1, 14)
    one, two = before[1:-1].reshape(-1, 14), before[:-2].reshape(-1, 14)
    rest = np.array([np.abs(now - (one * a + two * b) / 2048).max(1) for a, b in coefs])
    pick = rest.argmin(0)
    if alone is not None:
        pick[alone] = 7
    size = np.take_along_axis(rest, pick[None], 0)[0]
    scales = np.clip(np.ceil(np.log2(np.maximum(size, 1) / 7.5)), 0, 11).astype(int).tolist()
    out, h1, h2 = bytearray(), 0, 0
    pairs = coefs.tolist()
    for k, samples, scale in zip(pick.tolist(), now.tolist(), scales):
        a, b = pairs[k]
        while True:
            p1, p2, q, fits = h1, h2, [], True
            half = (1 << scale) >> 1
            for s in samples:
                guess = a * p1 + b * p2 + 1024
                v = (s - (guess >> 11) + half) >> scale
                if v > 7 or v < -8:
                    if scale < 11:
                        fits = False
                        break
                    v = 7 if v > 7 else -8
                q.append(v & 15)
                new = ((v << scale + 11) + guess) >> 11
                p2, p1 = p1, 32767 if new > 32767 else -32768 if new < -32768 else new
            if fits:
                break
            scale += 1
        h1, h2 = p1, p2
        out.append(k << 4 | scale)
        out += bytes(q[i] << 4 | q[i + 1] for i in range(0, 14, 2))
    return coefs, bytes(out)


def decode(coefs, data, samples, h1=0, h2=0):
    out, pairs = [], [tuple(int(v) for v in p) for p in coefs]
    for at in range(0, len(data) - 7, 8):
        a, b = pairs[data[at] >> 4 & 7]
        scale = (data[at] & 15) + 11
        for byte in data[at + 1:at + 8]:
            for v in (byte >> 4, byte & 15):
                new = (((v - 16 if v > 7 else v) << scale) + 1024 + a * h1 + b * h2) >> 11
                h2, h1 = h1, 32767 if new > 32767 else -32768 if new < -32768 else new
                out.append(h1)
    return np.array(out[:samples])


def nibble(sample):
    return sample // 14 * 16 + sample % 14 + 2


def one_side(job):
    """The .dsp file of one side."""
    rate, x, loop = job
    if loop:
        start, end = loop
        x = x[:end]
    coefs, data = encode(x, start // 14 if loop else None)
    data += bytes(-len(data) % 32)
    # The game counts a loop's bytes from the start of the file, not of the sound (BgmStreamRefillLooping).
    extra = HEADER * 2 if loop else 0
    head = struct.pack(">IIIHHIII", len(x), nibble(len(x) - 1) + 1, rate, bool(loop), 0,
                       nibble(start) + extra if loop else 2, nibble(end - 1) + extra if loop else nibble(len(x) - 1), 2)
    head += struct.pack(">16h", *coefs.reshape(-1)) + struct.pack(">HHhhHhh", 0, data[0], 0, 0, data[start // 14 * 8] if loop else 0, 0, 0)
    return head.ljust(HEADER, b"\0") + data


def make(path, loop=None):
    """The two files of a .wav. loop: (start, end) in seconds."""
    from multiprocessing import Pool
    rate, x = read_wav(path)
    if loop:
        start, end = (int(round(t * rate / STEP)) * STEP for t in loop)
        end = min(end, len(x) // STEP * STEP)
        if end - start < 2 * BUFFER or start < 0:
            raise SystemExit(f"{path}: a loop must be in the tune and last at least {2 * BUFFER / rate:.1f} seconds")
        loop = start, end
    with Pool(2) as pool:
        return pool.map(one_side, [(rate, x[:, k], loop) for k in (0, 1)])


def read(data):
    """(rate, samples, loop in samples or None) of a .dsp file."""
    n, _, rate, looped, _, start, end, _ = struct.unpack_from(">IIIHHIII", data)
    coefs = np.array(struct.unpack_from(">16h", data, 0x1C)).reshape(8, 2)
    loop = tuple((v - HEADER * 2) // 16 * 14 + add for v, add in ((start, 0), (end, 14))) if looped else None
    return rate, decode(coefs, data[HEADER:], n), loop


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("encode")
    p.add_argument("wav")
    p.add_argument("out")
    p.add_argument("--loop", nargs=2, type=float, metavar=("START", "END"))
    p = sub.add_parser("decode")
    p.add_argument("name")
    p.add_argument("wav")
    p.add_argument("--iso", default=allbin.DEFAULT_ISO)
    args = ap.parse_args()
    if args.cmd == "encode":
        for side, data in zip("LR", make(args.wav, args.loop)):
            with open(f"{args.out}_{side}.dsp", "wb") as f:
                f.write(data)
        return
    from multiprocessing import Pool
    from scipy.io import wavfile
    sides = []
    if os.path.exists(args.name + "_L.dsp"):
        for side in "LR":
            with open(f"{args.name}_{side}.dsp", "rb") as f:
                sides.append(f.read())
    else:
        disc = allbin.Source(args.iso)
        files = disc.fst_files()
        if f"sound/BGM/{args.name}_L.dsp" not in files:
            raise SystemExit(f"the disc has no tune {args.name}")
        for side in "LR":
            _, at, size = files[f"sound/BGM/{args.name}_{side}.dsp"]
            sides.append(disc._read(at, size))
    with Pool(2) as pool:
        (rate, left, loop), (_, right, _) = pool.map(read, sides)
    wavfile.write(args.wav, rate, np.stack([left, right], 1).astype(np.int16))
    print(f"{len(left) / rate:.1f} s at {rate}" + (f", loop from {loop[0] / rate:.3f} to {loop[1] / rate:.3f} s" if loop else ""))


if __name__ == "__main__":
    main()
