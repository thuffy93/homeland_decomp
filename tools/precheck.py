#!/usr/bin/env python3
"""Shows a mod's new creatures beside those of their area, before anyone plays it.

    tools/precheck.py [--iso ISO] [--out DIR] MOD.json...

Builds the mods (tools/newcreature.py, with all its checks, but writes no disc) and
makes one picture for each new creature and area: a line-up at the sizes the game
draws them, and for people a map of who stands where. Under it, and in the terminal,
are remarks on what doesn't fit in (they are hints; nothing is refused for them):

    size       taller or smaller than everyone else there
    colors     lighter, darker, stronger or paler than everyone else's
    place      no ground there, too close to somebody, or far from everybody
    scripts    a mode of the game in which the creature isn't there

The light is only close to the game's: one lamp, and each material's own shadow color.
Which of an area's people are there depends on the story; the picture has all of them.
"""

import argparse
import contextlib
import io
import json
import math
import os
import re
import statistics
import struct
import sys
from multiprocessing import Pool

import numpy as np
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402
import cndy  # noqa: E402
import mods  # noqa: E402
import newcreature  # noqa: E402
import script  # noqa: E402
import tfh  # noqa: E402
import tfh_gltf as G  # noqa: E402
from comp import decompress  # noqa: E402

BACK = 40  # mods.draw's background
SIZE = 420  # pixels for the tallest
MODES = {14753: "solo story", 14754: "other modes"}


class Area:
    """Who is in an area, from its scripts, and its ground."""

    def __init__(self, disc, worlds, zone, group, entries):
        self.zone = zone
        first = group(zone * 7)[0]
        self.people, self.monsters, self.modes = {}, set(), {}
        for e in newcreature.zone_scripts(disc, group, zone):
            s = cndy.Cndy(entries.get(e) or disc.entry(e))
            world = script.world_of(s, worlds)
            found = self.read(script.to_text(s, worlds))
            self.modes.setdefault(MODES[world.entry], set()).update(found)
        # The points come first in the route data; its counts are in threes, one for each kind of node.
        d = disc.entry(first + 6)
        count = sum(struct.unpack_from(">3H", d, 0))
        self.points = [struct.unpack_from(">2f", d, 24 + 8 * i) for i in range(count)]
        d = disc.entry(first + 4)
        count, = struct.unpack_from(">H", d, 0)
        v = np.frombuffer(d, ">f4", 3 * count, 2).reshape(-1, 3).astype(float)
        p = 2 + 12 * count
        p += 2 + 4 * struct.unpack_from(">H", d, p)[0]
        cells, = struct.unpack_from(">H", d, p)
        p += 2
        self.ground = []
        for _ in range(cells):
            n, = struct.unpack_from(">H", d, p)
            self.ground += list(v[np.frombuffer(d, ">u2", 3 * n, p + 18).reshape(-1, 3).astype(int)])
            p += 18 + 7 * n
        self.ground = np.array(self.ground)

    def read(self, text):
        """The creatures a script names; people as {id: [name, places]}."""
        found = set()
        for part in re.split(r"^class ", text, flags=re.M)[1:]:
            ops = [x.strip() for x in part.split("\n")]
            name = re.search(r'push "([^"]*)"\n    call setName 1', part)
            name = name[1] if name and name[1].strip() else part.split(" ")[0].replace("Croats_", "")
            for k, op in enumerate(ops):
                m = re.match(r"(?:callobj|call) (createCitizen|createCitizenXZ|createCitizenWithName|addSpawn) \d", op)
                if not m:
                    continue
                pushes = [self.constant(x) for x in ops[max(0, k - 6):k]]
                if m[1] == "addSpawn":
                    if pushes[-2] is not None:
                        self.monsters.add(pushes[-2])
                        found.add(pushes[-2])
                    continue
                pushes = pushes[:-1] if ops[k - 1] in ("arg 0", "self") else pushes  # the zone
                wanted = pushes[-4:-2] + [tuple(pushes[-2:])] if m[1] == "createCitizenXZ" else pushes[-3:]
                if not isinstance(wanted[0], int):  # worked out by the script
                    continue
                person = self.people.setdefault((wanted[0], name), set())
                person.add(wanted[2])
                found.add(wanted[0])
        return found

    @staticmethod
    def constant(op):
        m = re.fullmatch(r"push(0|1)|push8 (\d+)|push (-?\d+)|push (\S+)f", op)
        return None if not m else float(m[4]) if m[4] else int(m[1] or m[2] or m[3])

    def places(self, who):
        """The places of somebody as (x, z)."""
        out = [self.points[p] if isinstance(p, int) and p < len(self.points) else p for p in self.people[who]]
        return [p for p in out if isinstance(p, tuple) and None not in p]

    def height(self, x, z):
        """The heights of the ground at a place."""
        a, b, c = self.ground[:, 0], self.ground[:, 1], self.ground[:, 2]
        d = (b[:, 2] - c[:, 2]) * (a[:, 0] - c[:, 0]) + (c[:, 0] - b[:, 0]) * (a[:, 2] - c[:, 2])
        with np.errstate(divide="ignore", invalid="ignore"):
            u = ((b[:, 2] - c[:, 2]) * (x - c[:, 0]) + (c[:, 0] - b[:, 0]) * (z - c[:, 2])) / d
            v = ((c[:, 2] - a[:, 2]) * (x - c[:, 0]) + (a[:, 0] - c[:, 0]) * (z - c[:, 2])) / d
        ok = (u >= 0) & (v >= 0) & (u + v <= 1)
        return sorted((u * a[:, 1] + v * b[:, 1] + (1 - u - v) * c[:, 1])[ok])


