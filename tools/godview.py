"""Shows what mods add to the host who plays as the god (server.rel's map screens).

    An area (tools/area.py) gets a map for the god's close view, drawn from its own model as
    seen from above. With "god" in its mod.json it also gets a mark and its name on the map
    of the world, which is the only way for the god to go there:

        god      {"at": [x, y], where the mark is on the map of the world, which is 640 by 480 (the
                 marks of the original are in gGodAreas, src/server/GodStateHandler.cpp),
                  "kind": 0 a field (if left out), 1 a town or the like}

    The original has 76 marks and uses 77 for none, so there is room for one more.

    A new creature or mascot gets a picture of its model as its icon on those maps; without
    one it has the icon of the creature whose place it takes. "icon" in its mod.json can name
    a picture of 24 by 32 to use instead.
"""

import json
import math
import os
import random
import struct

import numpy as np
from PIL import Image, ImageDraw

import accessories
import area
import mascot
import modcode
import mods
import newcreature
import rel
import tfh
import tfh_gltf as G
import tpl

SOURCE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "modcode", "godview.cpp")
MARKS, NO_MARK, MARK_SIZE, NAME = 76, 77, 48, 30  # gGodAreas; mNames' room, with a 0 at its end
ADD_ZONE = "AddZone__15GodStateHandlerFP5SZone"
DRAW = "GodDrawCreature__FP9SCreatureP9ScreenPos"
FIRST_ICON, ICON = 0x1000, (24, 32)  # as in modcode/godview.cpp
MARGIN = 34  # units around what one can walk on
DENSITY = 1.5  # pixels for a unit, as the original's maps have
LEAST = 320, 240  # a smaller map would not fill the screen
TILT = 75  # degrees; not straight from above, so that walls show a little
BACK = 40  # mods.draw's


def clouds(picture, seed):
    """The clouds that the original's maps have around them."""
    w, h = picture.size
    big = 3
    layer = Image.new("RGBA", (w * big, h * big))
    d, r = ImageDraw.Draw(layer), random.Random(seed)
    puffs = []
    for k in range(round((w + h) / 11)):
        along = k / round((w + h) / 11) * 2 * (w + h)
        x, y = ((along, 0) if along < w else (w, along - w) if along < w + h else
                (2 * w + h - along, h) if along < 2 * w + h else (0, 2 * (w + h) - along))
        puffs.append((x + r.uniform(-6, 6), y + r.uniform(-6, 6), r.uniform(20, 38)))
    for grow, color in (2.2, (206, 204, 226, 255)), (0, (250, 250, 255, 255)):
        for x, y, size in puffs:
            s = size + grow
            d.ellipse([big * (x - s), big * (y - s), big * (x + s), big * (y + s)], fill=color)
    layer = layer.resize((w, h), Image.Resampling.LANCZOS)
    return Image.alpha_composite(picture.convert("RGBA"), layer)


def draw_map(areas, entries, groups, zone):
    """A picture of an area, and the (x, z) of its first corner and of the last."""
    data = entries[areas.entries(zone, 0)[area.PARTS["ground"][0]]]
    corners = np.array([c[:3] for c in area.read_ground(area.Reader(data))["corners"]])
    low, high = corners[:, [0, 2]].min(0) - MARGIN, corners[:, [0, 2]].max(0) + MARGIN
    low, high = np.floor(low).astype(int), np.ceil(high).astype(int)
    density = max(DENSITY, *(need / n for need, n in zip(LEAST, high - low)))
    w, h = (int(math.ceil(n * density / 4)) * 4 for n in high - low)
    # Seen at an angle the ground is shorter from north to south, so it is stretched again.
    short, middle = math.sin(math.radians(TILT)), (low + high) / 2
    extent = float(max(high - low))
    size = 2 * max(w, h)
    seen = Image.fromarray(area.picture(areas, entries, zone, (middle[0], 0, middle[1], extent), TILT, 0, size, groups))
    part = (high - low) / extent * [1, short] * size / 2
    seen = seen.resize((w, h), Image.Resampling.LANCZOS,
                       (size / 2 - part[0], size / 2 - part[1], size / 2 + part[0], size / 2 + part[1]))
    return clouds(seen, zone), tuple(map(int, low)), tuple(map(int, high))


