#!/usr/bin/env python3
"""Gives accessories a model that shows on the character who wears them.

    tools/accessories.py [--iso ISO] preview MOD.json OUT.png [--with MOD.json...]

There are two kinds. Those a player equips for their effect: the original draws only
weapons and shields, and "accessories" in a mod.json gives the others a model. And those
of the dresser in the bedroom, for looks only, on the head, face, chest and back: the
original has 60, and "dresser" adds more, on pages of their own that X turns to.
tools/playtest.py and tools/newcreature.py take the file like any other mod:

    {
      "name": "Feather",
      "accessories": {"Green Feather": {
          "model": "feather.glb", "size": 0.3, "toward": [0.6, 1, 0], "turn": [0, 0, -30],
          "characters": {"Gant": {"size": 0.2}}}},
      "dresser": {"Balloon": {
          "model": "balloon.glb", "part": "back", "place": 1, "size": 0.8}}
    }

    part        for the dresser: "head", "face", "chest" or "back"
    place       for the dresser: 1 to 15 in the grid. The save has the place of what is
                worn, so it must stay the same
    page        for the dresser: 2 to 4; 2 if left out
    like        for the dresser: the number (0 to 59) of an original one. The mascots have it
                in that one's place, which was set by hand for each; size, turn and "at", a
                point, are then in its measures, about 1 being the width of a head. On a
                model that a mod replaced it is put as above, with the size it had before
    upright     for the dresser: true to leave out how the original one is turned
    icon        for the dresser: a picture; one of the model is made if left out

    model       a .glb without a skeleton; its origin is put on the character's surface
    on          "head" (if left out), "chest" or "hips"; the dresser's part decides it there
    toward      from the middle of that part, the direction in which the surface is looked
                for: x is the character's left, y up, z to the front
    sink        how far it goes in there, in parts of the character's height
    size        the character's height times this is one unit of the .glb
    turn        degrees around x, y and z
    characters  other values for some of them; null: it doesn't show there

What the dresser adds is free and always there. Take it off before playing without the
mod: the original stops at a worn accessory that it doesn't know.

It is only for alone.rel so far, which has all play without a network. The code is in
tools/modcode/accessories.cpp and dresser.cpp, and how it gets in, in tools/modcode.py.
preview draws every player character with it; --with takes mods that replace their models.
"""

import argparse
import copy
import json
import math
import os
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import modcode  # noqa: E402
import tfh  # noqa: E402
import tfh_gltf as G  # noqa: E402
import tfh_mesh  # noqa: E402

MODULES = "alone", "client"  # those that draw players: solo play, and play over a network
SOURCE = os.path.join(HERE, "modcode", "accessories.cpp")
ACCESSORIES = range(0x56, 0x76)
FIRST_MODULE = 0x70001000  # ids of modules the disc doesn't have
PARTS = {"head": 2, "chest": 3, "hips": 4}  # the same nodes in every player's model
BODIES = 26  # the kinds gItemPoses has rows for
# The players' bodies (gCreatureKindTable), and their packs that stay loaded.
CHARACTERS = {"Block": (0, 14840), "Frey": (1, 14841), "Kirara": (2, 14842), "Polka": (3, 14843), "Pinock": (4, 14844),
              "Cocotte": (5, 14845), "Kron": (6, 14846), "Nendoo": (7, 14847), "Misteca": (8, 14848), "Robo": (9, 14849),
              "Gant": (10, 14850), "Unicorn": (11, 14851), "Komkom": (12, 14852), "Paradaika": (13, 14853),
              "Hal": (14, 14826)}
KNIFE = 14897  # the module whose nodes a new one copies
DRESSER_SOURCE = os.path.join(HERE, "modcode", "dresser.cpp")
FIRST_DRESSER_MODULE = 0x70002000
# The dresser's parts: what they are on, and where on it if the mod doesn't say.
DRESSER = {"head": ("head", [0, 1, 0]), "face": ("head", [0, 0, 1]), "chest": ("chest", [0, 0, 1]),
           "back": ("chest", [0, 0, -1])}