def posed(member, animation):
    nodes = tfh.parse(member)["nodes"]
    if animation:
        curves, length = G.animation_of(animation)
        G.pose(nodes, curves, 0)
    return nodes


def bounds(job):
    """The box of a creature as it stands, in the game's units."""
    member, animation, scale = job
    nodes = posed(member, animation)
    world = G.worlds(nodes)
    out = []
    for i in G.skinned_meshes(nodes):
        mesh = nodes[i]
        pos = np.frombuffer(mesh["pos"], ">f4").reshape(-1, 3).astype(float)
        bones = [world[r["ref"][1]] @ np.vstack([np.reshape(nodes[r["ref"][1]]["invBind"], (3, 4)), [0, 0, 0, 1]])
                 for r in mesh["joints"]]
        groups = np.array([sum(e["e"][1] * bones[e["e"][0]] for e in g["entries"]) for g in mesh["groups"]])
        for p, v, _ in G.triangles(mesh):
            m = groups[[p["mtx"][k // 3]["group"] for k in v["m"]]]
            out.append(np.einsum("nij,nj->ni", m[:, :3, :3], pos[v["p"]]) + m[:, :3, 3])
    out = np.concatenate(out) * scale
    return out.min(0), out.max(0)


def portrait(job):
    """A picture, its mask, and the mean brightness and strength of its colors (0 to 1)."""
    member, animation, scale, low, high, extent, size = job
    nodes = posed(member, animation)
    middle = np.array([(low[0] + high[0]) / 2, low[1] + extent * 0.46, (low[2] + high[2]) / 2]) / scale
    img = mods.draw(nodes, 0.35, size, (middle, extent / scale), 0.08, lit=True)
    mask = (img != BACK).any(-1)
    c = img[mask] / 255
    top, bottom = c.max(-1), c.min(-1)
    return img, mask, float(top.mean()), float(((top - bottom) / np.maximum(top, 1e-6)).mean())


def font(size):
    return ImageFont.load_default(size)


def line_up(cast, extent):
    """The portraits side by side on one floor, the new one marked. cast: [(label, new, portrait, height)]"""
    tiles = []
    for label, new, (img, mask, *_), height in cast:
        columns = np.flatnonzero(mask.any(0))
        a, b = max(0, columns[0] - 14), min(img.shape[1], columns[-1] + 15)
        tile = Image.new("RGB", (max(b - a, 110), img.shape[0] + 48), (58, 74, 58) if new else (BACK,) * 3)
        part = np.where(mask[:, a:b, None], img[:, a:b], np.array(tile.getpixel((0, 0)), np.uint8))
        tile.paste(Image.fromarray(part.astype(np.uint8)), ((tile.width - (b - a)) // 2, 0))
        draw = ImageDraw.Draw(tile)
        for k, text in enumerate((label, f"{height:.1f}")):
            draw.text((tile.width / 2, img.shape[0] + 12 + 20 * k), text, (255, 255, 255), font(14), "mm")
        tiles.append(tile)
    out = Image.new("RGB", (sum(t.width for t in tiles) + 2 * len(tiles), tiles[0].height), (0, 0, 0))
    x = 0
    for t in tiles:
        out.paste(t, (x, 0))
        x += t.width + 2
    return out


def chart(area, who, spot, size=520):
    """The ground around a new person from above, with everybody's places."""
    reach = 45
    out = Image.new("RGB", (size, size), (20, 24, 32))
    draw = ImageDraw.Draw(out)
    at = lambda p: ((p[0] - spot[0]) / reach * size / 2 + size / 2, (p[1] - spot[1]) / reach * size / 2 + size / 2)  # noqa: E731
    near = area.ground[(abs(area.ground[:, :, [0, 2]] - np.array(spot)).min(1) < reach).all(-1)]
    low, high = (near[:, :, 1].min(), near[:, :, 1].max()) if len(near) else (0, 1)
    for t in sorted(near, key=lambda t: t[:, 1].mean()):
        k = int(60 + 90 * (t[:, 1].mean() - low) / max(high - low, 1e-6))
        draw.polygon([at((p[0], p[2])) for p in t], (k, k + 8, k - 12))
    names = {}
    for other in area.people:
        for p in area.places(other):
            if other[0] != who:
                names.setdefault(p, []).append(other[1].replace("_", " "))
    taken = []
    for p, label in sorted(names.items(), key=lambda n: at(n[0])[1]):
        x, y = at(p)
        if 0 <= x < size and 0 <= y < size:
            draw.ellipse([x - 5, y - 5, x + 5, y + 5], (240, 200, 90))
            down = y
            while any(abs(down - b) < 13 and abs(x - a) < 90 for a, b in taken):
                down += 13
            taken.append((x, down))
            draw.text((x + 8, down), ", ".join(label), (240, 220, 170), font(12), "lm")
    x, y = at(spot)
    draw.ellipse([x - 8, y - 8, x + 8, y + 8], (120, 240, 120), (0, 0, 0))
    draw.line([size - 10 - 10 / reach * size / 2, size - 12, size - 10, size - 12], (255, 255, 255), 2)
    draw.text((size - 12, size - 24), "10", (255, 255, 255), font(12), "rm")
    draw.text((8, 12), "from above; lighter ground is higher", (200, 200, 200), font(12), "lm")
    return out


def remarks(job, area, cast, person):
    """What doesn't fit in, as [(a problem?, text)]."""
    out = []
    _, _, (_, _, light, strong), tall = next(c for c in cast if c[1])
    others = [c for c in cast if not c[1]]
    few = 0.3 if len(others) < 4 else 0  # a few say little about what fits in
    if others:
        def compare(value, values, more, less, room):
            lo, hi = min(values), max(values)
            word = more if value > hi * (1 + room + few) else less if value < lo * (1 - room - few) else None
            return word, f"{value:.2f}, the others {lo:.2f} to {hi:.2f}"

        for what, value, values, more, less, room in (
                ("size", tall, [c[3] for c in others], "taller than everyone there", "smaller than everyone there", 0.02),
                ("brightness", light, [c[2][2] for c in others], "lighter than everyone there",
                 "darker than everyone there", 0),
                ("color strength", strong, [c[2][3] for c in others], "stronger colors than everyone there",
                 "paler than everyone there", 0)):
            word, numbers = compare(value, values, more, less, room)
            out.append((bool(word), f"{what}: {word or 'fits in'} ({numbers})"))
    if person:
        x, z = person["at"]
        heights = area.height(x, z)
        out.append((not heights, f"ground: {'none there' if not heights else 'height ' + ', '.join(f'{h:.1f}' for h in heights)}"))
        places = {who: area.places(who) for who in area.people if who[0] != job["new"]}
        places = {who: ps for who, ps in places.items() if ps}
        gaps = sorted((min(math.dist(p, (x, z)) for p in ps), who[1]) for who, ps in places.items())
        if gaps:
            apart = [min(math.dist(p, q) for w, qs in places.items() if w != who for q in qs)
                     for who, ps in places.items() for p in ps if len(places) > 1]
            far = max(apart, default=0)
            close, nearest = gaps[0][0] < 2.5, gaps[0][1].replace("_", " ")
            word = "too close to" if close else "far from everybody; nearest is" if apart and gaps[0][0] > max(
                2 * statistics.median(apart), 12) else "near"
            out.append((word != "near", f"place: {word} {nearest}, {gaps[0][0]:.1f} away"
                        + (f" (the loneliest there: {far:.1f})" if apart else "")))
    for mode, found in area.modes.items():
        here = job["new"] in found
        kinds = {who[0] for who in area.people} if person else area.monsters
        empty = not found & kinds
        out.append((not here and not empty, f"{mode}: " + ("is there" if here else "nobody is placed there by the area's script"
                                                           if empty else "NOT there, though others are")))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("mods", nargs="+", metavar="mod")
    ap.add_argument("--iso", help="the disc the mods are for; mods/playtest.json's if left out")
    ap.add_argument("--out", help="folder for the pictures; precheck in playtest.json's if left out")
    args = ap.parse_args()
    if not args.iso or not args.out:
        with open(os.path.join(HERE, "..", "mods", "playtest.json")) as f:
            config = json.load(f)
        args.iso = args.iso or config["iso"]
        args.out = args.out or os.path.join(config["folder"], "precheck")
    disc = tfh.Disc(args.iso)
    said = io.StringIO()
    with contextlib.redirect_stdout(said):
        entries, _, _ = newcreature.make(disc, args.mods)
    limits = [x for x in said.getvalue().split("\n") if " models, " in x]
    jobs = [newcreature.load(disc, m) for m in args.mods if "pack" in newcreature.read(m)]
    worlds = script.worlds(disc)
    raw = disc.src.dol_bytes(allbin.GROUP_TABLE, 4 * allbin.GROUP_COUNT)
    group = lambda g: struct.unpack_from(">HH", raw, 4 * g)  # noqa: E731
    module = newcreature.Module(disc, "alone")
    kinds = module.get("gCreatureKindTable", 620, 0)
    os.makedirs(args.out, exist_ok=True)

    def model(creature, packs):
        """(model, standing animation, scale) of a creature from the packs of an area."""
        row = struct.unpack_from(">17i", module.get("gCreatureAnims", 68, kinds[creature]))
        have = {struct.unpack_from(">I", m)[0]: m for p in packs for m in p}
        if row[0] not in have:
            return None
        return have[row[0]], have.get(row[1]), struct.unpack(">6f", module.get("gModelInfo", 24, creature))[4]

    problems = 0
    with Pool(min(8, os.cpu_count() or 1)) as pool:
        for job in jobs:
            name = job["spec"]["name"]
            row = struct.unpack_from(">17i", module.get("gCreatureAnims", 68, kinds[job["like"]]))
            mine = {struct.unpack_from(">I", m)[0]: m for m in tfh.split(decompress(job["pack"]))}
            scale = job["spec"].get("scale", struct.unpack(">6f", module.get("gModelInfo", 24, job["like"]))[4])
            for zone in sorted({*job["zones"], *job["people"]}):
                person = job["people"].get(zone)
                area = Area(disc, worlds, zone, group, entries)
                first, count = group(zone * 7 + 4)
                packs = [tfh.split(decompress(disc.entry(e))) for e in range(first, first + count)]
                new = {j["new"] for j in jobs}
                cast = {}  # one of each look: {model: (label, model, animation, scale)}
                who = area.people if person else [(m, module.name(m)) for m in sorted(area.monsters)]
                for creature, label in who:
                    found = model(creature, packs) if creature not in new else None
                    if found:
                        cast.setdefault((kinds[creature], found[2]), (label.replace("_", " ")[:16], *found))
                cast = [(name, mine[job["ids"][row[0]]], mine.get(job["ids"].get(row[1])), scale), *cast.values()]
                boxes = pool.map(bounds, [c[1:] for c in cast])
                extent = max(max(high[1] - low[1], np.hypot(high[0] - low[0], high[2] - low[2]) * 0.95) for low, high in boxes) * 1.12
                pictures = pool.map(portrait, [(*c[1:], *b, extent, SIZE) for c, b in zip(cast, boxes)])
                cast = [(c[0], k == 0, p, b[1][1] - b[0][1]) for k, (c, p, b) in enumerate(zip(cast, pictures, boxes))]
                cast = sorted(cast, key=lambda c: c[3])
                notes = remarks(job, area, cast, person)
                notes += [(False, "limits: " + x.split(": ")[1]) for x in limits if str(zone) in re.findall(r"\d+", x.split(":")[0])]
                problems += sum(bad for bad, _ in notes)

                top = line_up(cast, extent)
                side = chart(area, job["new"], person["at"]) if person else None
                text_at = side.width + 20 if side else 12
                sheet = Image.new("RGB", (max(top.width, text_at + 760), top.height + (side.height if side else 40 + 24 * len(notes))),
                                  (28, 28, 28))
                sheet.paste(top, (0, 0))
                if side:
                    sheet.paste(side, (0, top.height))
                draw = ImageDraw.Draw(sheet)
                draw.text((text_at, top.height + 20), f"{name} in area {zone}", (255, 255, 255), font(20), "lm")
                print(f"{name} in area {zone}")
                for k, (bad, text) in enumerate(notes):
                    draw.text((text_at, top.height + 52 + 24 * k), ("LOOK  " if bad else "ok  ") + text,
                              (255, 170, 110) if bad else (170, 210, 170), font(14), "lm")
                    print("  LOOK " if bad else "  ok   ", text)
                path = os.path.join(args.out, f"{re.sub(r'[^a-z0-9]+', '-', name.lower())}-{zone}.png")
                sheet.save(path)
                print("  picture:", path)
    print(f"{problems} things to look at" if problems else "nothing stands out")


if __name__ == "__main__":
    main()
