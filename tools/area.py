#!/usr/bin/env python3
"""Reads and writes the files that make up an area (a "zone").

    tools/area.py [--iso ISO] test             every area read and written again
    tools/area.py [--iso ISO] show ZONE...     what is in an area, and where its exits lead
    tools/area.py [--iso ISO] links            the areas that no other one leads to

An area has seven groups of files (gZoneFileRanges in main.dol, 7 per area):

    0  header, two scripts, layout, ground, walls, route: what the host half of the game reads
    1  the header again
    2  models of the scenery, 3 their animations, 4 the creatures
    5  layout, ground, walls and route again, for the client half, a file that isn't known,
       and the two pictures of the map
    6  more pictures; many areas have none

The readers are in src/shared/zone/SerLoader.cpp (CameraField::LoadFile3 to LoadFile6):

    layout  the pieces of scenery: model, animation, its start, place, turn, size, layer, flags
    ground  corners (x, y, z), the outer edges, and cells with bounds, triangles and a kind each
    walls   for a piece of the layout, triangles on x and z that can't be walked into
    route   points, gates (lines), regions and spots, each for all modes, for the solo story
            only and for the others only; then links: (which of those, the area it leads to,
            and which of that one's you arrive at)

A mod.json with "area" (built by tools/playtest.py or tools/newcreature.py) puts an area of
our own in the place of one the game has no way into:

    area     the area whose place it takes (one that `links` lists)
    name     what it is called: the banner shown to those who arrive (at most 40 or so letters)
    model    a .glb: what is seen, and what isn't: meshes named walk... are the ground one can
             walk on, meshes named wall... what is in the way there
             What a skill does can depend on the ground: walk-earth..., walk-sand..., walk-stone...
             (also floors of wood) or walk-water...; any other walk... is grass
             Characters' shadows fall on meshes named ground..., which become a model of their own
    module   an unused module id for the model; the next one is for the ground
    music    the name of a tune in the game's scripts (class BgmManager), or a tune of our own:
             {"file": a .wav, "loop": [start, end] in seconds, "volume": 90 if left out}.
             It takes the number of a tune that nothing plays (TUNE), so there can be one
    map      a picture of 320 by 200 for the map, put on the wooden board that the area has as its map
    god      {"at": [x, y], "kind": 0 or 1}, its mark on the map of the world of the host, who plays as
             the god (tools/godview.py); without it the host can't look at the area
    signs    [{"at": [x, z], "map": [x, y]}]  where one can read the map, and the place on it that is marked
    monsters [{"region": [[x, z], ..], "kinds": {creature id: weight}, "first": how many there are
               at first, "most": how many there can be}]  the region is convex; the ids are those of
             the slimes of area 16 or of creatures like them, whose class they get
    boss     {"class": a name, "kind": creature id, "at": [x, z], "facing": radians, "techs": [number,
             ..], "says": {"finds", "loses", "acts": a page}, "mark": N}  one that is there whenever
             somebody comes who hasn't beaten it: mark N (5 to 31, tools/marks.py) is given to
             all the players in the area when it falls
    shop     {"name": "Shopkeep", "kind": creature id, "at": [x, z], "facing": radians,
              "greeting": page, "goods": {item number: price}}  at most 15 goods
    packs    [entry, ..]  original packs of the creatures that are there, such as the shopkeeper's
    exits    [{"gate": [x, z, x, z],        the line one leaves by, seen from inside from left to right
               "to": an area,
               "there": {"at": [x, z], "radius": how near one must come to be taken here,
                         "arrive": [x, z],  where one comes back to
                         "pieces": [..]}}]  scenery put there, of models that area has: "model", "at"
                                            [x, y, z] and, if wanted, "turn", "size" and "wall" (the
                                            half width of what is in the way)

One arrives in an area 4 units inside the middle of the gate. In the other area the way in and
the place one comes back to are spots, which are the last of the nodes: so the numbers that
area's scripts use stay the same. The banner and a second model take the places of files of other unused areas.
"""

import argparse
import copy
import json
import math
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import numpy as np  # noqa: E402

import accessories  # noqa: E402
import allbin  # noqa: E402
import banner  # noqa: E402
import cndy  # noqa: E402
import dsp  # noqa: E402
import mods  # noqa: E402
import rig  # noqa: E402
import marks  # noqa: E402
import script  # noqa: E402
import tfh  # noqa: E402
import tfh_gltf as G  # noqa: E402
import tfh_mesh  # noqa: E402
import tpl  # noqa: E402

GROUPS = 7
COUNT = 326  # the groups after these areas' are something else
NONE = 0xFFFFFFFF
MODES = ("all", "story", "other")
# Developers' test areas that no exit and no other area's script leads to. (Area 156's script leads to 296.)
UNUSED = range(300, 323)
EMPTY_SCRIPTS = (13759, 13760)  # area 302's, for the solo story and for the other modes
SHOP_AREA, SLIME_AREA = 41, 16  # whose scripts have the classes for shops and slimes
SHOP_HEAD = {1: "CitizenShop 6 663", 2: "CitizenShop 7 664"}  # the shopkeepers' slots and first method there
PLAIN_MODEL = 14468  # area 320's: a model whose kinds of parts ours are copied from
BODY = 3.0  # what the largest playable characters need on each side (GetModelSize); most need 2


class Reader:
    def __init__(self, data):
        self.d, self.at = data, 0

    def __call__(self, form):
        v = struct.unpack_from(">" + form, self.d, self.at)
        self.at += struct.calcsize(">" + form)
        return v if len(v) > 1 else v[0]

    def many(self, n, form):
        return [self(form) for _ in range(n)]


def read_layout(r):
    return [dict(zip(("model", "anim", "start", "pos", "rot", "scale", "layer", "flags"),
                     (v[0], v[1], v[2], v[3:6], v[6:9], v[9:12], v[12], v[13])))
            for v in r.many(r("I"), "IIf3f3f3fII")]


def write_layout(pieces):
    return struct.pack(">I", len(pieces)) + b"".join(
        struct.pack(">IIf3f3f3fII", p["model"], p["anim"], p["start"], *p["pos"], *p["rot"], *p["scale"],
                    p["layer"], p["flags"]) for p in pieces)


