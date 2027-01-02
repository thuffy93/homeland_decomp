#!/usr/bin/env python3
"""Makes one file of a set of mods that can be given to others, without any of the game's data.

    tools/modpatch.py [--iso ISO] make --name NAME --for DISC [--python ZIP] [--about TXT] OUT.pyz MOD.json...
    tools/modpatch.py [--iso ISO] check PACK.pyz

A test folder or a disc with mods is full of the game's data, so it can't be handed out.
The .pyz made here has only what isn't on the disc; for the rest it says where on the
player's own disc it is, also inside of packed files. It is a program too: started with
Python, it asks for the disc and writes a folder for Dolphin (tools/modinstall.py). Every
player gets the very same build that way, which online play needs (tools/packcheck.py).

    NAME   what the pack is called
    DISC   the disc it is for, in words, for the player: "Homeland (English r3)"

With --python and Python's own "Windows embeddable package (64-bit)", a .zip from python.org,
it also makes OUT.zip for players on Windows, who then need nothing else: they unpack it and
start Install.bat. --about names a text file for the top of its README.txt.

make ends with the check: no SAME bytes in a row of what the pack brings may be anywhere on
the disc, packed or unpacked. Only runs of a few repeating values are let through, such as
zeros. This finds copies. It doesn't find something of the game's that was changed all
over, such as a model made smaller, so know where a mod's models and pictures are from.
"""

import argparse
import functools
import hashlib
import io
import json
import multiprocessing
import os
import sys
import tempfile
import time
import zipfile

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402
import modinstall  # noqa: E402
import newcreature  # noqa: E402
import tfh  # noqa: E402
from comp import compress, decompress  # noqa: E402

INSTALL = """@echo off
cd /d "%~dp0"
if not exist "python\\python.exe" (
  echo Please unpack the whole .zip file first, then start Install.bat in the new folder.
  pause
  exit /b 1
)
set MODPACK_BAT=1
"python\\python.exe" "{pack}" "%~1"
echo.
pause
"""
README = """{name}
{line}
{about}
What you need: Dolphin, and your own disc image (.iso) of {disc}.
This download has nothing of the game itself in it. Your disc image is only read, not changed.

1. Unpack the whole .zip file. There should be 600 MB free on that drive.
2. Start Install.bat and choose your disc image. (Or drop the image onto Install.bat.)
   It checks the disc and makes the folder "{folder}". This takes about a minute.
3. In Dolphin, choose File > Open and open homeland.json in that folder.

Leave the disc image and the folder where they are: the game needs both. If you move one,
start Install.bat again.

Saves: the modpack uses the same memory card file as the game without mods. Make a copy of
your save before you play.
{online}
On Linux or a Mac, or with a Python of your own:  python3 "{pack}"
"""
ONLINE = """
Playing together online: everybody needs this same modpack, number {number}. The game turns away
players who have another one or none, with error 21009.
"""
PARTS = ("allbin.py", "comp.py", "packfolder.py", "tfh.py")  # what modinstall.py needs
SAME = 32     # copies of this many bytes are always found: STEP + WINDOW - 1 is less
WORTH = 24    # shorter ones aren't taken from the disc
WINDOW = STEP = 16
PLAIN = 4     # a window of so few different values says nothing
MANY = 64     # entries a process looks at in one go
FEW, ALL = 8, 1 << 30  # how many places a piece is compared with: in the first search, and later
LONG = 256    # nothing else is looked for within a copy of this length
BITS = 26


def words(data, start):
    a = np.frombuffer(data, np.uint8)[start:]
    return np.frombuffer(a[:len(a) & ~7].tobytes(), "<u8")


def mix(a, b):
    with np.errstate(over="ignore"):
        h = (a ^ (a >> np.uint64(31))) * np.uint64(0x9E3779B97F4A7C15) + (b ^ (b >> np.uint64(29))) * np.uint64(0xC2B2AE3D27D4EB4F)
        return h ^ (h >> np.uint64(32))


def every(data):
    """A number for the WINDOW bytes at each place."""
    n = len(data) - WINDOW + 1
    if n <= 0:
        return np.zeros(0, np.uint64)
    out = np.zeros(n, np.uint64)
    for k in range(8):
        w = words(data, k)
        h = mix(w[:-1], w[1:])
        out[k::8] = h[:len(out[k::8])]
    return out


def steps(data):
    """The same for each STEP bytes."""
    w = words(data, 0)
    w = w[:len(w) & ~1]
    return mix(w[::2], w[1::2])