FIRST_FIGURE = 14761  # the dresser has models of its own of the 14 mascots, two entries each
PAGES, PART_PLACES, PAGE_PLACES = 4, 15, 60
WORN_SIZE = 0x1400  # an instance's memory in AppearanceCPlayer; the game stops if it needs more
ICON, ICON_COLUMNS, SHEET_WIDTH = 48, 10, 512
# Calls that go to tools/modcode/dresser.cpp: (function, what it calls, what instead).
SCREEN = "18CModeGameAccessoryF"
SCREEN_CALLS = [  # only alone.rel has the bedroom
    (f"Step__{SCREEN}v", f"Setup__{SCREEN}v", "DresserSetup"),
    (f"Step__{SCREEN}v", f"Teardown__{SCREEN}v", "DresserTeardown"),
    (f"Step__{SCREEN}v", f"Input__{SCREEN}v", "DresserInput"),
    ("DrawAccessoryScreenTask", f"DrawScreen__{SCREEN}v", "DresserDraw"),
    (f"DrawScreen__{SCREEN}v", "IsAccessoryOwned", "DresserOwned"),
    (f"DrawScreen__{SCREEN}v", "DrawTexturePartScaled", "DresserIcon"),
    (f"DrawScreen__{SCREEN}v", "TextPixelWidth", "DresserNameWidth"),
    (f"DrawScreen__{SCREEN}v", "PrintfFontText", "DresserName"),
    (f"Input__{SCREEN}v", "IsAccessoryOwned", "DresserOwned"),
    (f"UpdateView__{SCREEN}Uc", "IsAccessoryOwned", "DresserOwned"),
    (f"UpdateView__{SCREEN}Uc", "GetPlayerMotion__Fi", "DresserModel"),
    (f"UpdateView__{SCREEN}Uc", "GetPlayerMotionPose__Fii", "DresserFigurePose"),
]
CALLS = [
    ("SetMotionModel__17AppearanceCPlayerFii", "GetPlayerMotion__Fi", "DresserModel"),
    ("SetMotionModel__17AppearanceCPlayerFii", "GetPlayerMotionPose__Fii", "DresserPose"),
]
DEFAULTS = {"on": "head", "toward": [0, 1, 0], "sink": 0.0, "size": 0.3, "turn": [0, 0, 0]}


def read_meshes(path, chosen=lambda node: True):
    """A .glb's triangles as tfh_mesh.fill takes them, {its material: that in the triangles}, how far they reach."""
    g = G.Gltf(path)
    r = lambda v, d: tuple(round(float(x), d) + 0.0 for x in v)  # noqa: E731
    tris, slots, far = [], {}, 0.0
    for i, x in enumerate(g.nodes):
        for p in g.j["meshes"][x["mesh"]]["primitives"] if "mesh" in x and chosen(x) else ():
            a = p["attributes"]
            if p.get("mode", 4) != 4 or not {"NORMAL", "TEXCOORD_0"} <= set(a) or p.get("material") is None:
                raise SystemExit(f"{path}: {x.get('name')} must be triangles with normals, UVs and a material")
            m = g.world(i)
            pos = g.array(a["POSITION"]) @ m[:3, :3].T + m[:3, 3]
            nrm = g.array(a["NORMAL"]) @ np.linalg.inv(m[:3, :3])
            nrm /= np.linalg.norm(nrm, axis=1)[:, None] + 1e-9
            uv = g.array(a["TEXCOORD_0"]) * [1, -1] + [0, 1]  # the game turns pictures over
            slot = slots.setdefault(p["material"], len(slots))
            far = max(far, np.linalg.norm(pos, axis=1).max())
            colors = np.full((len(pos), 4), 255)
            if "COLOR_0" in a:
                c = g.array(a["COLOR_0"])
                colors[:, :c.shape[1]] = np.round(c.clip(0, 1) * 255)
            c = [(r(P, 5), r(N, 2), r(U, 4), ((0, 1.0),), tuple(map(int, C)))
                 for P, N, U, C in zip(pos, nrm, uv, colors)]
            faces = g.array(p["indices"]).astype(int).reshape(-1) if "indices" in p else np.arange(len(pos))
            for f in faces.reshape(-1, 3):
                t = tuple(c[v] for v in (f if np.linalg.det(m[:3, :3]) < 0 else f[::-1]))  # the game's are clockwise
                if len({v[0] for v in t}) == 3:
                    tris.append((slot, t))
    if not tris:
        raise SystemExit(f"{path}: nothing to draw")
    return g, tris, slots, float(far)


