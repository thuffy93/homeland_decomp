#!/usr/bin/env python3
"""Makes a creature's pack from a model that has a skeleton and animations of its own.

    tools/rigimport.py show MODEL                      its joints, materials and clips
    tools/rigimport.py sheet RIG.json OUT.png [PART]   pictures of every clip, or of those with PART in their name
    tools/rigimport.py make RIG.json [--preview OUT.png]

MODEL is a .glb (Blender: File > Export > glTF 2.0, glTF Binary, with all actions) or a
Collada .dae with one matrix per joint and key. tools/newcreature.py takes the pack that
`make` writes; the creature's mod.json needs a "body", as its size isn't `like`'s. RIG.json:

    model    the file
    out      the pack to write, .comp
    like     the creature it is made from, as in mod.json; it says which movements are needed
    height   how high it is in the game at rest; townspeople are about 4 to 6
    turn     degrees to turn it about its height, so that it looks towards +z, if it doesn't
    points   {"head", "chest", "hips", "left hand", "right hand": a joint, "left shoulder" and
             "right shoulder": the joints that begin the arms}
    eyes     {"material": M, "pictures": PNG}: that material's triangles become a left and a right
             eye, and the PNG has the open eye above the shut one, so that it blinks
    backs    false: faces are only seen from their front, as some models need that have an inside
             and an outside in the same place
    speed    of all clips, 1 if left out. Nintendo DS models are often exported twice too fast: 0.5
    shadow   the color of the side away from the light, "b8bccc" if left out
    clips    {movement: a clip's name, or {"clip", and what differs from the usual:
               "speed"      of this one, times the one above
               "frames"     how long it takes, in place of a speed
               "from", "to" seconds of the clip
               "loop"       whether its end leads back to its start
               "still"      true: it stays on the spot, sideways and forward
               "eyes"       the eyes' picture, all the time}, or a list of these to play one after another}

The movements: {movements}.
In the game's monsters guard, hit, faint and cast are poses that stay still ("from" and "to"
the same), and a strike takes 34 frames and ends where it began. What isn't given and `like` has is made from a near one. The game runs at 30 frames a second.
"""

import argparse
import json
import math
import os
import struct
import sys
import tempfile
import xml.etree.ElementTree as ET
from multiprocessing import Pool

import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402
import mods  # noqa: E402
import newcreature  # noqa: E402
import rig  # noqa: E402
import tfh  # noqa: E402
import tfh_gltf as G  # noqa: E402
import tfh_mesh  # noqa: E402
from comp import compress  # noqa: E402

MOVES = ("stand", "walk", "ready", "swing", "guard", "hit", "faint", "gather", "cast", "strike", "offer", "glad", "angry", "sad",
         None, "startled")
LOOPS = {"stand", "walk", "ready", "guard", "faint", "sad"}
NEAR = {"walk": "stand", "ready": "stand", "swing": "strike", "guard": "ready", "hit": "ready", "faint": "hit", "gather": "cast",
        "cast": "ready", "strike": "cast", "offer": "stand", "glad": "stand", "angry": "ready", "sad": "stand", "startled": "hit"}
__doc__ = __doc__.replace("{movements}", ", ".join(m for m in MOVES if m))
RATE = 30
BLEND = 6  # frames from one clip into the next
TILE, HIGH = 160, 1.25


class Rig:
    """A model with its skeleton.

    joints    {name: parent's name or None}, parents first
    local     {name: matrix from its parent, as the file has it}
    bind      {name: where the joint is for the mesh}
    parts     [(material, places, normals, uvs from the top, triangles, joints by number, weights)]
    pictures  {material: (RGBA picture, (wrap across, wrap up))}
    clips     {name: (seconds, a function of the time giving {joint: matrix from its parent})}
    base      what is above the skeleton
    """

    def __init__(self):
        self.joints, self.local, self.bind, self.parts = {}, {}, {}, []
        self.pictures, self.clips, self.base = {}, {}, np.eye(4)

    def add_clip(self, name, times, sample):
        """Its time counts from the first key; Blender's start at frame 1."""
        if times:
            first = min(t[0] for t in times)
            self.clips[name] = max(t[-1] for t in times) - first, lambda t: sample(first + t)

    def worlds(self, local):
        out = {}
        for name, parent in self.joints.items():
            out[name] = (out[parent] if parent else self.base) @ local.get(name, self.local[name])
        return out