def same(a, i, b, j):
    """How many bytes are the same from a[i] and b[j] on."""
    n, size = 0, 64
    while True:
        x, y = a[i + n:i + n + size], b[j + n:j + n + size]
        if x != y or not x:
            short = min(len(x), len(y))
            for k in range(short):
                if x[k] != y[k]:
                    return n + k
            return n + short
        n += len(x)
        size = min(size * 2, 1 << 16)


def same_before(a, i, b, j):
    n = 0
    while i > n and j > n and a[i - n - 1] == b[j - n - 1]:
        n += 1
    return n


class Wanted:
    """The places of some texts that aren't covered yet, to be looked for on the disc."""

    def __init__(self, texts, open_places):
        hashes, whose, where = [], [], []
        for k, (text, free) in enumerate(zip(texts, open_places)):
            at = np.flatnonzero(free[:max(0, len(text) - WINDOW + 1)])
            hashes.append(every(text)[at])
            whose.append(np.full(len(at), k, np.int32))
            where.append(at.astype(np.int32))
        h = np.concatenate(hashes)
        order = np.argsort(h, kind="stable")
        self.texts = texts
        self.h, self.whose, self.where = h[order], np.concatenate(whose)[order], np.concatenate(where)[order]
        self.maybe = np.zeros(1 << BITS, bool)
        self.maybe[(h >> np.uint64(64 - BITS)).astype(np.int64)] = True

    def find(self, name, data, most):
        """[(text, place, name, place in data, length)] of the copies in data, of each piece at most so many."""
        h = steps(data)
        out, last, inside = [], {}, 0
        at = np.flatnonzero(self.maybe[(h >> np.uint64(64 - BITS)).astype(np.int64)])
        first, end = np.searchsorted(self.h, h[at], "left"), np.searchsorted(self.h, h[at], "right")
        real = first < end
        for s, a, b in zip(at[real].tolist(), first[real].tolist(), end[real].tolist()):
            j = s * STEP
            if j + WINDOW <= inside or len(set(data[j:j + WINDOW])) <= PLAIN:
                continue
            for k in range(a, min(b, a + most)):
                t, i = int(self.whose[k]), int(self.where[k])
                if last.get((t, i - j), -1) > j:
                    continue  # within the one before
                text = self.texts[t]
                n = same(text, i, data, j)
                if n < WINDOW:
                    continue
                last[t, i - j] = j + n
                if n >= LONG and most < ALL:
                    inside = j + n
                back = same_before(text, i, data, j)
                if n + back >= WORTH:
                    out.append((t, i - back, name, j - back, n + back))
        return out


WANTED = DISC = MOST = FOLDER = None  # what the processes of a search share


def start(iso):
    global DISC
    DISC = tfh.Disc(iso)


def unpacked(name):
    """An unpacked entry, kept in a file as each search needs all of them."""
    path = os.path.join(FOLDER.name, str(name))
    if os.path.exists(path):
        with open(path, "rb") as f:
            return f.read()
    data = decompress(DISC.entry(name))
    with open(path, "wb") as f:
        f.write(data)
    return data


def look(names):
    """What find() has for some of the disc: entries by number, or a file by name."""
    out = {}
    for name in names:
        kinds = [(name, DISC.entry(name) if isinstance(name, int) else modinstall.Sources(DISC)[name])]
        if isinstance(name, int) and kinds[0][1][:4] == b"COMP":
            kinds.append((f"u{name}", unpacked(name)))
        for name2, data in kinds:
            for hit in WANTED.find(name2, data, MOST):
                # Of copies that begin at the same place, the longest will do.
                if hit[:2] not in out or out[hit[:2]][4] < hit[4]:
                    out[hit[:2]] = hit
    return list(out.values())


@functools.lru_cache
def different(disc):
    """The entries of all.bin without those that are the same as an earlier one."""
    return sorted({hashlib.sha1(disc.entry(i)).digest(): i for i in reversed(range(allbin.ENTRY_COUNT))}.values())


def search(iso, disc, texts, free, most=FEW):
    """Copies of the texts' free places on the whole disc, apart from music and films."""
    global WANTED, MOST, FOLDER
    WANTED, MOST = Wanted(texts, free), most
    FOLDER = FOLDER or tempfile.TemporaryDirectory()
    jobs = [[n] for n, (_, _, size) in disc.src.fst_files().items()
            if n != "all.bin" and not n.startswith(("movie/", "sound/"))] + [["main.dol"]]
    once = different(disc)
    jobs += [once[k:k + MANY] for k in range(0, len(once), MANY)]
    with multiprocessing.get_context("fork").Pool(min(8, os.cpu_count() or 1), start, (iso,)) as pool:
        return [hit for hits in pool.imap_unordered(look, jobs) for hit in hits]