def convert(disc, path, module, part, rigid=True):
    """A .glb as a module like a weapon's: 0 follows a node of the character, 1 has the pose and the mesh."""
    nodes = tfh.parse(disc.members(KNIFE)[0])["nodes"]
    root, holder, follow, mesh, material, texture = (copy.deepcopy(nodes[i]) for i in (0, 4, 5, 6, 7, 8))
    root["children"], root["constraints"] = [{"ref": (tfh.LOCAL, 1)}], [{"ref": (tfh.LOCAL, 2)}]
    holder.update(id=1, nChildren=0, children=[], object=(tfh.LOCAL, 3))
    follow["id"], mesh["id"] = 2, 3
    follow["target"] = follow["target"][0], part
    out = [root, holder, follow, mesh]
    g, tris, chosen, far = read_meshes(path)
    for k in chosen:
        if g.alpha(k) != "OPAQUE":
            raise SystemExit(f"{path}: see-through materials are not supported")
        m, t = copy.deepcopy(material), copy.deepcopy(texture)
        at = 4 + 2 * chosen[k]
        m["id"], t["id"] = at, at + 1
        m["slots"][0].update(ref=(tfh.LOCAL, at + 1), image=0, xform=(1.0, 1.0, 0.0, 0.0, 0.0))
        picture = g.picture(k)
        t.update(wrapS=0, wrapT=0)
        shades = len(np.unique(picture.reshape(-1, 4), axis=0))
        tfh_mesh.set_texture(t, [G.fitted(picture, t)], 16 if shades <= 16 else 256)
        out += [m, t]
    mesh.update(cull=0, nMaterials=len(chosen), nJoints=0, joints=[], radius=far,
                materials=[{"ref": (tfh.LOCAL, 4 + 2 * k)} for k in range(len(chosen))])
    tfh_mesh.fill(mesh, tris, colors=True, rigid=rigid)
    return {"id": module, "count": len(out), "nodes": out, "tail": b""}


def instance_size(nodes):
    """The memory an instance of a module from convert takes (InstanceSize in src/game/Renderer.cpp)."""
    size = 0x24 + 4 * len(nodes)
    for n in nodes:
        size += {0: 0x114, 6: 0x14, 10: 0x2C, 11: 0x3C, 13: 0x44}[n["type"]]
        size += 4 * (len(n.get("children", ())) + len(n.get("constraints", ())) + len(n.get("materials", ())))
        size += 0x1C * len(n.get("slots", ()))
    return size + 0x1F & ~0x1F


def ancestors(parent, i):
    while i in parent:
        i = parent[i]
        yield i