def map_file(picture):
    """A .tpl like those of the original's maps."""
    w, h = picture.size
    head = struct.pack(">6I", tpl.MAGIC, 1, 12, 20, 0, h << 16 | w) + struct.pack(">7I", 14, 64, 0, 0, 1, 1, 0)
    return head.ljust(64, b"\0") + tpl.encode_image(np.array(picture), w, h, 14)


def add_maps(disc, mod_files, entries, groups):
    """Puts the maps of the mods' areas among the files. Returns [(area, its spec, the row of gGodMapViews)]."""
    areas, found = area.Areas(disc), []
    specs = [spec for spec in map(newcreature.read, mod_files) if "area" in spec]
    for spec in specs:
        picture, low, high = draw_map(areas, entries, groups, spec["area"])
        entry = area.spare(areas, [map_file(picture)], [s["area"] for s in specs], entries).start
        found.append((spec["area"], spec, struct.pack(">6hI", *low, *high, *picture.size, entry)))
    return found


def add_mark(m, zone, spec):
    """One more mark on the map of the world, for one area."""
    god = spec["god"]
    name = spec["name"].encode("cp932")
    x, y = god["at"]
    if len(name) >= NAME or not (0 < x < 640 and 0 < y < 480) or god.get("kind", 0) not in (0, 1):
        raise SystemExit(f"area {zone}: its mark for the god needs a place on the map, kind 0 or 1, "
                         f"and a name of less than {NAME} letters")
    table = m.get("gGodAreas", MARK_SIZE * MARKS, 0)
    for k in range(MARKS):
        there = struct.unpack_from(">2h", table, MARK_SIZE * k)
        if math.dist(there, (x, y)) < 20:
            raise SystemExit(f"area {zone}: {table[MARK_SIZE * k + 18:][:NAME].split(bytes(1))[0].decode('cp932')} "
                             f"is at {there} on the god's map, too near to {(x, y)}")
    near = {struct.unpack(">I", m.get("gMapAreaTile", 4, out["to"]))[0] for out in spec["exits"]}
    links = sorted(near - {NO_MARK})[:5]
    links += [NO_MARK] * (5 - len(links))
    m.move("gGodAreas", table + struct.pack(">9h", x, y, god.get("kind", 0), zone, *links) + name.ljust(NAME, b"\0"))
    m.put("gMapAreaTile", 4, zone, struct.pack(">I", MARKS))
    m.finish()
    # The code stops at a number it has no bit for; there are 80 bits.
    _, section, at = modcode.addresses("server")[ADD_ZONE]
    at += rel.Rel(bytes(m.data)).sections[section][0]
    found = 0
    for k in range(at, at + 0x1F8, 4):
        word, = struct.unpack_from(">I", m.data, k)
        if word >> 26 == 10 and word & 0xFFFF == MARKS:  # cmplwi
            struct.pack_into(">I", m.data, k, word + 1)
            found += 1
    if not found:
        raise SystemExit("the god's marks are checked in another way than expected")


def portrait(nodes):
    """An icon of a model as it stands: its upper part, small, with a dark line around it."""
    box = np.concatenate([p for p in corners_of(nodes)])
    yaw = 0.35
    turned = box @ np.array([[math.cos(yaw), 0, math.sin(yaw)], [0, 1, 0], [-math.sin(yaw), 0, math.cos(yaw)]]).T
    low, high = turned.min(0), turned.max(0)
    w, h = ICON
    wide, tall = high[0] - low[0], high[1] - low[1]
    unit = max(wide / (w - 2), tall / (h - 2) * 0.75)  # of a pixel; what is taller shows its upper part
    k = 8
    size = max(w, h) * k
    top = high[1] - unit * (min(h - 2, tall / unit) / 2)
    middle = np.array([(box[:, 0].min() + box[:, 0].max()) / 2, top, (box[:, 2].min() + box[:, 2].max()) / 2])
    img = mods.draw(nodes, yaw, size, (middle, unit * max(w, h)), 0.0, lit=True).astype(float)
    cover = (img != BACK).any(-1).astype(float)
    cut = (size - w * k) // 2
    img, cover = img[:, cut:cut + w * k], cover[:, cut:cut + w * k]
    small = lambda a: a.reshape(h, k, w, k, -1).mean((1, 3))  # noqa: E731
    part = small(cover)
    color = small(img * cover[..., None]) / np.maximum(part, 1e-6)
    color = np.clip((color - 110) * 1.15 + 125, 0, 255)
    solid = part[..., 0] > 0.45
    solid[[0, -1]] = solid[:, [0, -1]] = False  # room for the line
    near = np.zeros_like(solid)
    for dy, dx in (0, 1), (1, 0), (0, -1), (-1, 0):
        near |= np.roll(solid, (dy, dx), (0, 1))
    out = np.zeros((h, w, 4))
    out[solid] = np.concatenate([color, np.full((h, w, 1), 255.0)], -1)[solid]
    out[near & ~solid] = 40, 28, 40, 255
    return out.astype(np.uint8)