def cover(text, hits):
    """Parts of a text: of the copies that reach here always the one that goes furthest, and what is between them."""
    hits = sorted((h[1], h[1] + h[4], str(h[2]), h[2], h[3]) for h in hits)
    parts, at, k, best = [], 0, 0, (0, 0)
    while at < len(text):
        while k < len(hits) and hits[k][0] <= at:
            best = max(best, hits[k], key=lambda h: h[1])
            k += 1
        if best[1] - at >= WINDOW:
            parts.append([best[3], best[4] + at - best[0], best[1] - at])
            at = best[1]
            continue
        end = hits[k][0] if k < len(hits) else len(text)
        if parts and len(parts[-1]) == 1:
            parts[-1][0] += end - at
        else:
            parts.append([end - at])
        at = end
    return parts


def places(text, parts):
    """Which places of a text aren't taken from the disc."""
    free, at = np.zeros(len(text), bool), 0
    for p in parts:
        if len(p) == 1:
            free[at:at + p[0]] = True
        at += p[-1]
    return free


def take_apart(iso, disc, targets):
    """{name: contents} as the pack's "changed" and the bytes of new.bin."""
    sources, files = modinstall.Sources(disc), disc.src.fst_files()
    by_size = {}
    for i in range(allbin.ENTRY_COUNT):
        by_size.setdefault(disc.offsets[i + 1] - disc.offsets[i], []).append(i)
    changed, texts, owns = [], [], []
    for name, data in sorted(targets.items(), key=lambda kv: (isinstance(kv[0], str), kv[0])):
        item = {"name": name, "sha1": modinstall.sha1(data)}
        text, own = data, sources[name] if isinstance(name, int) or name == "main.dol" or name in files else b""
        if data[:4] == b"COMP" and not any(disc.entry(i) == data for i in by_size.get(len(data), ())):
            text = decompress(data)
            if compress(text) != data:
                raise SystemExit(f"{name} was packed by another program; pack it with tools/comp.py")
            item["pack"] = True
            own = decompress(own) if own[:4] == b"COMP" else own
            name = f"u{name}"
        changed.append(item)
        texts.append(text)
        owns.append((name, own))

    global WANTED
    found = [[] for _ in texts]
    for k, (name, own) in enumerate(owns):  # most of a changed file is where it was
        WANTED = Wanted([texts[k]], [np.ones(len(texts[k]), bool)])
        found[k] = [(k, *h[1:]) for h in WANTED.find(name, own, FEW)]
    parts = [cover(t, f) for t, f in zip(texts, found)]
    for most in (FEW, ALL, ALL, ALL):
        hits = search(iso, disc, texts, [places(t, p) for t, p in zip(texts, parts)], most)
        for h in hits:
            found[h[0]].append(h)
        parts = [cover(t, f) for t, f in zip(texts, found)]
        if all(h[4] < SAME for h in hits):
            break
    new = bytearray()
    for item, text, p in zip(changed, texts, parts):
        item["parts"], at = p, 0
        for part in p:
            if len(part) == 1:
                new += text[at:at + part[0]]
            at += part[-1]
        assert at == len(text)
    return changed, bytes(new)


def originals(iso, disc, pack, new):
    """The copies from the disc of SAME bytes or more that are in a pack's own bytes."""
    texts, at = [], 0
    for item in pack["changed"]:
        for part in item["parts"]:
            if len(part) == 1:
                texts.append(new[at:at + part[0]])
                at += part[0]
    texts = [t for t in texts if len(t) >= SAME] or [b""]
    return [h for h in search(iso, disc, texts, [np.ones(len(t), bool) for t in texts], ALL) if h[4] >= SAME]


def base(disc, name):
    """What the installer checks a player's disc for."""
    files = {"main.dol": (len(disc.src.dol), modinstall.sha1(disc.src.dol))}
    for path, (_, at, size) in disc.src.fst_files().items():
        if path == "all.bin" or path.endswith(".rel"):
            files[path] = (size, modinstall.sha1(disc.src._read(at, size)))
    return {"name": name, "files": files}


def read(path):
    with zipfile.ZipFile(path) as z:
        return json.loads(z.read("pack.json")), z.read("new.bin")