def read_ground(r):
    g = {"corners": r.many(r("H"), "3f"), "edges": r.many(r("H"), "2H"), "cells": []}
    for _ in range(r("H")):
        n = r("H")
        g["cells"].append({"bounds": r("4f"), "tris": r.many(n, "3H"), "kinds": r.many(n, "B")})
    return g


def write_ground(g):
    out = struct.pack(">H", len(g["corners"])) + b"".join(struct.pack(">3f", *c) for c in g["corners"])
    out += struct.pack(">H", len(g["edges"])) + b"".join(struct.pack(">2H", *e) for e in g["edges"])
    out += struct.pack(">H", len(g["cells"]))
    for c in g["cells"]:
        out += struct.pack(">H4f", len(c["tris"]), *c["bounds"]) + b"".join(struct.pack(">3H", *t) for t in c["tris"])
        out += bytes(c["kinds"])
    return out


def read_walls(r):
    out = []
    for _ in range(r("I")):
        piece, tris, corners = r("3H")
        out.append({"piece": piece, "corners": r.many(corners, "2f"), "tris": r.many(tris, "3H")})
    return out


def write_walls(walls):
    return struct.pack(">I", len(walls)) + b"".join(
        struct.pack(">3H", w["piece"], len(w["tris"]), len(w["corners"])) +
        b"".join(struct.pack(">2f", *c) for c in w["corners"]) +
        b"".join(struct.pack(">3H", *t) for t in w["tris"]) for w in walls)


def read_route(r):
    counts = [r("3H") for _ in range(4)]
    route = {"points": [r.many(n, "2f") for n in counts[0]], "gates": [r.many(n, "4fB") for n in counts[1]]}
    route["regions"] = []
    for n in counts[2]:
        route["regions"].append([])
        for _ in range(n):
            corners, tris = r("2H")
            route["regions"][-1].append({"corners": r.many(corners, "2f"), "tris": r.many(tris, "3H")})
    route["spots"] = [r.many(n, "3f") for n in counts[3]]
    n = r("3H")
    # What is for all modes is there twice: once for the others and once for the solo story.
    route["links"] = [[r("3H") for _ in range(k * (2 if j == 0 else 1))] for j, k in enumerate(n)]
    return route