def corners_of(nodes):
    """The corners of a posed model."""
    world = G.worlds(nodes)
    for i in G.skinned_meshes(nodes):
        mesh = nodes[i]
        pos = np.frombuffer(mesh["pos"], ">f4").reshape(-1, 3).astype(float)
        bones = [world[r["ref"][1]] @ np.vstack([np.reshape(nodes[r["ref"][1]]["invBind"], (3, 4)), [0, 0, 0, 1]])
                 for r in mesh["joints"]]
        groups = np.array([sum(e["e"][1] * bones[e["e"][0]] for e in g["entries"]) for g in mesh["groups"]])
        for p, v, _ in G.triangles(mesh):
            m = groups[[p["mtx"][k // 3]["group"] for k in v["m"]]]
            yield np.einsum("nij,nj->ni", m[:, :3, :3], pos[v["p"]]) + m[:, :3, 3]


def icon(folder, spec, model, still):
    """The icon that a mod names, or one made from its model and how it stands."""
    if "icon" in spec:
        picture = Image.open(os.path.join(folder, spec["icon"])).convert("RGBA")
        if picture.size != ICON:
            raise SystemExit(f"{spec['icon']} must be {ICON[0]} by {ICON[1]}")
        return np.array(picture)
    nodes = tfh.parse(model)["nodes"]
    if still:
        curves, _ = G.animation_of(still)
        G.pose(nodes, curves, 0)
    return portrait(nodes)


def icons(disc, m, mod_files):
    """[(creature kind, its icon)] of what the mods add."""
    out = []
    for mod in mod_files:
        spec, folder = newcreature.read(mod), os.path.dirname(os.path.abspath(mod))
        if "pack" not in spec or "like" not in spec:
            continue
        with open(os.path.join(folder, spec["pack"]), "rb") as f:
            members = tfh.split(newcreature.decompress(f.read()))
        by_id = {struct.unpack_from(">I", x)[0]: x for x in members}
        body = m.get("gCreatureKindTable", 1, int(str(spec["like"]), 0))[0]
        row = struct.unpack(">17i", newcreature.Module(disc, "alone").get("gCreatureAnims", 68, body))
        out.append((int(str(spec["id"]), 0), icon(folder, spec, by_id[row[0]], by_id.get(row[1]))))
    found = mascot.read(mod_files)
    if found:
        spec, folder, body = found
        own = mascot.own_body(found)
        if own or "icon" in spec:
            own, pack = own or ({"slots": [0]}, [None, None])
            out.append((mascot.STORY_KIND, icon(folder, spec, pack[0], pack[own["slots"][0] + 1])))
        else:
            out.append((mascot.STORY_KIND, m.get("sGodIcons", 8, body + 1)))
    return out


def patch(disc, m, mod_files, maps):
    """Adds the maps, the mark and the icons to server.rel."""
    marked = 0
    for zone, spec, row in maps:
        m.put("gGodMapViews", 16, zone, row)
        if "god" in spec:
            if marked:
                raise SystemExit("only one area can have a mark on the god's map")
            add_mark(m, zone, spec)
            marked += 1
        print(f"area {zone}: a map for the god" + (" and a mark on the world's" if "god" in spec else
              '; without "god" in the mod.json the god can\'t go there'))
    pictures = bytearray()
    for kind, picture in icons(disc, m, mod_files):
        if isinstance(picture, bytes):
            m.put("sGodIcons", 8, kind, picture)
            continue
        m.put("sGodIcons", 8, kind, struct.pack(">IHxx", FIRST_ICON + len(pictures) // (2 * ICON[0] * ICON[1]), 0))
        pictures += tpl.encode_image(picture, *ICON, 5)
    if pictures:
        m.data, new = modcode.add(m.data, "server", modcode.compile_source(SOURCE, "server"), {"gGodIconPictures": bytes(pictures)})
        m.data = modcode.recall(m.data, "server", [(DRAW, "BindTexture2DPalette", new["GodIconBind"])])