def cmd_check(args):
    began = time.time()
    disc = tfh.Disc(args.iso)
    pack, new = read(args.pack)
    found = originals(args.iso, disc, pack, new)
    for _, _, name, at, size in found[:20]:
        print(f"{size} bytes are on the disc: {name} at {at:#x}")
    if found:
        raise SystemExit("the pack has data of the game's in it; don't hand it out")
    print(f"{args.pack}: {len(new)} bytes of its own, none copied from the disc ({time.time() - began:.0f} s)")
    modinstall.check_disc(disc, pack["base"])
    modinstall.put_together(disc, pack, new)
    print(f"{len(pack['changed'])} files come out as they should")


def cmd_make(args):
    disc = tfh.Disc(args.iso)
    entries, files, mark = newcreature.make(disc, args.mods)
    known = disc.src.fst_files()
    original = lambda n: disc.src.dol if n == "main.dol" else disc.src._read(*known[n][1:])  # noqa: E731
    targets = {n: bytes(d) for n, d in {**entries, **files}.items()}
    for n in [n for n in files if targets[n] == original(n)]:
        del targets[n]
    targets.setdefault("main.dol", bytes(files["main.dol"]))  # always written, as it has the offsets
    began = time.time()
    changed, new = take_apart(args.iso, disc, targets)
    print(f"{sum(map(len, targets.values()))} bytes changed or moved, {len(new)} of them new ({time.time() - began:.0f} s)")
    pack = {"format": modinstall.FORMAT, "name": args.name, "number": f"{mark:08X}" if mark else None,
            "base": base(disc, args.disc), "changed": changed}
    out = io.BytesIO()
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        def add(name, data):  # with a fixed date, so that the same pack is the same file
            z.writestr(zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0)), data, zipfile.ZIP_DEFLATED, 9)
        for name in PARTS + ("modinstall.py",):
            with open(os.path.join(HERE, name), "rb") as f:
                add("__main__.py" if name == "modinstall.py" else name, f.read().replace(b"\r\n", b"\n"))
        add("pack.json", json.dumps(pack, separators=(",", ":")))
        add("new.bin", new)
    with open(args.pack, "wb") as f:
        f.write(out.getvalue())
    bundle = os.path.splitext(args.pack)[0] + ".zip"
    print(f"wrote {args.pack}, {len(out.getvalue())} bytes, sha256 {hashlib.sha256(out.getvalue()).hexdigest()}")
    try:
        cmd_check(args)
    except BaseException:
        os.remove(args.pack)
        raise
    if args.python:
        write_bundle(args, pack, out.getvalue(), bundle)


def write_bundle(args, pack, program, path):
    """The .zip for Windows: the pack, Python, a file to start and one to read."""
    file = os.path.basename(args.pack)
    folder = os.path.splitext(file)[0]
    about = ""
    if args.about:
        with open(args.about, encoding="utf-8") as f:
            about = "\n" + f.read().strip() + "\n"
    readme = README.format(name=pack["name"], line="=" * len(pack["name"]), about=about, disc=args.disc, pack=file, folder=folder,
                           online=ONLINE.format(number=pack["number"]) if pack["number"] else "")
    files = {file: program, "Install.bat": INSTALL.format(pack=file), "README.txt": readme}
    with zipfile.ZipFile(args.python) as z:
        if "python.exe" not in z.namelist():
            raise SystemExit(f"{args.python} isn't Python's embeddable package")
        files.update({"python/" + n: z.read(n) for n in z.namelist()})
    with zipfile.ZipFile(path, "w") as z:
        for name, data in files.items():
            if isinstance(data, str):
                data = data.replace("\n", "\r\n").encode()
            z.writestr(zipfile.ZipInfo(f"{folder}/{name}", (1980, 1, 1, 0, 0, 0)), data, zipfile.ZIP_DEFLATED, 9)
    print(f"wrote {path}, {os.path.getsize(path)} bytes, for players on Windows")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", help="the disc; mods/playtest.json's if left out")
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("make")
    p.add_argument("--name", required=True)
    p.add_argument("--for", dest="disc", required=True)
    p.add_argument("--python", help="Python's embeddable package for Windows, a .zip")
    p.add_argument("--about", help="a text file about the mods")
    p.add_argument("pack")
    p.add_argument("mods", nargs="+", metavar="mod")
    p = sub.add_parser("check")
    p.add_argument("pack")
    args = ap.parse_args()
    if not args.iso:
        with open(os.path.join(HERE, "..", "mods", "playtest.json")) as f:
            args.iso = json.load(f)["iso"]
    {"make": cmd_make, "check": cmd_check}[args.cmd](args)


if __name__ == "__main__":
    main()