def write_route(t):
    out = b"".join(struct.pack(">3H", *map(len, t[k])) for k in ("points", "gates", "regions", "spots"))
    out += b"".join(struct.pack(">2f", *p) for m in t["points"] for p in m)
    out += b"".join(struct.pack(">4fB", *g) for m in t["gates"] for g in m)
    for m in t["regions"]:
        for a in m:
            out += struct.pack(">2H", len(a["corners"]), len(a["tris"]))
            out += b"".join(struct.pack(">2f", *c) for c in a["corners"])
            out += b"".join(struct.pack(">3H", *c) for c in a["tris"])
    out += b"".join(struct.pack(">3f", *s) for m in t["spots"] for s in m)
    links = t["links"]
    out += struct.pack(">3H", len(links[0]) // 2, len(links[1]), len(links[2]))
    return out + b"".join(struct.pack(">3H", *v) for m in links for v in m)


PARTS = {"layout": (3, read_layout, write_layout), "ground": (4, read_ground, write_ground),
         "walls": (5, read_walls, write_walls), "route": (6, read_route, write_route)}


class Areas:
    def __init__(self, disc):
        self.disc = disc
        raw = disc.src.dol_bytes(allbin.GROUP_TABLE, 4 * allbin.GROUP_COUNT)
        self.groups = list(struct.iter_unpack(">HH", raw))
        self.count = COUNT

    def entries(self, zone, group):
        first, count = self.groups[GROUPS * zone + group]
        return range(first, first + count) if first != 0xFFFF else range(0)

    def models(self, zone):
        return {struct.unpack(">I", self.disc.members(e)[0][:4])[0] for e in self.entries(zone, 2)}

    def read(self, zone, part):
        r = Reader(self.disc.entry(self.entries(zone, 0)[PARTS[part][0]]))
        return PARTS[part][1](r), r


def links_of(route):
    """[(modes, node, area, node there)]"""
    n = len(route["links"][0]) // 2
    out = []
    for k in range(n):  # pairs, first the others', then the solo story's
        other, story = route["links"][0][2 * k:2 * k + 2]
        out += [("all", *other)] if other == story else [("other", *other), ("story", *story)]
    return out + [("story", *v) for v in route["links"][1]] + [("other", *v) for v in route["links"][2]]


def corners_of(g, start):
    """The triangles of a .glb's meshes whose names start so, in x, y and z."""
    out = []
    for i, x in enumerate(g.nodes):
        if "mesh" in x and x.get("name", "").startswith(start):
            for p in g.j["meshes"][x["mesh"]]["primitives"]:
                pos = g.array(p["attributes"]["POSITION"])
                pos = pos @ g.world(i)[:3, :3].T + g.world(i)[:3, 3]
                faces = g.array(p["indices"]).astype(int).reshape(-1, 3) if "indices" in p else \
                    np.arange(len(pos)).reshape(-1, 3)
                out.append((x["name"], pos[faces]))
    return out


def flat(t):
    """Twice a triangle's size on x and z; above 0 in the direction the game's have."""
    return (t[1][0] - t[0][0]) * (t[2][2] - t[0][2]) - (t[1][2] - t[0][2]) * (t[2][0] - t[0][0])


# The kinds of ground, as the game's own areas have them: bare earth 2, a beach 3, floors 4, shallow water 6.
KINDS = {"walk-earth": 2, "walk-sand": 3, "walk-stone": 4, "walk-water": 6}


def kind_of(name):
    return next((k for n, k in KINDS.items() if name.startswith(n)), 0)


def make_ground(tris, cell=40.0):
    """tris: (corners, kind) of each triangle."""
    corners, faces, kinds = {}, [], {}
    for t, kind in tris:
        t = [tuple(round(float(v), 4) for v in c) for c in t]
        if abs(flat(t)) > 1e-3:
            faces.append(tuple(corners.setdefault(c, len(corners)) for c in (t if flat(t) > 0 else t[::-1])))
            kinds[faces[-1]] = kind
    if not faces:
        raise SystemExit("the model has no ground: a mesh whose name starts with walk")
    count = {}
    for f in faces:
        for a, b in zip(f, f[1:] + f[:1]):
            count.setdefault(tuple(sorted((a, b))), []).append((a, b))
    if max(map(len, count.values())) > 2:
        raise SystemExit("more than two triangles of the ground share an edge")
    pos = list(corners)
    xz = np.array(pos)[:, [0, 2]]
    low, high = xz.min(0) - 0.1, xz.max(0) + 0.1
    n = np.maximum(1, np.ceil((high - low) / cell)).astype(int)
    step = (high - low) / n
    boxes = [(xz[list(f)].min(0), xz[list(f)].max(0)) for f in faces]
    cells = []
    for j in range(n[1]):
        for i in range(n[0]):
            a, b = low + step * (i, j), low + step * (i + 1, j + 1)
            inside = [f for f, (c, d) in zip(faces, boxes) if (c <= b).all() and (d >= a).all()]
            cells.append({"bounds": (*a, *b), "tris": inside, "kinds": [kinds[f] for f in inside]})
    return {"corners": pos, "edges": [e[0] for e in count.values() if len(e) == 1], "cells": cells}


def make_wall(piece, tris):
    corners, faces = {}, []
    for t in tris:
        if abs(flat(t)) > 1e-3:
            t = t if flat(t) > 0 else t[::-1]
            faces.append(tuple(corners.setdefault((round(float(c[0]), 4), round(float(c[2]), 4)), len(corners))
                               for c in t))
    return {"piece": piece, "corners": list(corners), "tris": faces}


def within(points, tris):
    """Which points (n, 2) are in any of the triangles (m, 3, 2)."""
    order = np.argsort(points[:, 0])
    points = points[order]
    out = np.zeros(len(points), bool)
    for t in np.asarray(tris, float).reshape(-1, 3, 2):
        near = slice(*np.searchsorted(points[:, 0], (t[:, 0].min(), t[:, 0].max() + 1e-9)))
        x, z = points[near, 0], points[near, 1]
        d = [(b[0] - a[0]) * (z - a[1]) - (b[1] - a[1]) * (x - a[0]) for a, b in zip(t, np.roll(t, -1, 0))]
        out[near] |= (np.minimum(np.minimum(*d[:2]), d[2]) >= 0) | (np.maximum(np.maximum(*d[:2]), d[2]) <= 0)
    back = np.empty_like(out)
    back[order] = out
    return back


def all_free(parts, places, radius):
    """At which places somebody can stand (FieldSpotFree in SerLoader.cpp)."""
    pos = np.array(parts["ground"]["corners"])[:, [0, 2]]
    ground = [pos[list(t)] for t in {t for c in parts["ground"]["cells"] for t, k in zip(c["tris"], c["kinds"])
                                     if k != 0x10}]
    walls = [[w["corners"][i] for i in t] for w in parts["walls"] if not parts["layout"][w["piece"]]["flags"] & 4
             for t in w["tris"]]
    ring = np.array([(0, 0)] + [(radius * math.sin(a * math.pi / 16), radius * math.cos(a * math.pi / 16))
                                for a in range(32)])
    points = (np.asarray(places, float)[:, None] + ring).reshape(-1, 2)
    return (within(points, ground) & ~within(points, walls)).reshape(-1, len(ring)).all(1)


def free(parts, at, radius):
    return bool(all_free(parts, [at], radius)[0])


def roam(parts, start, step=1.0):
    """The places on a grid that one can walk to from start, and how many places there are to stand."""
    pos = np.array(parts["ground"]["corners"])[:, [0, 2]]
    low, high = np.floor((pos.min(0) - start) / step).astype(int), np.ceil((pos.max(0) - start) / step).astype(int)
    grid = [(i, j) for i in range(low[0], high[0] + 1) for j in range(low[1], high[1] + 1)]
    ok = all_free(parts, np.array(grid) * step + start, BODY)
    stand = {n for n, k in zip(grid, ok) if k}
    seen, todo = {(0, 0)}, [(0, 0)]
    while todo:
        i, j = todo.pop()
        for n in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
            if n in stand and n not in seen:
                seen.add(n)
                todo.append(n)
    return {(start[0] + i * step, start[1] + j * step) for i, j in seen}, len(stand)


def is_ground(node):
    return node.get("name", "").startswith("ground")


def make_model(disc, path, module, ground=False):
    """The seen part of a .glb, its ground or the rest, as a module like those of the game's scenery."""
    old = tfh.parse(disc.members(PLAIN_MODEL)[0])["nodes"]
    root, mesh, material, texture = (copy.deepcopy(next(n for n in old if n["type"] == t)) for t in (0, 10, 11, 13))
    g, tris, chosen, far = accessories.read_meshes(
        path, lambda x: not x.get("name", "").startswith(("walk", "wall")) and is_ground(x) == ground)
    root.update(nChildren=0, children=[], object=(tfh.LOCAL, 1))
    out = [root, mesh]
    for k, slot in chosen.items():
        m, t = copy.deepcopy(material), copy.deepcopy(texture)
        m["id"], t["id"] = 2 + 2 * slot, 3 + 2 * slot
        # As the game's: the light comes painted on the corners.
        m.update(vertexColor=1, ambient=b"\xff" * 4, blend={"OPAQUE": 0, "MASK": 4, "BLEND": 1}[g.alpha(k)])
        m["slots"][0].update(ref=(tfh.LOCAL, t["id"]), image=0, xform=(1.0, 1.0, 0.0, 0.0, 0.0))
        t["wrapS"], t["wrapT"] = g.wrap(k)
        tfh_mesh.set_texture(t, [G.fitted(g.picture(k), t)])
        out += [m, t]
    mesh.update(id=1, cull=0, nMaterials=len(chosen), nJoints=0, joints=[], radius=far,
                materials=[{"ref": (tfh.LOCAL, 2 + 2 * k)} for k in range(len(chosen))])
    tfh_mesh.fill(mesh, tris, colors=True, rigid=True)
    return {"id": module, "count": len(out), "nodes": out, "tail": b""}


def make_parts(disc, module, pictures, parts):
    """A module of several parts that an animation can move one by one: part k is node 1 + k.

    pictures: [(RGBA array, its glTF alpha mode)]; parts: [[(picture, three corners as tfh_mesh.fill takes them)]]
    """
    old = tfh.parse(disc.members(PLAIN_MODEL)[0])["nodes"]
    mesh, material, texture = (next(n for n in old if n["type"] == t) for t in (10, 11, 13))
    n = len(parts)
    look = 1 + 2 * n
    root = rig.transform(0)
    root.update(nChildren=n, children=[rig.ref(1 + k) for k in range(n)])
    out, meshes = [root], []
    for k, tris in enumerate(parts):
        out.append(rig.transform(1 + k, shows=1 + n + k))
        x = copy.deepcopy(mesh)
        x.update(id=1 + n + k, cull=0, nMaterials=len(pictures), nJoints=0, joints=[],
                 radius=max(math.dist(c[0], (0, 0, 0)) for _, t in tris for c in t),
                 materials=[rig.ref(look + 2 * i) for i in range(len(pictures))])
        tfh_mesh.fill(x, tris, colors=True, rigid=True)
        meshes.append(x)
    out += meshes
    for i, (picture, alpha) in enumerate(pictures):
        x, t = copy.deepcopy(material), copy.deepcopy(texture)
        x.update(id=look + 2 * i, vertexColor=1, ambient=b"\xff" * 4, blend={"OPAQUE": 0, "MASK": 4, "BLEND": 1}[alpha])
        t.update(id=look + 2 * i + 1, wrapS=0, wrapT=0)
        x["slots"][0].update(ref=(tfh.LOCAL, t["id"]), image=0, xform=(1.0, 1.0, 0.0, 0.0, 0.0))
        tfh_mesh.set_texture(t, [picture])
        out += [x, t]
    return {"id": module, "count": len(out), "nodes": out, "tail": b""}


def piece(p):
    size = p.get("size", 1)
    return {"model": int(str(p["model"]), 0), "anim": NONE, "start": 0.0, "pos": tuple(p["at"]),
            "rot": tuple(math.radians(a) for a in p.get("turn", (0, 0, 0))),
            "scale": tuple(size) if isinstance(size, list) else (size,) * 3, "layer": 0, "flags": p.get("flags", 0)}


def first_free(route, kind, mode):
    """The number that the next node of a kind, for all modes, would have in one of them."""
    n = 0
    for k in ("points", "gates", "regions", "spots"):
        if k == kind:
            return n + len(route[k][0])
        n += len(route[k][0]) + len(route[k][mode])


def link(route, nodes, to, there):
    """nodes, there: the numbers in the other modes and in the solo story."""
    route["links"][0] += [(n, to, t) for n, t in zip(nodes, there)]


def banner_file(name):
    """A name's picture as the game's are: 24 high, with 4 bits of gray and 4 of opacity."""
    width = banner.layout(name.split(), 15)[2] + 2
    if width > 320:
        raise SystemExit(f"{name} is too long for a banner")
    data = tpl.encode_image(np.array(banner.render(name, width, 24)), width, 24, 2)
    head = struct.pack(">6I", tpl.MAGIC, 1, 12, 20, 0, 24 << 16 | width) + struct.pack(">7I", 2, 64, 0, 0, 1, 1, 0)
    return head.ljust(64, b"\0") + data


def spare(areas, files, used, entries):
    """Puts files in the places of an unused area's, and returns their numbers."""
    of = lambda e: [i for i, (a, n) in enumerate(areas.groups) if a != 0xFFFF and a <= e < a + n]  # noqa: E731
    for z in reversed(UNUSED):
        room = areas.entries(z, 3)[:len(files)]
        if z not in used and len(room) == len(files) and all(of(e) == [GROUPS * z + 3] and e not in entries for e in room):
            entries.update(zip(room, files))
            return room
    raise SystemExit("no unused area has files left")


def add_files(areas, zone, group, files, used, entries, groups):
    """Gives an area files for one of its groups, in the places of an unused area's."""
    room = spare(areas, files, used, entries)
    struct.pack_into(">HH", groups, 4 * (GROUPS * zone + group), room.start, len(files))


def map_file(data, path):
    """An area's map with a picture on top."""
    from PIL import Image
    (_, w, h, fmt, at, image, palette), = tpl.images(data)
    new = Image.open(path).convert("RGBA")
    if new.size != (w, h):
        raise SystemExit(f"{path} must be {w} by {h}")
    under = Image.fromarray(tpl.decode_image(data, image, palette)).convert("RGBA")
    new = tpl.encode_image(np.array(Image.alpha_composite(under, new)), w, h, fmt)
    return data[:at] + new + data[at + len(new):]


MAP_AT = 0xA5, 0x88  # where the screen shows the map (MenuMap)


def sign_script(text, signs):
    """Lets the area's class show the map to who searches at one of its first points."""
    if not signs:
        return text
    code = ["Lsigns:", "    reserve 0"]
    for i, s in enumerate(signs):
        x, y = (int(a + b) for a, b in zip(s["map"], MAP_AT))
        code += ["    arg 1", f"    push8 {i}", "    eq", f"    jumpf Lsign{i}", f"    push {x}", f"    push {y}", "    arg 0",
                 "    callobj keyWaitBoardMap 2", "    drop", "    push nil", "    return", f"Lsign{i}:"]
    lines = text.rstrip().split("\n")
    # A point can't be searched before the script says from how far.
    start = next(line.split()[-1] for line in lines if line.startswith("  method onInitPlaceCreatures/0 "))
    at = lines.index(f"{start}:") + 2  # after its reserve
    lines[at:at] = [x for i in range(len(signs)) for x in (f"    push8 {i}", "    push 6.0f", "    push8 4",
                                                          "    call addTargetablePointDist 3", "    drop")]
    last = max(i for i, line in enumerate(lines) if line.startswith("  method "))
    if any(" onSearch/" in line for line in lines):
        raise SystemExit("the script has signs already")
    return "\n".join(lines[:last + 1] + ["  method onSearch/2 Lsigns"] + lines[last + 1:] + code + ["    return_empty", ""])


def classes_of(disc, worlds, entry, wanted):
    """Classes of an original script as text, with those of their ancestors that are in it, and its names."""
    text = script.to_text(cndy.Cndy(disc.entry(entry)), worlds)
    blocks = {b.split(" ")[0]: "class " + b.rstrip("\n") for b in re.split(r"^class ", text, flags=re.M)[1:]}
    need = {wanted}
    while True:
        more = need | {blocks[n].split(" ")[3] for n in need} & set(blocks)
        if more == need:
            return [blocks[n] for n in blocks if n in need], set(re.findall(r"^name (.*)$", text, re.M))
        need = more


def shop_class(shop, blocks, seller="AreaShop"):
    """The original shops' class with the goods of ours, and a shopkeeper's."""
    keeper, = blocks
    goods = shop["goods"]
    if not 0 < len(goods) <= 15:
        raise SystemExit("a shop has 1 to 15 goods")
    first, after = re.search(r"createSellArray/0 (\w+)\n  method \S+ (\w+)$", keeper, re.M).groups()
    a, b = keeper.index(f"\n{first}:\n"), keeper.index(f"\n{after}:\n")
    pairs = " ".join(f"{int(k)} {v}" for k, v in goods.items())
    keeper = keeper[:a] + f"""
{first}:
    reserve 1
    callstatic Array create 0
    setlocal 0
    fillarg 0 {pairs}
    local 0
    return
    return_empty""" + keeper[b:]
    # Like the original shopkeepers' classes, which have one slot and 22 methods more than people.
    mine = "\n".join([f"class {seller} : CitizenShop 7 664", "  static arrange/1 L0", "  method onInitialize/0 L1",
                      "  method greeting/1 L2", "L0:", "    reserve 0", "    push {number}", f"    push {int(str(shop['kind']), 0)}",
                      f"    push {float(shop.get('facing', 0))}f", *(f"    push {float(v)}f" for v in shop["at"]), "    arg 0",
                      "    callobj createCitizenXZ 5", "    return", "    return_empty", "L1:", "    reserve 0",
                      "    push " + script.quote(shop.get("name", "Shopkeep")), "    call setName 1", "    drop",
                      "    return_empty", "L2:", "    reserve 0", "    text_clear",
                      "    push " + script.quote(shop["greeting"] + "★"), "    text_add", "    text_push", "    call say 1",
                      "    drop", "    return_empty"])
    return [keeper, mine]


def boss_class(boss):
    """A boss's class, after BigAmeba in area 24. {number} is to be the class's."""
    say = lambda text, how: ["    reserve 0", "    text_clear", "    push " + script.quote(text), "    text_add",  # noqa: E731
                             "    text_push", f"    call {how} 1", "    drop", "    return_empty"]
    says = boss["says"]
    return "\n".join([
        f"class {boss['class']} : MonsterBoss 5 674", "  static arrange/1 L0", "  method onInitialize/0 L1",
        "  method onRetire/0 L2", "  method setTechsTo/1 L3", "  method speakOnFindEnemy/0 L4",
        "  method speakOnLostTargetAction/0 L5", "  method onDecideAction/1 L6",
        "L0:", "    reserve 0", "    push {number}", f"    push {int(str(boss['kind']), 0)}",
        f"    push {float(boss.get('facing', 0))}f", *(f"    push {float(v)}f" for v in boss["at"]), "    arg 0",
        "    callobj createMonsterXZ 5", "    return", "    return_empty",
        "L1:", "    reserve 0", "    call setNotLiedownHPZero 0", "    drop", "    call setOnRetire 0", "    drop", "    return_empty",
        "L2:", "    reserve 1", "    callstatic CreatureArray create 0", "    setlocal 0",  # also who has fainted
        "    local 0", "    call getZone 0", "    callobj getPlayers 1", "    drop",
        '    push "isPlayer"', "    local 0", "    callobj siftByEachMethod 1", "    drop",  # no companions
        '    push "participate"', f"    push8 {marks.number(boss['mark'])}", "    local 0", "    callobj apply 2", "    drop",
        "    local 0", "    callstatic CreatureArray destroy 1", "    drop",
        "    call getZone 0", "    callobj bossFell 0", "    drop", "    call performRetire 0", "    drop", "    return_empty",
        "L3:", "    reserve 0", "    filllocal 0 " + " ".join(str(int(t)) for t in boss["techs"]), "    return_empty",
        "L4:", *say(says["finds"], "sayFast"), "L5:", *say(says["loses"], "sayAction"), "L6:", *say(says["acts"], "sayAction")])


def boss_methods(boss, slot):
    """MyZone's methods that bring the boss when a player comes who hasn't beaten it. Returns (heads, code)."""
    return ["onPlacePlayers/1 bossFor", "bossFell/0 bossFell"], [
        # onPlacePlayers hears of all who come; onEnterPlayers only if a story's scene waits for them.
        # Companions come in the same list, but only players have isParticipate.
        "bossFor:", "    reserve 1", "    push0", "    setlocal 0", f"    slot {slot}", "    push nil", "    eq", "    jumpf bossNo",  # nil alone can't be tested
        "bossNext:", "    local 0", "    arg 0", "    callobj size 0", "    lt", "    jumpf bossNo",
        "    local 0", "    arg 0", "    elem", "    callobj isPlayer 0", "    jumpf bossSkip",
        f"    push8 {marks.number(boss['mark'])}", "    local 0", "    arg 0", "    elem", "    callobj isParticipate 1", "    jumpf bossCome",
        "bossSkip:", "    local 0", "    push1", "    add", "    setlocal 0", "    jump bossNext",
        "bossCome:", "    self", f"    callstatic {boss['class']} arrange 1", f"    setslot {slot}",
        "bossNo:", "    return_empty",
        "bossFell:", "    reserve 0", "    push nil", f"    setslot {slot}", "    return_empty"]


def people_script(disc, worlds, areas, text, spec, k, regions):
    """Adds the shop and the monsters to an area's script; k: 1 for the solo story, 2 for the others."""
    world = worlds[k - 1]
    blocks, names, start = [], set(), []
    if "shop" in spec:
        old, more = classes_of(disc, worlds, areas.entries(SHOP_AREA, 0)[k], "CitizenShop")
        head = re.search(r"^class CitizenShop : Citizen (\d+) (\d+)$", old[0], re.M)
        blocks += shop_class(spec["shop"], old)
        blocks[1] = blocks[1].replace("CitizenShop 7 664", SHOP_HEAD[k]).replace("{number}", str(len(world.classes) + 1))
        assert head
        names |= more | {"AreaShop"}
        start += ["    self", "    callstatic AreaShop arrange 1", "    drop"]
    if spec.get("monsters"):
        old, more = classes_of(disc, worlds, areas.entries(SLIME_AREA, 0)[k], "Ameba")
        blocks += old
        names |= more
        number = len(world.classes) + len(blocks) - 1
        for node, m in zip(regions, spec["monsters"]):
            start += [f"    push8 {node}", "    push8 45", f"    push8 {m['most']}", "    call setSpawn 3", "    drop"]
            for kind, weight in m["kinds"].items():
                start += [f"    push8 {node}", f"    push8 {number}", f"    push {int(str(kind), 0)}", f"    push8 {weight}",
                          "    call addSpawn 4", "    drop"]
            start += [f"    push8 {node}", f"    push8 {m['first']}", "    call spawn_noMaxCheck 2", "    drop"]
    if "boss" in spec:
        boss = spec["boss"]
        blocks.append(boss_class(boss).replace("{number}", str(len(world.classes) + len(blocks))))
        names |= {boss["class"], "arrange", "onPlacePlayers", "bossFell", '"@ownBoss"'}
    if not blocks:
        return text
    lines = text.rstrip().split("\n")
    first = next(line.split()[-1] for line in lines if line.startswith("  method onInitPlaceCreatures/0 "))
    at = lines.index(f"{first}:") + 2
    text = "\n".join(lines[:at] + start + lines[at:]) + "\n"
    zone = text.index("class MyZone : ")
    if "boss" in spec:
        if "onPlacePlayers" in text[zone:]:
            raise SystemExit(f"area {spec['area']}'s script already does something when players come")
        end = re.compile(r"(?:^  slot .*\n)*", re.M).match(text, text.index("\n", zone) + 1).end()
        slot = text[zone:end].count("\n  slot ")
        heads, code = boss_methods(spec["boss"], slot)
        text = (text[:end] + '  slot "@ownBoss"\n' + "".join(f"  method {h}\n" for h in heads) + text[end:].rstrip() + "\n"
                + "\n".join(code) + "\n")
    if spec.get("monsters"):  # asked before each one appears; without it the game stops
        names.add("checkSpawn")
        m = re.compile(r"^  method onInitPlaceCreatures/0 .*\n", re.M).search(text, zone)
        text = text[:m.end()] + "  method checkSpawn/1 maySpawn\n" + text[m.end():].rstrip() + """
maySpawn:
    reserve 0
    push1
    return
    return_empty
"""
    text = text[:zone] + "\n\n".join(blocks) + "\n\n" + text[zone:]
    known = set(world.names) | set(re.findall(r"^name (.*)$", text, re.M))
    used = [n for n in sorted(names - known) if re.search(rf'(?<![\w@]){re.escape(n)}(?!\w)', text)]
    at = text.index("name MyZone\n")
    return text[:at] + "".join(f"name {n}\n" for n in used) + text[at:]


TUNE = 99, "j01_quest"  # no script and none of the code plays it


def music_script(text, music):
    """An area's script with its tune, in place of the empty one's."""
    line = "callstatic BgmManager default 0"
    if line not in text:
        raise SystemExit("the empty area's script doesn't start a tune")
    if isinstance(music, str):
        return text.replace(line, f"callstatic BgmManager {music} 0")
    volume = music.get("volume", 90)
    if not 0 <= volume <= 127:
        raise SystemExit("a tune's volume is 0 to 127")
    # As the towns do it, which also sets the usual battle tune.
    return re.sub(rf"^( *){line}$", rf"\1push8 {TUNE[0]}\n\1push8 {volume}\n\1callstatic BgmManager _set_dungeon_town_bgm_early 2",
                  text, flags=re.M)


def tunes(mods):
    """The disc's files that the areas' own music replaces: {path: contents}."""
    own = [(mod, spec["music"]) for mod in mods for spec in [json.load(open(mod))] if isinstance(spec.get("music"), dict)]
    if len(own) > 1:
        raise SystemExit("only one area can have a tune of its own")
    return {f"sound/BGM/{TUNE[1]}_{side}.dsp": data for mod, music in own
            for side, data in zip("LR", dsp.make(os.path.join(os.path.dirname(mod), music["file"]), music.get("loop")))}


def patch(disc, worlds, mod_files, entries, groups=None):
    """groups: the table of the areas' groups of files, to be changed. Returns {area: (creature packs, monsters' ids)}."""
    areas = Areas(disc)
    groups = groups if groups is not None else bytearray(4 * allbin.GROUP_COUNT)
    used = []
    for mod in mod_files:
        with open(mod) as f:
            used.append(json.load(f)["area"])
    changed, taken, packs = {}, {}, {}

    def parts(z):
        if z not in changed:
            changed[z] = {k: areas.read(z, k)[0] for k in PARTS}
        return changed[z]

    todo = []
    for mod in mod_files:
        with open(mod) as f:
            spec = json.load(f)
        z, module = spec["area"], int(str(spec["module"]), 0)
        if z not in UNUSED or z in changed:
            raise SystemExit(f"{mod}: area {z} is in use")
        if module < accessories.FIRST_MODULE or {module, module + 1} & {m + i for m in taken.values() for i in (0, 1)}:
            raise SystemExit(f"{mod}: use a module id from {accessories.FIRST_MODULE:#x} on that no other mod has")
        path = os.path.join(os.path.dirname(os.path.abspath(mod)), spec["model"])
        g = G.Gltf(path)
        ground = any(map(is_ground, g.nodes))
        # What has the flag 2 is what shadows fall on.
        changed[z] = {"layout": [piece({"model": module + i, "at": (0, 0, 0), "flags": 2 * i})
                                 for i in reversed(range(1 + ground))],
                      "ground": make_ground([(t, kind_of(n)) for n, m in corners_of(g, "walk") for t in m]),
                      "walls": [make_wall(0, m) for _, m in corners_of(g, "wall")],
                      "route": {**{k: [[], [], []] for k in ("points", "gates", "regions", "spots", "links")}}}
        taken[z] = module
        signs = spec.get("signs", [])
        changed[z]["route"]["points"][0] += [tuple(map(float, s["at"])) for s in signs]
        models = [tfh.build(make_model(disc, path, module + i, bool(i))) for i in range(1 + ground)]
        if ground:
            add_files(areas, z, 2, models, used, entries, groups)
        else:
            entry, = areas.entries(z, 2)
            entries[entry] = models[0]
        for k, (e, empty) in enumerate(zip(areas.entries(z, 0)[1:3], EMPTY_SCRIPTS), 1):
            text = script.to_text(cndy.Cndy(disc.entry(empty)), worlds)
            text = music_script(text, spec.get("music", "default"))
            # The nodes of the regions come after the points and the gates.
            regions = range(len(signs) + len(spec["exits"]), 256)
            text = people_script(disc, worlds, areas, text, spec, k, regions)
            entries[e] = script.build(sign_script(text, signs), worlds)
        for m in spec.get("monsters", []):
            c = [(float(x), 0.0, float(y)) for x, y in m["region"]]
            w = make_wall(0, [(c[0], c[i], c[i + 1]) for i in range(1, len(c) - 1)])
            changed[z]["route"]["regions"][0].append({"corners": w["corners"], "tris": w["tris"]})
        packs[z] = [disc.entry(e) for e in spec.get("packs", [])], {
            int(str(kind), 0) for m in spec.get("monsters", []) for kind in m["kinds"]} | (
            {int(str(spec["boss"]["kind"]), 0)} if "boss" in spec else set())
        if len(areas.entries(z, 6)):
            raise SystemExit(f"area {z} has a banner already")
        add_files(areas, z, 6, [banner_file(spec["name"])], used, entries, groups)
        if "map" in spec:
            for e in areas.entries(z, 5)[5:7]:
                entries[e] = map_file(disc.entry(e), os.path.join(os.path.dirname(os.path.abspath(mod)), spec["map"]))
        todo.append((mod, z, spec))
        print(f"area {z}: {spec['name']}, {len(changed[z]['ground']['corners'])} corners of ground, "
              f"{len(changed[z]['walls'])} walls, models of {' and '.join(str(len(m)) for m in models)} bytes")
    for mod, z, spec in todo:
        here = parts(z)
        for x in spec["exits"]:
            route, there, s = here["route"], parts(x["to"]), x["there"]
            far = there["route"]
            a, b = np.array(x["gate"][:2], float), np.array(x["gate"][2:], float)
            inward = np.array([a[1] - b[1], b[0] - a[0]]) / np.linalg.norm(b - a)
            if not free(here, (a + b) / 2 + 4 * inward, BODY) or free(here, (a + b) / 2 - 1.5 * inward, BODY):
                raise SystemExit(f"{mod}: the gate {x['gate']} must be at the ground's edge, and its left end first")
            seen, places = roam(here, tuple((a + b) / 2 + 4 * inward))
            print(f"area {z}: from its gate one can walk to {len(seen)} of {places} places")
            # One is taken away when the gate is within a step of one's side.
            if len(seen) < 0.95 * places or not any(
                    (np.array(p) - a) @ inward < BODY + 1 and 0 < (np.array(p) - a) @ (b - a) < (b - a) @ (b - a)
                    for p in seen):
                raise SystemExit(f"{mod}: the way in is too narrow; characters need {BODY} on each side")
            gates = [first_free(route, "gates", m) for m in (2, 1)]
            route["gates"][0].append((*a, *b, 1))
            way = [first_free(far, "spots", m) for m in (2, 1)]
            if far["spots"][1] or far["spots"][2]:
                raise SystemExit(f"{mod}: area {x['to']} has spots of its own")
            far["spots"][0] += [(*s["at"], s["radius"]), (*s["arrive"], 0.5)]
            link(far, way, z, gates)
            link(route, gates, x["to"], [n + 1 for n in way])
            for p in s.get("pieces", ()):
                p = {**p, "at": [float(v) for v in p["at"]]}
                if int(str(p["model"]), 0) not in areas.models(x["to"]):
                    raise SystemExit(f"{mod}: area {x['to']} has no model {p['model']}")
                there["layout"].append(piece(p))
                if "wall" in p:
                    r, (cx, _, cz) = p["wall"], p["at"]
                    c = [(cx - r, 0, cz - r), (cx + r, 0, cz - r), (cx + r, 0, cz + r), (cx - r, 0, cz + r)]
                    there["walls"].append(make_wall(len(there["layout"]) - 1, [(c[0], c[1], c[2]), (c[0], c[2], c[3])]))
            for what in ("at", "arrive"):
                if not free(there, s[what], BODY):
                    raise SystemExit(f"{mod}: nobody can stand at {s[what]} in area {x['to']}")
            if math.dist(s["at"], s["arrive"]) < s["radius"] + 1:
                raise SystemExit(f"{mod}: one would arrive on the way back")
            print(f"area {x['to']}: a way to area {z} at {s['at']}, nodes {way}")
    for z, p in changed.items():
        for k, (at, read, write) in PARTS.items():
            data = write(p[k])
            again = read(Reader(data))
            if write(again) != data:
                raise SystemExit(f"area {z}: {k} does not read back")
            for e in (areas.entries(z, 0)[at], areas.entries(z, 5)[at - 3]):
                if data != disc.entry(e)[:len(data)]:
                    entries[e] = data
    return packs


def picture(areas, entries, zone, at, tilt=35, turn=0, size=900, groups=None):
    """An area as seen from above and the south; entries, groups: those that mods change."""
    get = lambda e: entries.get(e) or areas.disc.entry(e)  # noqa: E731
    layout = read_layout(Reader(get(areas.entries(zone, 0)[3])))
    models = {}
    first, count = struct.unpack_from(">HH", groups, 4 * (GROUPS * zone + 2)) if groups else (0, 0)
    for e in range(first, first + count) if count else areas.entries(zone, 2):
        try:
            m = tfh.parse(tfh.split(get(e))[0] if tfh.is_pack(get(e)) else get(e))
        except tfh.FormatError as x:
            print(f"entry {e} left out: {x}")
            continue
        models[m["id"]] = m["nodes"]
    x, y, z, width = at
    up, side = math.radians(tilt), math.radians(turn)
    c, s, cp, sp = math.cos(side), math.sin(side), math.cos(up), math.sin(up)
    view = np.array([[1, 0, 0], [0, cp, -sp], [0, sp, cp]]) @ np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
    out, depth = np.full((size, size, 3), 40.0), np.full((size, size), -1e9)
    for p in layout:
        nodes = models.get(p["model"])
        if p["flags"] & 4 or not nodes:
            continue
        put = np.eye(4)
        put[:3, :3], put[:3, 3] = G.rotation(p["rot"]) * p["scale"], p["pos"]
        # The placement goes in the place of the root's own.
        world = G.worlds([{**nodes[0], "pos": (0, 0, 0), "rot": (0, 0, 0), "scale": (1, 1, 1)}, *nodes[1:]])
        for i, n in enumerate(nodes):
            k = n["object"][1] if n["type"] < 2 and n["object"][0] == tfh.LOCAL else len(nodes)
            if k < len(nodes) and nodes[k]["type"] == 10 and i in world:
                m = put @ world[i]
                pos = np.frombuffer(nodes[k]["pos"], ">f4").reshape(-1, 3) @ m[:3, :3].T + m[:3, 3] - (x, y, z)
                on = pos @ view.T
                if (on[:, :2].min(0) < width / 2).all() and (on[:, :2].max(0) > -width / 2).all():
                    mods.draw_mesh(nodes, nodes[k], world, view, size, (np.array([x, y, z]), width), out, depth, at=m)
    return out.clip(0, 255).astype(np.uint8)


def cmd_picture(areas, args):
    """What an area looks like from above and the south, or a part of it."""
    from PIL import Image
    entries, groups = {}, bytearray(4 * allbin.GROUP_COUNT)
    if args.mod:
        patch(areas.disc, script.worlds(areas.disc), args.mod, entries, groups)
    Image.fromarray(picture(areas, entries, args.zone, args.at, args.up, args.side, groups=groups)).save(args.out)


def cmd_test(areas, args):
    bad = 0
    for z in range(areas.count):
        for part, (at, _, write) in PARTS.items():
            data = areas.disc.entry(areas.entries(z, 0)[at])
            try:
                v, r = areas.read(z, part)
                again, rest = write(v), data[r.at:]
            except (struct.error, IndexError) as e:
                again, rest = None, repr(e).encode()
            twin = areas.disc.entry(areas.entries(z, 5)[at - 3]) if len(areas.entries(z, 5)) > 3 else None
            if again is None or again != data[:len(again)] or len(rest) > 3 or any(rest) or twin != data:
                bad += 1
                print(z, part, len(data), "rest", rest[:16], "client's differs" if twin != data else "")
    print(f"{areas.count} areas, {bad} parts not the same")


def cmd_show(areas, args):
    for z in args.zones:
        layout, ground, walls, route = (areas.read(z, p)[0] for p in PARTS)
        kinds = sorted({k for c in ground["cells"] for k in c["kinds"]})
        xs, ys, zs = zip(*ground["corners"])
        print(f"zone {z}: {len(layout)} pieces of {len({p['model'] for p in layout})} models, "
              f"flags {sorted({p['flags'] for p in layout})}, layers {sorted({p['layer'] for p in layout})}")
        print(f"  ground {len(ground['corners'])} corners, {sum(len(c['tris']) for c in ground['cells'])} triangles in "
              f"{len(ground['cells'])} cells, kinds {kinds}, x {min(xs):.1f} to {max(xs):.1f}, y {min(ys):.1f} to "
              f"{max(ys):.1f}, z {min(zs):.1f} to {max(zs):.1f}; {len(ground['edges'])} edges; {len(walls)} walls")
        for k in ("points", "gates", "regions", "spots"):
            print(f"  {k}: {[len(m) for m in route[k]]}", *(f"{m}: {v}" for m, v in zip(MODES, route[k]) if v and k in
                                                            ("gates", "spots")))
        for v in links_of(route):
            print("  link", *v)


def cmd_links(areas, args):
    reached = {}
    for z in range(areas.count):
        for mode, _, to, _ in links_of(areas.read(z, "route")[0]):
            reached.setdefault(to, set()).add(z)
    print("no exits lead to:", *(z for z in range(areas.count) if not reached.get(z, set()) - {z}))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", help="the disc; mods/playtest.json's if left out")
    sub = ap.add_subparsers(required=True)
    sub.add_parser("test").set_defaults(func=cmd_test)
    p = sub.add_parser("show")
    p.add_argument("zones", type=int, nargs="+")
    p.set_defaults(func=cmd_show)
    sub.add_parser("links").set_defaults(func=cmd_links)
    p = sub.add_parser("picture", help=cmd_picture.__doc__)
    p.add_argument("zone", type=int)
    p.add_argument("out")
    p.add_argument("--at", type=float, nargs=4, default=(0, 0, 0, 100), metavar=("X", "Y", "Z", "WIDTH"))
    p.add_argument("--up", type=float, default=35, help="how far from above, in degrees")
    p.add_argument("--side", type=float, default=0, help="turned by so much, in degrees")
    p.add_argument("--mod", nargs="+", help="mod.json files with areas")
    p.set_defaults(func=cmd_picture)
    args = ap.parse_args()
    if not args.iso:
        with open(os.path.join(HERE, "..", "mods", "playtest.json")) as f:
            args.iso = json.load(f)["iso"]
    args.func(Areas(tfh.Disc(args.iso)), args)


if __name__ == "__main__":
    main()