def between(a, b, u):
    """A matrix on the way from a to b: good for the small steps between keys."""
    m = a + (b - a) * u
    x, _, y = np.linalg.svd(m[:3, :3])
    size = np.cbrt(np.linalg.det(a[:3, :3])) * (1 - u) + np.cbrt(np.linalg.det(b[:3, :3])) * u
    m[:3, :3] = x @ y * size
    return m


def read_dae(path):
    root = ET.parse(path).getroot()
    for e in root.iter():
        e.tag = e.tag.split("}")[-1]
    ids = {e.get("id"): e for e in root.iter() if e.get("id")}
    at = lambda url: ids[url.lstrip("#")]  # noqa: E731
    numbers = lambda e: np.array((e.text or "").split(), float)  # noqa: E731

    def source(url):
        s = at(url)
        if s.tag == "vertices":
            s = at(s.find("input").get("source"))
        a = s.find("float_array")
        return numbers(a).reshape(-1, int(s.find("technique_common/accessor").get("stride", 1)))

    def matrix(node):
        m = np.eye(4)
        for e in node:
            if e.tag == "matrix":
                m = m @ numbers(e).reshape(4, 4)
            elif e.tag in ("translate", "rotate", "scale"):
                raise SystemExit(f"{path}: its joints aren't given as matrices; load it in Blender and export a .glb")
        return m

    out, by_id, by_sid = Rig(), {}, {}

    def walk(node, parent, above):
        m = matrix(node)
        if node.get("type") == "JOINT":
            name = node.get("name") or node.get("id")
            if name in out.joints:
                raise SystemExit(f"{path}: two joints are called {name}")
            if parent is None:
                out.base = above
            out.joints[name], out.local[name] = parent, m
            by_id[node.get("id")] = by_sid[node.get("sid")] = name
            parent = name
        for child in node.findall("node"):
            walk(child, parent, above @ m)
    for node in root.find("library_visual_scenes/visual_scene").findall("node"):
        walk(node, None, np.eye(4))
    order = list(out.joints)

    axis = root.findtext("asset/up_axis", "Y_UP")
    if axis != "Y_UP":
        raise SystemExit(f"{path}: {axis}, but it should be Y_UP")
    for material in root.iter("material"):
        effect = at(material.find("instance_effect").get("url"))
        image = effect.find(".//surface/init_from")
        if image is None:
            color = numbers(effect.find(".//diffuse/color")) * 255 if effect.find(".//diffuse/color") is not None else [200, 200, 200, 255]
            picture = np.tile(np.array(color, np.uint8), (8, 8, 1))
        else:
            file = os.path.join(os.path.dirname(path), at(image.text).findtext("init_from"))
            picture = np.array(Image.open(file).convert("RGBA"))
        wrap = tuple({"WRAP": 1, "MIRROR": 2}.get(effect.findtext(f".//sampler2D/{w}", "WRAP"), 0) for w in ("wrap_s", "wrap_t"))
        out.pictures[material.get("name") or material.get("id")] = picture, wrap

    symbols = {e.get("symbol"): (at(e.get("target")).get("name") or e.get("target").lstrip("#")) for e in root.iter("instance_material")}
    for controller in root.iter("controller"):
        skin = controller.find("skin")
        shape = numbers(skin.find("bind_shape_matrix")).reshape(4, 4) if skin.find("bind_shape_matrix") is not None else np.eye(4)
        for e in skin.find("joints").findall("input"):
            s = at(e.get("source"))
            if e.get("semantic") == "JOINT":
                names = [by_sid.get(n) or by_id[n] for n in s.find("Name_array" if s.find("Name_array") is not None else "IDREF_array").text.split()]
            else:
                inverse = numbers(s.find("float_array")).reshape(-1, 4, 4)
        out.bind.update({n: np.linalg.inv(m) for n, m in zip(names, inverse)})
        e = skin.find("vertex_weights")
        weight = source(next(i for i in e.findall("input") if i.get("semantic") == "WEIGHT").get("source"))[:, 0]
        counts, v = numbers(e.find("vcount")).astype(int), numbers(e.find("v")).astype(int).reshape(-1, 2)
        table, k = np.zeros((len(counts), len(order))), 0
        for i, n in enumerate(counts):
            for j, w in v[k:k + n]:
                table[i, order.index(names[j])] += weight[w]
            k += n
        mesh = at(skin.get("source")).find("mesh")
        for prim in mesh:
            if prim.tag not in ("polylist", "triangles", "polygons"):
                continue
            inputs = {}
            for i in sorted(prim.findall("input"), key=lambda i: int(i.get("set", 0))):  # the first set of UVs
                inputs.setdefault(i.get("semantic"), (int(i.get("offset")), i.get("source")))
            for i in at(inputs["VERTEX"][1]).findall("input"):  # what goes with each vertex
                inputs.setdefault(i.get("semantic"), (inputs["VERTEX"][0], i.get("source")))
            width = max(int(i.get("offset")) for i in prim.findall("input")) + 1
            p = np.concatenate([numbers(q) for q in prim.findall("p")]).astype(int).reshape(-1, width)
            sides = numbers(prim.find("vcount")).astype(int) if prim.find("vcount") is not None else [3] * (len(p) // 3)
            if prim.tag == "polygons":
                sides = [len(q.text.split()) // width for q in prim.findall("p")]
            faces, k = [], 0
            for n in sides:
                faces += [(k, k + i, k + i + 1) for i in range(1, n - 1)]
                k += n
            o, url = inputs["VERTEX"]
            places = source(url)[p[:, o]] @ shape[:3, :3].T + shape[:3, 3]
            if "NORMAL" in inputs:
                normals = source(inputs["NORMAL"][1])[p[:, inputs["NORMAL"][0]]] @ np.linalg.inv(shape[:3, :3])
            else:
                normals = smooth(places, np.array(faces))
            uv = source(inputs["TEXCOORD"][1])[p[:, inputs["TEXCOORD"][0]], :2] * [1, -1] + [0, 1] if "TEXCOORD" in inputs else np.zeros((len(p), 2))
            out.parts.append((symbols.get(prim.get("material"), prim.get("material")), places, normals, uv, np.array(faces), table[p[:, o]]))

    channels = {}
    for a in root.iter("animation"):
        for c in a.findall("channel"):
            node, _, field = c.get("target").partition("/")
            s = {i.get("semantic"): i.get("source") for i in at(c.get("source")).findall("input")}
            keys = source(s["OUTPUT"])
            if node in by_id and keys.shape[1] == 16:
                channels.setdefault(a.get("id"), []).append((by_id[node], source(s["INPUT"])[:, 0], keys.reshape(-1, 4, 4)))
    clips = {c.get("name") or c.get("id"): [x for i in c.findall("instance_animation") for x in channels.get(i.get("url").lstrip("#"), [])]
             for c in root.iter("animation_clip")} or {"all": [x for v in channels.values() for x in v]}
    for name, curves in clips.items():
        def sample(t, curves=curves):
            pose = {}
            for joint, times, keys in curves:
                k = int(np.clip(np.searchsorted(times, t, "right") - 1, 0, max(0, len(times) - 2)))
                if len(times) == 1:
                    pose[joint] = keys[0]
                else:
                    pose[joint] = between(keys[k], keys[k + 1], float(np.clip((t - times[k]) / (times[k + 1] - times[k]), 0, 1)))
            return pose
        out.add_clip(name, [c[1] for c in curves], sample)
    return out


def turned(q):
    a, b, c, w = np.asarray(q) / np.linalg.norm(q)
    return np.array([[1 - 2 * (b * b + c * c), 2 * (a * b - c * w), 2 * (a * c + b * w)],
                     [2 * (a * b + c * w), 1 - 2 * (a * a + c * c), 2 * (b * c - a * w)],
                     [2 * (a * c - b * w), 2 * (b * c + a * w), 1 - 2 * (a * a + b * b)]])


def read_glb(path):
    g, out = G.Gltf(path), Rig()
    skins = {x["skin"] for x in g.nodes if "skin" in x and "mesh" in x}
    numbers = {j for s in skins for j in g.j["skins"][s]["joints"]}
    if not numbers:
        raise SystemExit(f"{path}: it has no mesh with a skeleton")
    for j in list(numbers):  # and what is between them
        up = []
        while j in g.parent:
            j = g.parent[j]
            up.append(j)
            if j in numbers:
                numbers.update(up)
    called, name_of = {}, {}

    def name(i):
        n = g.nodes[i].get("name", f"node {i}")
        called[n] = called.get(n, 0) + 1
        return n if called[n] == 1 else f"{n} ({called[n]})"

    def parts_of(i):
        x = g.nodes[i]
        if "matrix" in x:
            m = np.reshape(x["matrix"], (4, 4)).T
            size = np.linalg.norm(m[:3, :3], axis=0)
            return [m[:3, 3], m[:3, :3] / size, size]
        return [np.array(x.get("translation", (0, 0, 0)), float), turned(x.get("rotation", (0, 0, 0, 1))), np.array(x.get("scale", (1, 1, 1)), float)]

    def joined(p):
        m = np.eye(4)
        m[:3, :3], m[:3, 3] = p[1] * p[2], p[0]
        return m

    def walk(i, parent):
        if i in numbers:
            n = name_of[i] = name(i)
            if parent is None:
                out.base = g.world(g.parent[i]) if i in g.parent else np.eye(4)
            out.joints[n], out.local[n] = parent, joined(parts_of(i))
            parent = n
        for c in g.nodes[i].get("children", []):
            walk(c, parent)
    for i in range(len(g.nodes)):
        if i not in g.parent:
            walk(i, None)
    order = list(out.joints)

    for x in g.nodes:
        if "mesh" not in x or "skin" not in x:
            continue
        skin = g.j["skins"][x["skin"]]
        inverse = g.array(skin["inverseBindMatrices"]).reshape(-1, 4, 4).transpose(0, 2, 1)
        out.bind.update({name_of[j]: np.linalg.inv(m) for j, m in zip(skin["joints"], inverse)})
        for p in g.j["meshes"][x["mesh"]]["primitives"]:
            a = p["attributes"]
            if p.get("mode", 4) != 4 or "JOINTS_0" not in a:
                raise SystemExit(f"{path}: {x.get('name')} must be triangles that follow the skeleton")
            places = g.array(a["POSITION"])
            faces = (g.array(p["indices"])[:, 0].astype(int) if "indices" in p else np.arange(len(places))).reshape(-1, 3)
            normals = g.array(a["NORMAL"]) if "NORMAL" in a else smooth(places, faces)
            uv = g.array(a["TEXCOORD_0"]) if "TEXCOORD_0" in a else np.zeros((len(places), 2))
            table = np.zeros((len(places), len(order)))
            for k in range(4):
                if f"JOINTS_{k}" in a:
                    js, ws = g.array(a[f"JOINTS_{k}"]).astype(int), g.array(a[f"WEIGHTS_{k}"])
                    for c in range(4):
                        np.add.at(table, (np.arange(len(places)), [order.index(name_of[skin["joints"][j]]) for j in js[:, c]]), ws[:, c])
            m = p.get("material")
            if m is None:
                raise SystemExit(f"{path}: {x.get('name')} has no material")
            material = g.j["materials"][m].get("name", f"material {m}")
            out.pictures[material] = g.picture(m), tuple(g.wrap(m))
            out.parts.append((material, places, normals, uv, faces, table))

    for n, clip in enumerate(g.j.get("animations", [])):
        curves = []
        for c in clip["channels"]:
            s, field = clip["samplers"][c["sampler"]], c["target"]["path"]
            if c["target"].get("node") not in name_of or field == "weights":
                continue
            values = g.array(s["output"])
            if s.get("interpolation") == "CUBICSPLINE":
                values = values[1::3]
            curves.append((c["target"]["node"], ("translation", "rotation", "scale").index(field), g.array(s["input"])[:, 0], values,
                           s.get("interpolation") == "STEP"))

        def sample(t, curves=curves):
            pose = {}
            for i, field, times, values, step in curves:
                k = int(np.clip(np.searchsorted(times, t, "right") - 1, 0, max(0, len(times) - 2)))
                v = values[min(k, len(values) - 1)]
                if len(times) > 1:
                    u = float(np.clip((t - times[k]) / (times[k + 1] - times[k]), 0, 1))
                    w = values[k + 1]
                    if step:
                        v = w if u >= 1 else v
                    else:
                        v = v + ((-w if field == 1 and v @ w < 0 else w) - v) * u
                pose.setdefault(i, parts_of(i))[field] = turned(v) if field == 1 else v
            return {name_of[i]: joined(p) for i, p in pose.items()}
        out.add_clip(clip.get("name", f"clip {n}"), [c[2] for c in curves], sample)
    return out


def smooth(places, faces):
    out, same = np.zeros_like(places), np.unique(places.round(4), axis=0, return_inverse=True)[1].reshape(-1)
    n = np.cross(places[faces[:, 1]] - places[faces[:, 0]], places[faces[:, 2]] - places[faces[:, 0]])
    for c in range(3):
        np.add.at(out, same[faces[:, c]], n)
    out = out[same]
    return out / (np.linalg.norm(out, axis=1)[:, None] + 1e-9)


def read(path):
    out = read_dae(path) if path.lower().endswith(".dae") else read_glb(path)
    if not out.parts:
        raise SystemExit(f"{path}: it has no mesh that follows the skeleton")
    rest = out.worlds({})
    for name, parent in out.joints.items():  # joints that no vertex follows
        if name not in out.bind:
            out.bind[name] = out.bind[parent] @ out.local[name] if parent else rest[name]
    return out


def angles(m):
    """A rotation about x, then y, then z, as the game's nodes have it."""
    y = math.asin(float(np.clip(-m[2, 0], -1, 1)))
    if abs(m[2, 0]) < 0.9999:
        return np.array([math.atan2(m[2, 1], m[2, 2]), y, math.atan2(m[1, 0], m[0, 0])])
    return np.array([math.atan2(-m[1, 2], m[1, 1]), y, 0.0])


def near(a, before):
    """The same rotation in the angles closest to the ones before, so that a curve takes the short way."""
    turn = lambda v: v + 2 * math.pi * np.round((before - v) / (2 * math.pi))  # noqa: E731
    return min(turn(a), turn(np.array([a[0] + math.pi, math.pi - a[1], a[2] + math.pi])), key=lambda v: abs(v - before).sum())


def pure(m):
    a, _, b = np.linalg.svd(m[:3, :3])
    return a @ b


class Maker:
    """A Rig in the game's form."""

    def __init__(self, file, disc):
        with open(file) as f:
            self.spec = json.load(f)
        # The numbers of the modules of `like`: its model's, and by movement its animations'.
        m = newcreature.Module(disc, "client")
        body = m.get("gCreatureKindTable", 1, int(str(self.spec["like"]), 0))[0]
        self.number, *self.numbers = struct.unpack(">17i", m.get("gCreatureAnims", 68, body))
        self.folder = os.path.dirname(os.path.abspath(file))
        self.rig = read(os.path.join(self.folder, self.spec["model"]))
        t = math.radians(self.spec.get("turn", 0))
        self.turn = np.array([[math.cos(t), 0, math.sin(t)], [0, 1, 0], [-math.sin(t), 0, math.cos(t)]])
        y = np.concatenate([p[1] for p in self.rig.parts])[:, 1]
        self.size = self.spec["height"] / np.ptp(y)
        self.floor = y.min()
        self.joints = {n: (p, tuple(self.place(self.rig.bind[n][:3, 3]))) for n, p in self.rig.joints.items()}
        missing = set(self.spec["points"].values()) - set(self.joints)
        if missing:
            raise SystemExit(f"{file}: no such joint: {', '.join(sorted(missing))}")
        self.build()

    def place(self, p):
        return (np.asarray(p) - [0, self.floor, 0]) @ self.turn.T * self.size

    def build(self):
        """The module of the model, and the numbers of its nodes."""
        eyes = self.spec.get("eyes")
        parts, slots, pictures, sheets = [], [], [], {}
        names = list(dict.fromkeys(p[0] for p in self.rig.parts))
        if eyes and eyes["material"] not in names:
            raise SystemExit(f"no material is called {eyes['material']}; there are {', '.join(names)}")
        for name in names:
            if eyes and name == eyes["material"]:
                continue
            slots.append(1)
            pictures.append(self.rig.pictures[name])
            parts += [(len(slots) - 1, *p[1:]) for p in self.rig.parts if p[0] == name]
        for side, sign in ("left eye", 1), ("right eye", -1):
            if not eyes:
                continue
            slots.append((side, 2))
            sheets[str(len(slots) - 1)] = os.path.join(self.folder, eyes["pictures"])
            sheet = np.array(Image.open(sheets[str(len(slots) - 1)]).convert("RGBA"))
            pictures.append((sheet[:len(sheet) // 2], self.rig.pictures[eyes["material"]][1]))
            for p in self.rig.parts:
                if p[0] == eyes["material"]:
                    mine = (self.place(p[1])[p[4]].mean(1)[:, 0] * sign) > 0
                    parts.append((len(slots) - 1, *p[1:4], p[4][mine], p[5]))
        color = bytes.fromhex(self.spec.get("shadow", "b8bccc"))
        module, self.names = rig.model(self.number, self.joints, self.spec["points"], slots, color, self.spec["height"] * 1.3)
        nodes = module["nodes"]
        mesh = nodes[G.skinned_mesh(nodes)]
        mesh["cull"] = 2 if self.spec.get("backs", True) else 0
        for (_, _, at), (_, wrap) in zip(G.material_slots(nodes), pictures):
            tex = nodes[G.layers(nodes[at])[0]["ref"][1]]
            tex["wrapS"], tex["wrapT"] = wrap
        g = G.Glb()
        _, skin = G.add_skeleton(g, nodes)
        order = [r["ref"][1] for r in mesh["joints"]]
        column = [order.index(self.names[n]) for n in self.joints]
        prims, materials = [], []
        for k, (picture, wrap) in enumerate(pictures):
            clear = (picture[..., 3] < 128).any() and not (k and isinstance(slots[k], tuple))
            materials.append(g.material(f"material_{k}", picture, "MASK" if clear else "OPAQUE", wrap))
        for k, places, normals, uv, faces, table in parts:
            if not len(faces):
                continue
            most = np.argsort(-table, axis=1)[:, :4]
            weights = np.take_along_axis(table, most, 1)
            prims.append(g.primitive(materials[k], self.place(places), normals @ self.turn.T, uv, faces, np.array(column)[most],
                                     weights / weights.sum(1)[:, None]))
        g.j["scenes"][0]["nodes"].append(g.add("nodes", {"name": "creature", "skin": skin, "mesh": g.add("meshes", {"name": "creature", "primitives": prims})}))
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "creature.glb")
            g.save(path)
            self.about = G.fill_from_glb(module, path, sheets)
        self.eyes = [f"material {k}" for k, s in enumerate(slots) if isinstance(s, tuple)]
        self.rest = {n: nodes[self.names[n]]["pos"] for n in self.joints}
        self.module = module
        data = tfh.build(module)
        self.data = data + bytes(-len(data) % 4)

    def piece(self, want, loop):
        """(frames, the pose at a frame, the settings) of one clip."""
        if want["clip"] not in self.rig.clips:
            raise SystemExit(f"no clip is called {want['clip']}")
        seconds, sample = self.rig.clips[want["clip"]]
        start, end = (min(want.get(k, v), seconds) for k, v in (("from", 0), ("to", seconds)))
        if end < start:
            raise SystemExit(f"{want['clip']}: \"to\" is before \"from\"")
        speed = want.get("speed", 1) * self.spec.get("speed", 1)
        loop = want.get("loop", loop)
        one, other = sample(start), sample(end)
        # A loop whose last key isn't its first again needs one step more, back to it.
        step = 1 / 60 if loop and any(abs(one[n] - other[n]).max() > 1e-3 * max(1, abs(one[n]).max()) for n in one) else 0
        length = want.get("frames", (end + step - start) * RATE / speed)
        length = max(rig.FRAMES, round(length / rig.FRAMES) * rig.FRAMES)

        def pose(t):
            time = start + (end + step - start) * t / length
            if time > end + 1e-6:
                return {n: between(other[n], one[n], (time - end) / step) for n in other}
            return sample(time)
        return length, pose, want

    def clip(self, want, loop, number):
        """One clip as an animation module. want: as in "clips"."""
        pieces = want if isinstance(want, list) else [want]
        pieces = [self.piece({"clip": p} if isinstance(p, str) else p, loop and len(pieces) == 1) for p in pieces]
        length = sum(n for n, _, _ in pieces)
        before = {n: np.zeros(3) for n in self.joints}
        frames = []
        for t in range(0, length + 1, rig.FRAMES):
            at, k = t, 0
            while k < len(pieces) - 1 and at >= pieces[k][0]:
                at, k = at - pieces[k][0], k + 1
            local, want = self.rig.local | pieces[k][1](at), pieces[k][2]
            if k and at < BLEND:  # out of the end of the one before
                old = self.rig.local | pieces[k - 1][1](pieces[k - 1][0])
                local = {n: between(old[n], local[n], at / BLEND) for n in local}
            world = self.rig.worlds(local)
            place = {n: self.place(world[n][:3, 3]) for n in self.joints}
            turned = {n: self.turn @ pure(world[n]) @ pure(self.rig.bind[n]).T @ self.turn.T for n in self.joints}
            f = {}
            for n, (parent, at) in self.joints.items():
                up = turned[parent] if parent else np.eye(3)
                before[n] = near(angles(up.T @ turned[n]), before[n])
                f[n] = tuple(np.degrees(before[n]))
                move = up.T @ (place[n] - (place[parent] if parent else 0)) - (np.array(at) - (self.joints[parent][1] if parent else 0))
                f[f"{n} +"] = tuple(move)
            if want.get("still"):
                hips = self.spec["points"]["hips"]
                f["at"] = tuple((np.array(self.joints[hips][1]) - place[hips]) * [1, 0, 1])
            if "eyes" in want:
                f.update({m: want["eyes"] for m in self.eyes})
            frames.append(f)
        for n in self.joints:  # joints that stay where they are need no curve for it
            if max(np.abs(f[f"{n} +"]).max() for f in frames) < 0.01:
                for f in frames:
                    del f[f"{n} +"]
        return rig.animation(number, self.number, self.names, length, lambda t: frames[t // rig.FRAMES], self.rest), length

    def pack(self):
        """The modules with `like`'s numbers, and {movement: (member, length)}."""
        clips = dict(self.spec["clips"])
        unknown = set(clips) - set(MOVES)
        if unknown:
            raise SystemExit(f"no such movement: {', '.join(unknown)}")
        number = {}
        for k, i in enumerate(self.numbers):
            if i != -1 and MOVES[k]:
                number.setdefault(i, []).append(MOVES[k])
        members, made = [], {}
        for i, moves in number.items():
            move = next((v for v in moves if v in clips), moves[0])
            use = move
            while use not in clips:
                use = NEAR.get(use)
                if use is None:
                    raise SystemExit('"clips" needs at least "stand"')
            data, length = self.clip(clips[use], move in LOOPS, i)
            members.append(data)
            made[move] = len(members), length
            print(f"  {' and '.join(moves)}: {length} frames{'' if use == move else f', made from {use}'}")
        return [self.data] + members, made


def tile(job):
    members, k, t, yaw, high, size = job
    nodes = tfh.parse(members[0])["nodes"]
    if k:
        G.pose(nodes, G.animation_of(members[k])[0], t)
    return mods.draw(nodes, yaw, size, (np.array([0, high * 0.5, 0]), high * HIGH), lit=False)


def draw(members, rows, high, path, across, columns):
    """rows: [(label, member, length)], each as so many pictures."""
    jobs = [(members, k, n * p / max(1, across - 1), 0.6, high, TILE) for _, k, n in rows for p in range(across)]
    with Pool(min(8, os.cpu_count() or 1)) as pool:
        tiles = pool.map(tile, jobs, 4)
    strips = [np.concatenate(tiles[i:i + across], 1) for i in range(0, len(tiles), across)]
    strips += [np.zeros_like(strips[0])] * (-len(strips) % columns)
    im = Image.fromarray(np.concatenate([np.concatenate(strips[i:i + columns], 1) for i in range(0, len(strips), columns)]))
    d = ImageDraw.Draw(im)
    for i, (label, _, _) in enumerate(rows):
        d.text((i % columns * across * TILE + 4, i // columns * TILE + 3), label, fill="yellow")
    im.save(path)


def cmd_show(args):
    r = read(args.model)
    y = np.concatenate([p[1] for p in r.parts])
    print(f"{sum(len(p[4]) for p in r.parts)} triangles, from {y.min(0).round(2)} to {y.max(0).round(2)}")
    for name, (picture, _) in r.pictures.items():
        print(f"material {name}: {picture.shape[1]} by {picture.shape[0]}, {sum(len(p[4]) for p in r.parts if p[0] == name)} triangles")
    for name, parent in r.joints.items():
        depth, up = 0, parent
        while up:
            depth, up = depth + 1, r.joints[up]
        print(f"{'  ' * depth}{name}  at {r.bind[name][:3, 3].round(2)}")
    for name, (seconds, _) in r.clips.items():
        print(f"clip {name}: {seconds:.2f} s")


def cmd_sheet(args):
    m = Maker(args.rig, tfh.Disc(args.iso))
    print(m.about)
    names = [n for n in m.rig.clips if args.part in n]
    members, rows = [m.data], []
    for n in names:
        data, length = m.clip(n, False, 1)
        members.append(data)
        rows.append((f"{n} {length}", len(members) - 1, length))
    draw(members, rows, m.spec["height"], args.out, 4, 4)


def cmd_make(args):
    m = Maker(args.rig, tfh.Disc(args.iso))
    print(m.about)
    members, made = m.pack()
    print("loaded", *tfh_mesh.memory(m.module), "bytes; animations", sum(map(len, members[1:])), "bytes")
    with open(os.path.join(m.folder, m.spec["out"]), "wb") as f:
        f.write(compress(mods.join(members)))
    if args.preview:
        draw(members, [("rest", 0, 0)] + [(k, *v) for k, v in made.items()], m.spec["height"], args.preview, 6, 2)


def last_disc():
    try:
        with open(os.path.join(HERE, "..", "mods", "playtest.json")) as f:
            return json.load(f)["iso"]
    except (OSError, KeyError):
        return allbin.DEFAULT_ISO


DISC = last_disc()


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", default=DISC, help="disc image; left out, the one tools/playtest.py used last")
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("show")
    p.add_argument("model")
    p = sub.add_parser("sheet")
    p.add_argument("rig")
    p.add_argument("out")
    p.add_argument("part", nargs="?", default="")
    p = sub.add_parser("make")
    p.add_argument("rig")
    p.add_argument("--preview")
    args = ap.parse_args()
    {"show": cmd_show, "sheet": cmd_sheet, "make": cmd_make}[args.cmd](args)


if __name__ == "__main__":
    main()