def surface(nodes, world, part, toward):
    """Where a ray from outside to a part of a model at rest first meets the model."""
    toward = np.array(toward, float) / np.linalg.norm(toward)
    parent = {r["ref"][1]: i for i, n in enumerate(nodes) if n["type"] < 2 for r in n["children"]}
    under = {i for i in parent if nodes[i]["type"] == 1 and (i == parent[part] or part == PARTS["head"] and
                                                            parent[part] in ancestors(parent, i))}
    corners, own = [], []
    for i in G.skinned_meshes(nodes):
        mesh = nodes[i]
        pos = np.frombuffer(mesh["pos"], ">f4").reshape(-1, 3).astype(float)
        bones = np.array([world[r["ref"][1]] @ np.vstack([np.reshape(nodes[r["ref"][1]]["invBind"], (3, 4)),
                                                          [0, 0, 0, 1]]) for r in mesh["joints"]])
        for p, v, faces in G.triangles(mesh):
            at = pos[v["p"]]
            groups = np.array([sum(e["e"][1] * bones[e["e"][0]] for e in mesh["groups"][m["group"]]["entries"])
                               for m in p["mtx"]])[v["m"] // 3]
            at = np.einsum("nij,nj->ni", groups[:, :3, :3], at) + groups[:, :3, 3]
            corners.append(at[faces])
            mine = np.array([max(mesh["groups"][m["group"]]["entries"], key=lambda e: e["e"][1])["e"][0]
                             for m in p["mtx"]])[v["m"] // 3]
            own.append(at[[mesh["joints"][k]["ref"][1] in under for k in mine]])
    corners, own = np.concatenate(corners), np.concatenate(own)
    # The part's own node can lie outside of it, so its shape's middle counts if it has one.
    middle = (own.min(0) + own.max(0)) / 2 if len(own) else world[part][:3, 3]
    a, b, c = corners.transpose(1, 0, 2)
    e1, e2 = b - a, c - a
    h = np.cross(toward, e2)
    det = (e1 * h).sum(1)
    ok = abs(det) > 1e-9
    f = 1 / np.where(ok, det, 1)
    s = middle - a
    u = f * (s * h).sum(1)
    q = np.cross(s, e1)
    w = f * (q @ toward)
    t = f * (e2 * q).sum(1)
    t = t[ok & (u >= 0) & (w >= 0) & (u + w <= 1) & (t > 0)]
    return middle + toward * (t.max() if len(t) else 0), toward, corners[..., 1].max(), len(t) > 0


def fit(spec, name, nodes):
    """An accessory's place on a character: position, rotation and scale in its part's space, or None."""
    other = spec.get("characters", {}).get(name, {})
    if other is None:
        return None
    s = {**DEFAULTS, **{k: v for k, v in spec.items() if k in DEFAULTS}, **other}
    if s["on"] not in PARTS or set(other) - (set(DEFAULTS) - {"on"}):
        raise SystemExit(f"{name}: an accessory has {', '.join(DEFAULTS)}, is on the {', '.join(PARTS)}, and on "
                         "the same for all")
    world = G.worlds(nodes)
    part = PARTS[s["on"]]
    at, toward, height, hit = surface(nodes, world, part, s["toward"])
    if not hit:
        raise SystemExit(f"{name}: there is nothing {s['toward']} of the {s['on']}")
    at = np.linalg.inv(world[part]) @ [*(at - toward * s["sink"] * height), 1]
    stretch = np.linalg.norm(world[part][:3, :3], axis=0).mean()
    return (*at[:3], *(math.radians(a) for a in s["turn"]), s["size"] * height / stretch)


def angles(m):
    """The angles that G.rotation makes a rotation from."""
    y = math.asin(max(-1, min(1, -m[2, 0])))
    if abs(m[2, 0]) > 0.99999:
        return math.atan2(-m[1, 2], m[1, 1]), y, 0.0
    return math.atan2(m[2, 1], m[2, 2]), y, math.atan2(m[1, 0], m[0, 0])


def fit_like(spec, name, pose, nodes, replaced=None):
    """As fit, but in the place of an original of the dresser, whose pose on this character is given."""
    other = spec.get("characters", {}).get(name, {})
    if other is None:
        return None
    s = {**DEFAULTS, "at": [0, 0, 0], **{k: v for k, v in spec.items() if k in DEFAULTS or k == "at"}, **other}
    size = pose[6] * s["size"]
    if replaced:
        stretch, height = [], []
        for n in nodes, replaced:
            world = G.worlds(n)
            stretch.append(np.linalg.norm(world[PARTS[s["on"]]][:3, :3], axis=0).mean())
            height.append(surface(n, world, PARTS[s["on"]], s["toward"])[2])
        part = {k: v for k, v in s.items() if k in DEFAULTS and k != "on"}
        return fit({**part, "on": s["on"], "size": size * stretch[0] / height[0]}, name, replaced)
    turned = np.eye(3) if spec.get("upright") else G.rotation(pose[3:6])
    at = np.array(pose[:3]) + pose[6] * turned @ np.array(s["at"], float)
    return (*at, *angles(turned @ G.rotation([math.radians(a) for a in s["turn"]])), size)


def characters(disc, entries):
    """(name, body, model's members) of the players, with the models that mods replace."""
    for name, (body, entry) in CHARACTERS.items():
        data = entries.get(entry)
        yield name, body, tfh.split(data) if data else disc.members(entry)


def read_all(mod_files):
    """(item's key, its values, the .glb's path) of every accessory in some mods."""
    for mod in mod_files:
        with open(mod) as f:
            spec = json.load(f)
        for key, values in spec.get("accessories", {}).items():
            unknown = set(values) - set(DEFAULTS) - {"model", "characters"}
            unknown |= set(values.get("characters", {})) - set(CHARACTERS)
            if unknown:
                raise SystemExit(f"{mod}: {key} has unknown values: {', '.join(sorted(unknown))}")
            yield key, values, os.path.join(os.path.dirname(os.path.abspath(mod)), values["model"])


def patch(disc, module, name, mod_files, entries, names, mascot=None):
    """Adds the accessories of some mods, and the code that shows them, to a module.

    mascot: a new one's body, and the original's that it has or its own model's nodes, as
    mascot.worn_body has them.
    """
    found = list(read_all(mod_files))
    table, models, seen = bytearray(), bytearray(), set()
    players = list(characters(disc, entries))
    for key, spec, path in found:
        item = names.item(key)
        if item not in ACCESSORIES or item in seen:
            raise SystemExit(f"{key} is not an accessory, or in two mods")
        seen.add(item)
        model = tfh.build(convert(disc, path, FIRST_MODULE + item, PARTS[spec.get("on", "head")]))
        models += bytes(-len(models) % 32)
        poses = {body: fit(spec, who, tfh.parse(m[0])["nodes"]) for who, body, m in players}
        for k in (15, 16):  # Bibi and Luki, who only the story plays, are built like Hal
            poses[k] = poses[14]
        if mascot:
            body, like, nodes = mascot
            poses[body] = fit(spec, "", nodes) if nodes else poses[like]
        table += struct.pack(">iIII", item, FIRST_MODULE + item, len(models), len(model))
        for body in range(BODIES):
            table += struct.pack(">7f", *(poses.get(body) or [0] * 7))
        models += model
    old = {k: module.symbols[k][:2] for k in ("__vt__17AppearanceCPlayer", "__vt__17CStaticDiscLoader")}
    known = modcode.addresses(name)
    data, new = modcode.add(module.data, name, modcode.compile_source(SOURCE, name), {
        "gAccessories": bytes(table), "gAccessoryCount": struct.pack(">i", len(found)), "gAccessoryData": bytes(models)})
    for vtable, at, before, after in (
            ("__vt__17AppearanceCPlayer", 0x08, "__dt__17AppearanceCPlayerFv", "AccessoryDestroy"),
            ("__vt__17AppearanceCPlayer", 0x18, "V18__17AppearanceCPlayerFv", "AccessoryUpdate"),
            ("__vt__17CStaticDiscLoader", 0x1C, "OnFinished__17CStaticDiscLoaderFv", "AccessoryLoad")):
        if modcode.entry(data, old[vtable], at).addend != known[before][2]:
            raise SystemExit(f"{vtable} has something else than {before}")
        modcode.redirect(data, old[vtable], at, new[after])
    grown = len(data) - len(module.data)
    module.data = data
    print(f"accessories: {', '.join(k for k, _, _ in found)}; {name}.rel is {grown} bytes longer")


def read_dresser(mod_files):
    """[(number, name, its values, the .glb's path)] of what some mods add to the dresser."""
    found = {}
    for mod in mod_files:
        with open(mod) as f:
            spec = json.load(f)
        for name, given in spec.get("dresser", {}).items():
            unknown = set(given) - (set(DEFAULTS) - {"on"}) - {
                "model", "characters", "part", "place", "page", "icon", "like", "at", "upright"}
            unknown |= set(given.get("characters", {})) - set(CHARACTERS)
            if unknown:
                raise SystemExit(f"{mod}: {name} has unknown values: {', '.join(sorted(unknown))}")
            if given.get("part") not in DRESSER or given.get("place") not in range(1, PART_PLACES + 1) or (
                    given.get("page", 2) not in range(2, PAGES + 1)):
                raise SystemExit(f"{mod}: {name} needs a part ({', '.join(DRESSER)}), a place from 1 to {PART_PLACES}, "
                                 f"and a page from 2 to {PAGES} if it has one")
            if not name.isascii() or "%" in name or not 0 < len(name) < 32:
                raise SystemExit(f"{mod}: {name}: a name has up to 31 plain characters, without %")
            number = (PAGE_PLACES * (given.get("page", 2) - 1) + PART_PLACES * list(DRESSER).index(given["part"]) +
                      given["place"] - 1)
            if number in found:
                raise SystemExit(f"{mod}: {name} has the place of {found[number][0]}")
            if given.get("like", 0) not in range(PAGE_PLACES) or {"at", "upright"} & set(given) and "like" not in given:
                raise SystemExit(f"{mod}: {name}: like is a number from 0 to {PAGE_PLACES - 1}, and at and upright need it")
            on, toward = DRESSER[given["part"]]
            folder = os.path.dirname(os.path.abspath(mod))
            values = {"toward": toward, **given, "on": on}
            if "icon" in given:
                values["icon"] = os.path.join(folder, given["icon"])
            found[number] = name, values, os.path.join(folder, given["model"])
    return [(k, *found[k]) for k in sorted(found)]


def icon(disc, spec, path):
    """A picture of an accessory, for the dresser's grid."""
    from PIL import Image
    import mods
    if "icon" in spec:
        return np.array(Image.open(spec["icon"]).convert("RGBA").resize((ICON, ICON), Image.Resampling.LANCZOS))
    nodes = convert(disc, path, 1, PARTS[spec["on"]], rigid=False)["nodes"]
    nodes[1]["invBind"] = np.eye(4)[:3].ravel()
    nodes[3]["joints"] = [{"ref": (tfh.LOCAL, 1)}]
    pos = np.frombuffer(nodes[3]["pos"], ">f4").reshape(-1, 3)
    yaw, big = 0.45 + math.pi * (spec["part"] == "back"), 4 * ICON
    pose = np.eye(4)
    pose[:3, :3] = G.rotation([math.radians(a) for a in {**DEFAULTS, **spec}["turn"]])
    c, s = math.cos(yaw), math.sin(yaw)
    view = np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
    seen = pos @ pose[:3, :3].T @ view.T
    low, high = seen.min(0), seen.max(0)
    out, depth = np.zeros((big, big, 3)), np.full((big, big), -1e9)
    mods.draw_mesh(nodes, nodes[3], {1: pose}, view, big, (view.T @ ((low + high) / 2), 1.12 * max((high - low)[:2])),
                   out, depth)
    a = (depth > -1e9).astype(float)
    blocks = lambda x: x.reshape(ICON, 4, ICON, 4, -1).mean((1, 3))  # noqa: E731
    cover = blocks(a)
    color = blocks(out * a[..., None]) / np.maximum(cover, 1e-6)
    return np.concatenate([color, cover * 255], -1).clip(0, 255).astype(np.uint8)


def icon_sheet(icons):
    """The .tpl of the icons, like that of the original's: RGB5A3, not repeated."""
    import tpl
    height = ICON * -(-len(icons) // ICON_COLUMNS)
    sheet = np.zeros((height, SHEET_WIDTH, 4), np.uint8)
    for i, picture in enumerate(icons):
        y, x = ICON * (i // ICON_COLUMNS), ICON * (i % ICON_COLUMNS)
        sheet[y:y + ICON, x:x + ICON] = picture
    head = struct.pack(">6I", tpl.MAGIC, 1, 12, 0x14, 0, height << 16 | SHEET_WIDTH) + struct.pack(
        ">6I", 5, 0x40, 0, 0, 1, 1)
    return head + bytes(0x40 - len(head)) + bytes(tpl.encode_image(sheet, SHEET_WIDTH, height, 5))


def dresser_fits(disc, module, spec, entries):
    """The poses of a dresser's accessory: {body: in the game}, {body: on the dresser's screen}."""
    game, screen = {}, {}
    for name, body, members in characters(disc, entries):
        if body >= 14:
            continue
        shown = tfh.parse(disc.members(FIRST_FIGURE + 2 * body)[0])["nodes"]
        worn = tfh.parse(members[0])["nodes"]
        if "like" in spec:
            row = 28 * PAGE_PLACES
            pose = struct.unpack_from(">7f", module.get("gPlayerMotionPoses", row, body), 28 * spec["like"])
            screen[body] = fit_like(spec, name, pose, shown)
            game[body] = fit_like(spec, name, pose, shown, worn) if entries.get(CHARACTERS[name][1]) else screen[body]
        else:
            screen[body], game[body] = fit(spec, name, shown), fit(spec, name, worn)
    return game, screen


def patch_dresser(disc, module, where, mod_files, entries, kinds, own=None):
    """Adds to the dresser what some mods have for it, and the code for more pages, to a module.

    kinds: {a new creature kind that is worn on: the one whose poses it has}. own: a mascot
    with a body of its own, as mascot.dresser_own has it.
    """
    found = read_dresser(mod_files)
    table, models, icons, screen = bytearray(), bytearray(), [], where == "alone"
    for number, name, spec, path in found:
        made = convert(disc, path, FIRST_DRESSER_MODULE + number, PARTS[spec["on"]])
        if instance_size(made["nodes"]) > WORN_SIZE:
            raise SystemExit(f"{path} has too many materials to be worn")
        model = tfh.build(made)
        models += bytes(-len(models) % 32)
        table += struct.pack(">iIIiB3xi32s", number, len(models), len(model), FIRST_DRESSER_MODULE + number, 0, 0,
                             name.encode())
        for poses in dresser_fits(disc, module, spec, entries):
            for body in range(14):
                table += struct.pack(">7f", *(poses[body] or [0] * 7))
        place = None
        if own:
            _, _, wear, nodes = own
            place = fit_like(spec, "", wear[spec["like"]], nodes) if "like" in spec else fit(spec, "", nodes)
        table += struct.pack(">7f", *(place or [0] * 7))
        models += model
        if screen:
            icons.append(icon(disc, spec, path))
    vtable = module.symbols["__vt__17CStaticDiscLoader"][:2]
    before = modcode.entry(module.data, vtable, 0x1C)
    others = {"NextLoad": (before.target_sec, before.addend)}
    blobs = {
        "gDresserItems": bytes(table), "gDresserItemCount": struct.pack(">i", len(found)),
        "gDresserModels": bytes(models),
        "gDresserOwnKind": struct.pack(">i", own[0] if own else -1),
        "gDresserOwnPoses": b"".join(struct.pack(">7f", *pose) for pose in (own[2] if own else [[0] * 7])),
        "gDresserKinds": bytes(kinds.get(k, k) for k in range(0x21))}
    if screen:
        sheet = icon_sheet(icons)
        others["sFigureModels"] = module.symbols["sFigureModels"][:2]
        blobs.update({
            "gDresserPages": struct.pack(">i", found[-1][0] // PAGE_PLACES + 1),
            "gDresserOwnFigure": struct.pack(">I", own[1] if own else 0),
            "gDresserIcons": sheet, "gDresserIconsSize": struct.pack(">I", len(sheet))})
    data, new = modcode.add(module.data, where, modcode.compile_source(DRESSER_SOURCE, where), blobs, others)
    data = modcode.recall(data, where, [(a, b, new[c]) for a, b, c in CALLS + (SCREEN_CALLS if screen else [])])
    modcode.redirect(data, vtable, 0x1C, new["DresserLoad"])
    grown = len(data) - len(module.data)
    module.data = data
    print(f"dresser: {', '.join(name for _, name, _, _ in found)}; {where}.rel is {grown} bytes longer")


def cmd_preview(args):
    from PIL import Image, ImageDraw
    import mods
    import newcreature
    disc, entries = tfh.Disc(args.iso), {}
    module = newcreature.Module(disc, "alone")
    for mod in args.with_ or ():
        entries.update(mods.replacements(disc, os.path.dirname(os.path.abspath(mod))))
    size, rows = 230, []
    for spec, path in [x[1:] for x in read_all([args.mod])] + [x[2:] for x in read_dresser([args.mod])]:
        model = convert(disc, path, 1, PARTS[spec.get("on", "head")], rigid=False)
        game = dresser_fits(disc, module, spec, entries)[0] if "part" in spec else None
        for name, _, members in characters(disc, entries):
            if "part" in spec and name == "Hal":  # only mascots wear them
                continue
            row = []
            at = game[CHARACTERS[name][0]] if "part" in spec else fit(spec, name, tfh.parse(members[0])["nodes"])
            for yaw, animation in ((0.35, 0), (-0.6, 0), (2.7, 0), (0.35, 2), (0.35, 5)):
                nodes = tfh.parse(members[0])["nodes"]
                pos = np.concatenate([np.frombuffer(nodes[i]["pos"], ">f4").reshape(-1, 3)
                                      for i in G.skinned_meshes(nodes)])
                box = np.array([0, np.median(pos[:, 1]) + 0.12 * np.ptp(pos[:, 1]), 0]), 1.75 * np.ptp(pos[:, 1])
                if animation:
                    curves, length = G.animation_of(members[animation])
                    G.pose(nodes, curves, length * 0.4)
                world = G.worlds(nodes)
                c, s, cp, sp = math.cos(yaw), math.sin(yaw), math.cos(0.2), math.sin(0.2)
                view = np.array([[1, 0, 0], [0, cp, -sp], [0, sp, cp]]) @ np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
                out, depth = np.full((size, size, 3), 40.0), np.full((size, size), -1e9)
                for i in G.skinned_meshes(nodes):
                    mods.draw_mesh(nodes, nodes[i], world, view, size, box, out, depth)
                if at:
                    pose = np.eye(4)
                    pose[:3, :3], pose[:3, 3] = G.rotation(at[3:6]) * at[6], at[:3]
                    other = copy.deepcopy(model["nodes"])
                    other[1]["invBind"] = np.eye(4)[:3].ravel()
                    other[3]["joints"] = [{"ref": (tfh.LOCAL, 1)}]
                    part = other[2]["target"][1]
                    mods.draw_mesh(other, other[3], {1: world[part] @ pose}, view, size, box, out, depth)
                row.append(out.clip(0, 255).astype(np.uint8))
            im = Image.fromarray(np.concatenate(row, 1))
            ImageDraw.Draw(im).text((4, 4), name, fill="white")
            rows.append(np.array(im))
    half = -(-len(rows) // 2)
    rows += [np.zeros_like(rows[0])] * (2 * half - len(rows))
    Image.fromarray(np.concatenate([np.concatenate(rows[:half]), np.concatenate(rows[half:])], 1)).save(args.out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", help="the disc; mods/playtest.json's if left out")
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("preview", help="draws the players with a mod's accessories")
    p.add_argument("mod")
    p.add_argument("out")
    p.add_argument("--with", dest="with_", nargs="*", help="mods that replace players' models")
    p.set_defaults(func=cmd_preview)
    args = ap.parse_args()
    if not args.iso:
        with open(os.path.join(HERE, "..", "mods", "playtest.json")) as f:
            args.iso = json.load(f)["iso"]
    args.func(args)


if __name__ == "__main__":
    main()
