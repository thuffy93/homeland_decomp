#!/usr/bin/env python3
"""Exports creature models to glTF (for Blender) and puts glTF models back on their skeletons.

    tools/tfh_gltf.py [--iso ISO] export ENTRY|0xMODULE OUT.glb
    tools/tfh_gltf.py [--iso ISO] pictures ENTRY|0xMODULE MATERIAL OUT.png

The export holds the skeleton, the skinned mesh, its textures and every animation
of the creature's pack. Nodes are named joint_N and node_N, materials material_K;
those names are how an import finds them again, so keep them. The time unit of the
animations is taken to be 1/30 s, which only affects their speed in the viewer.

fill_from_glb() replaces a model's mesh and textures. The skeleton and the
animations stay the game's own. Each mesh of the glTF file is attached by

  - its skin, if it has one (up to 4 joints a vertex, weights in tenths);
  - else the joint_N it is a child of, which it then follows rigidly;
  - else the weights of the original's nearest vertices.

A material named material_K takes the place of the original's material K. Its
texture node is left alone when the picture is still the original's, so that a
face keeps all its expressions. Other materials take the slots that are left.
"pictures" writes all the pictures of a material, one below the other; an edited
sheet can be given to fill_from_glb() to replace a face's expressions.
"""

import argparse
import io
import json
import math
import os
import re
import struct
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import allbin  # noqa: E402
import tfh  # noqa: E402
import tfh_mesh  # noqa: E402

FPS = 30
POLYGON, MATERIAL, TEXTURE = 10, 11, 13


# ---- the game's side

def picture(node, image=0, palette=0):
    """An image of a palettized or RGBA8 texture node, as height x width x 4."""
    w, h, f = node["width"], node["height"], node["format"]
    d = np.frombuffer(node["images"], np.uint8)[image * node["imageSize"]:(image + 1) * node["imageSize"]]
    if f in (8, 9):
        bw, bh = (8, 8) if f == 8 else (8, 4)
        W, H = -(-w // bw) * bw, -(-h // bh) * bh
        if f == 8:
            d = np.stack([d >> 4, d & 15], 1).reshape(-1)
        a = d[:W * H].reshape(H // bh, W // bw, bh, bw).transpose(0, 2, 1, 3).reshape(H, W)[:h, :w]
        n = node["nColors"]
        c = np.frombuffer(node["palettes"], ">u2")[palette * n:(palette + 1) * n].astype(int)
        if node["tlutFormat"] == 1:
            pal = np.stack([(c >> 11) * 255 // 31, (c >> 5 & 63) * 255 // 63, (c & 31) * 255 // 31, c * 0 + 255], 1)
        elif node["tlutFormat"] == 2:
            opaque = (c & 0x8000) > 0
            pal = np.stack([np.where(opaque, (c >> s5 & 31) * 255 // 31, (c >> s4 & 15) * 17)
                            for s5, s4 in ((10, 8), (5, 4), (0, 0))]
                           + [np.where(opaque, 255, (c >> 12 & 7) * 255 // 7)], 1)
        else:
            pal = np.stack([c & 255] * 3 + [c >> 8], 1)
        return np.vstack([pal, np.zeros((256, 4), int)])[a].astype(np.uint8)
    if f == 6:
        W, H = -(-w // 4) * 4, -(-h // 4) * 4
        a = d[:W * H * 4].reshape(H // 4, W // 4, 2, 4, 4, 2)
        ar, gb = (a[:, :, k].transpose(0, 2, 1, 3, 4).reshape(H, W, 2) for k in (0, 1))
        return np.stack([ar[..., 1], gb[..., 0], gb[..., 1], ar[..., 0]], -1)[:h, :w]
    raise SystemExit(f"texture format {f} is not supported")


def triangles(mesh):
    """(primitive, its vertices as a structured array with fields m p n t0.., corner indices) of each draw."""
    ix = lambda count: "u1" if count < 256 else ">u2"  # noqa: E731
    for p in mesh["prims"]:
        f = ([("m", "u1")] if p["nMtx"] else []) + [("p", ix(mesh["nPos"]))]
        f += [("n", ix(mesh["nNrm"]))] if p["hasNormals"] else []
        f += [(f"c{i}", ix(mesh["nCol"])) for i in range(p["nCol"])]
        f += [(f"t{i}", ix(mesh["nTex"])) for i in range(p["nTex"])]
        dt, d, q = np.dtype(f), p["dl"], 0
        while q < len(d) and d[q]:
            n = struct.unpack_from(">H", d, q + 1)[0]
            v = np.frombuffer(d, dt, n, q + 3)
            q += 3 + n * dt.itemsize
            if d[q - 3 - n * dt.itemsize] & 0xF8 == 0x90:
                yield p, v, np.arange(n).reshape(-1, 3)
            else:
                yield p, v, np.array([(i, i + 1, i + 2) if i % 2 == 0 else (i + 1, i, i + 2) for i in range(n - 2)])


def rotation(a):
    (sx, sy, sz), (cx, cy, cz) = map(math.sin, a), map(math.cos, a)
    return np.array([[cy * cz, cz * sx * sy - cx * sz, cz * cx * sy + sx * sz],
                     [cy * sz, sz * sx * sy + cx * cz, sz * cx * sy - sx * cz], [-sy, sx * cy, cx * cy]])


def local_rotation(node):
    r = rotation(node["rot"])
    return rotation(node["jointAngles"]) @ r if node["type"] == 1 else r


def worlds(nodes):
    """World matrix of each transform node."""
    parent = {r["ref"][1]: i for i, n in enumerate(nodes) if n["type"] < 2 for r in n["children"]}
    done = {}

    def world(i):
        if i not in done:
            m = np.eye(4)
            m[:3, :3] = local_rotation(nodes[i]) * nodes[i]["scale"]
            m[:3, 3] = nodes[i]["pos"]
            done[i] = world(parent[i]) @ m if i in parent else m
        return done[i]
    return {i: world(i) for i, n in enumerate(nodes) if n["type"] < 2}


def keys(curve):
    return [struct.unpack_from(">HfbbI", curve["keys"], 12 * i) for i in range(curve["nKeys"])]


def evaluate(curve, ks, time):
    """As TFHFCurve::Evaluate; time in the unit the game uses (keys hold tenths of it)."""
    if len(ks) == 1 or time <= ks[0][0] / 10:
        return ks[0][1]
    if time >= ks[-1][0] / 10:
        return ks[-1][1]
    i = next(i for i, k in enumerate(ks) if k[0] / 10 > time) - 1
    (f0, v0, _, out, kind), (f1, v1, into, _, _) = ks[i], ks[i + 1]
    dt, x = (f1 - f0) / 10, time - f0 / 10
    if kind == 0:
        return v0
    if kind == 1:
        return v0 + (v1 - v0) * x / dt
    m0, m1 = (dt * math.tan(a / curve["angleScale"]) for a in (out, into))
    dv, u = v1 - v0, x / dt
    return v0 + u * (m0 + u * (3 * dv - 2 * m0 - m1 + u * (m0 + m1 - 2 * dv)))


def animation_of(member):
    """The curves of an animation module as (curve, keys), and its length."""
    curves = [(c, keys(c)) for n in tfh.parse(member)["nodes"] if n["type"] == 14 for c in n["curves"] if c["nKeys"]]
    return curves, max((k[-1][0] / 10 for _, k in curves), default=0)


def pose(nodes, curves, time):
    """Applies an animation's transform and picture curves to a model's nodes."""
    for c, ks in curves:
        i, t = c["ref"][1], c["type"]
        if t < 9:
            field = ("pos", "rot", "scale")[t // 3]
            v = list(nodes[i][field])
            v[t % 3] = evaluate(c, ks, time)
            nodes[i][field] = tuple(v)
        elif t == 16 and nodes[i]["type"] == MATERIAL:
            nodes[i]["slots"][c["index"]]["image"] = int(evaluate(c, ks, time))


def skin(mesh):
    """(positions, weights by joint-list index) of a skinned mesh's vertices."""
    pos = np.frombuffer(mesh["pos"], ">f4").reshape(-1, 3).astype(float)
    weights = np.zeros((len(pos), mesh["nJoints"]))
    for p, v, _ in triangles(mesh):
        for m, at in zip(v["m"], v["p"]):
            weights[at] = 0
            for e in mesh["groups"][p["mtx"][m // 3]["group"]]["entries"]:
                weights[at, e["e"][0]] = e["e"][1]
    return pos, weights


def skinned_mesh(nodes):
    """Index of the model's skinned mesh."""
    found = [i for i, n in enumerate(nodes) if n["type"] == POLYGON and n["nGroups"]]
    if len(found) != 1:
        raise SystemExit(f"the model has {len(found)} skinned meshes; only one is supported")
    return found[0]


def pack_of(disc, name):
    """(module id, members, entries) of a creature pack, by entry number or 0xMODULE id."""
    if name.lower().startswith("0x"):
        entries = [e for e, m in tfh.find(disc, int(name, 16)) if m == 0]
        if not entries:
            raise SystemExit(f"no module {name}")
        if len({disc.entry(e) for e in entries}) != 1:
            raise SystemExit(f"module {name} is in different packs: {entries}")
    else:
        entries = [int(name)]
    members = disc.members(entries[0])
    return struct.unpack(">I", members[0][:4])[0], members, entries


# ---- writing glTF

class Glb:
    TYPES = {1: "SCALAR", 2: "VEC2", 3: "VEC3", 4: "VEC4", 16: "MAT4"}
    CODES = {"f4": 5126, "u1": 5121, "u2": 5123, "u4": 5125}

    def __init__(self):
        self.bin = bytearray()
        self.j = {"asset": {"version": "2.0", "generator": "homeland tools/tfh_gltf.py"}, "scene": 0,
                  "scenes": [{"nodes": []}], "nodes": [], "meshes": [], "materials": [], "textures": [],
                  "images": [], "samplers": [{}], "skins": [], "animations": [], "accessors": [], "bufferViews": []}

    def add(self, kind, value):
        self.j[kind].append(value)
        return len(self.j[kind]) - 1

    def view(self, data):
        self.bin += bytes(-len(self.bin) % 4)
        at = len(self.bin)
        self.bin += data
        return self.add("bufferViews", {"buffer": 0, "byteOffset": at, "byteLength": len(data)})

    def array(self, a, code="f4"):
        a = np.asarray(a, dtype="<" + code)
        a = a.reshape(len(a), -1)
        x = {"bufferView": self.view(a.tobytes()), "componentType": self.CODES[code], "count": len(a),
             "type": self.TYPES[a.shape[1]]}
        if a.shape[1] in (1, 3):
            x.update(min=a.min(0).tolist(), max=a.max(0).tolist())
        return self.add("accessors", x)

    def material(self, name, rgba):
        out = io.BytesIO()
        Image.fromarray(np.asarray(rgba, np.uint8)).save(out, "PNG")
        img = self.add("images", {"name": name, "mimeType": "image/png", "bufferView": self.view(out.getvalue())})
        tex = self.add("textures", {"sampler": 0, "source": img})
        return self.add("materials", {"name": name, "doubleSided": True, "pbrMetallicRoughness": {
            "baseColorTexture": {"index": tex}, "metallicFactor": 0, "roughnessFactor": 1}})

    def primitive(self, material, pos, nrm, uv, faces, joints=None, weights=None):
        a = {"POSITION": self.array(pos), "NORMAL": self.array(nrm), "TEXCOORD_0": self.array(uv)}
        if joints is not None:
            a.update(JOINTS_0=self.array(joints, "u1"), WEIGHTS_0=self.array(weights))
        return {"attributes": a, "indices": self.array(np.asarray(faces).reshape(-1), "u4"), "material": material}

    def save(self, path):
        j = {k: v for k, v in self.j.items() if v != []}
        j["buffers"] = [{"byteLength": len(self.bin)}]
        head = json.dumps(j, separators=(",", ":")).encode()
        head += b" " * (-len(head) % 4)
        body = bytes(self.bin) + bytes(-len(self.bin) % 4)
        with open(path, "wb") as f:
            f.write(struct.pack("<4sIIII", b"glTF", 2, 28 + len(head) + len(body), len(head), 0x4E4F534A))
            f.write(head + struct.pack("<II", len(body), 0x004E4942) + body)


def quaternion(m):
    k = np.array([[m[0, 0] - m[1, 1] - m[2, 2], 0, 0, 0],
                  [m[1, 0] + m[0, 1], m[1, 1] - m[0, 0] - m[2, 2], 0, 0],
                  [m[2, 0] + m[0, 2], m[2, 1] + m[1, 2], m[2, 2] - m[0, 0] - m[1, 1], 0],
                  [m[2, 1] - m[1, 2], m[0, 2] - m[2, 0], m[1, 0] - m[0, 1], np.trace(m)]])
    return np.linalg.eigh(k, "L")[1][:, -1]


def add_skeleton(g, nodes):
    """Adds the transform nodes and the mesh's skin; returns the skin. Node i of the module is node ids[i]."""
    ids = {i: k for k, i in enumerate(i for i, n in enumerate(nodes) if n["type"] < 2)}
    children = set()
    for i in ids:
        n = nodes[i]
        x = {"name": ("joint_" if n["type"] == 1 else "node_") + str(i), "translation": list(n["pos"]),
             "rotation": quaternion(local_rotation(n)).tolist(), "scale": list(n["scale"])}
        kids = [ids[r["ref"][1]] for r in n["children"]]
        if kids:
            x["children"] = kids
            children.update(kids)
        g.add("nodes", x)
    g.j["scenes"][0]["nodes"] += [k for k in ids.values() if k not in children]
    mesh = nodes[skinned_mesh(nodes)]
    js = [r["ref"][1] for r in mesh["joints"]]
    inv = [np.vstack([np.reshape(nodes[i]["invBind"], (3, 4)), [0, 0, 0, 1]]).T for i in js]
    return ids, g.add("skins", {"joints": [ids[i] for i in js], "inverseBindMatrices": g.array(inv)})


def export(members, path):
    nodes = tfh.parse(members[0])["nodes"]
    g = Glb()
    ids, skin_id = add_skeleton(g, nodes)
    mesh = nodes[skinned_mesh(nodes)]
    pos, nrm, tex = (np.frombuffer(mesh[k], ">f4").reshape(-1, n) for k, n in (("pos", 3), ("nrm", 3), ("tex", 2)))
    parts = {}
    for p, v, faces in triangles(mesh):
        verts, out = parts.setdefault(p["material"], ({}, []))
        c = [verts.setdefault((int(x["p"]), int(x["n"]), int(x["t0"]), p["mtx"][x["m"] // 3]["group"]), len(verts))
             for x in v]
        out += [(c[a], c[d], c[b]) for a, b, d in faces if len({c[a], c[b], c[d]}) == 3]  # glTF is counterclockwise
    prims = []
    for k, (verts, faces) in sorted(parts.items()):
        slot = nodes[mesh["materials"][k]["ref"][1]]["slots"][0]
        P, N, T, G = np.array(list(verts)).T
        joints, weights = np.zeros((len(P), 4), int), np.zeros((len(P), 4))
        for i, q in enumerate(G):
            e = sorted((x["e"] for x in mesh["groups"][q]["entries"]), key=lambda x: -x[1])[:4]
            for s, (a, b) in enumerate(e):
                joints[i, s], weights[i, s] = a, b
        x = slot["xform"]
        mat = g.material(f"material_{k}", picture(nodes[slot["ref"][1]], slot["image"]))
        prims.append(g.primitive(mat, pos[P], nrm[N], tex[T] * x[:2] + x[2:4], faces, joints,
                                 weights / weights.sum(1)[:, None]))
    g.j["scenes"][0]["nodes"].append(g.add("nodes", {
        "name": "mesh", "skin": skin_id, "mesh": g.add("meshes", {"name": "mesh", "primitives": prims})}))

    for a, member in enumerate(members[1:], 1):
        curves, length = animation_of(member)
        frames = np.arange(int(length) + 1)
        moved = {}
        for c, ks in curves:
            if c["type"] < 9 and len(ks) > 1:
                moved.setdefault(c["ref"][1], set()).add(c["type"] // 3)
        values = {(i, f): [] for i in moved for f in range(3)}
        for t in frames:
            now = [dict(n) if n["type"] < 2 else n for n in nodes]
            pose(now, [c for c in curves if c[0]["type"] < 9], float(t))
            for i in moved:
                q = quaternion(local_rotation(now[i]))
                old = values[i, 1]
                values[i, 0].append(now[i]["pos"])
                old.append(-q if old and q @ old[-1] < 0 else q)
                values[i, 2].append(now[i]["scale"])
        if not moved or len(frames) < 2:
            continue
        x = {"name": f"animation_{a}", "samplers": [], "channels": []}
        time = g.array(frames / FPS)
        # Every part of a moved node is written: a key may differ from the rest pose without changing.
        for (i, f), v in values.items():
            x["samplers"].append({"input": time, "output": g.array(v)})
            x["channels"].append({"sampler": len(x["samplers"]) - 1, "target": {
                "node": ids[i], "path": ("translation", "rotation", "scale")[f]}})
        g.add("animations", x)
    g.save(path)
    return len(g.j["animations"]), sum(len(f) for _, f in parts.values())


# ---- reading glTF

class Gltf:
    def __init__(self, path):
        d = open(path, "rb").read()
        if d[:4] != b"glTF":
            raise SystemExit(f"{path}: not a .glb file (export as glTF Binary)")
        n = struct.unpack_from("<I", d, 12)[0]
        self.j = json.loads(d[20:20 + n])
        self.bin = d[28 + n:]
        self.nodes = self.j.get("nodes", [])
        self.parent = {c: i for i, x in enumerate(self.nodes) for c in x.get("children", [])}
        if self.j.get("extensionsRequired"):
            raise SystemExit(f"{path}: needs glTF extensions {self.j['extensionsRequired']}; export without them")

    def bytes_of(self, view):
        v = self.j["bufferViews"][view]
        at = v.get("byteOffset", 0)
        return self.bin[at:at + v["byteLength"]], v.get("byteStride")

    def array(self, i):
        a = self.j["accessors"][i]
        code = {v: k for k, v in Glb.CODES.items()}.get(a["componentType"])
        width = {v: k for k, v in Glb.TYPES.items()}.get(a["type"])
        if not code or not width or "bufferView" not in a:
            raise SystemExit("unsupported glTF accessor")
        d, stride = self.bytes_of(a["bufferView"])
        size = width * int(code[1])
        out = np.ndarray((a["count"], width), "<" + code, d, a.get("byteOffset", 0),
                         (stride or size, int(code[1]))).astype(float)
        return out / {"u1": 255, "u2": 65535}[code] if a.get("normalized") else out

    def world(self, i):
        x = self.nodes[i]
        if "matrix" in x:
            m = np.reshape(x["matrix"], (4, 4)).T
        else:
            m = np.eye(4)
            a, b, c, w = x.get("rotation", (0, 0, 0, 1))
            m[:3, :3] = np.array([[1 - 2 * (b * b + c * c), 2 * (a * b - c * w), 2 * (a * c + b * w)],
                                  [2 * (a * b + c * w), 1 - 2 * (a * a + c * c), 2 * (b * c - a * w)],
                                  [2 * (a * c - b * w), 2 * (b * c + a * w), 1 - 2 * (a * a + b * b)]])
            m[:3, :3] *= x.get("scale", (1, 1, 1))
            m[:3, 3] = x.get("translation", (0, 0, 0))
        return self.world(self.parent[i]) @ m if i in self.parent else m

    def joint(self, i):
        """The N of the nearest joint_N at or above node i."""
        while i is not None:
            m = re.match(r"joint_(\d+)$", self.nodes[i].get("name", ""))
            if m:
                return int(m[1])
            i = self.parent.get(i)

    def picture(self, material):
        """A material's color as an RGB picture."""
        m = self.j["materials"][material].get("pbrMetallicRoughness", {})
        # The factor is linear light, the picture is not.
        c = np.array(m.get("baseColorFactor", (1, 1, 1, 1))[:3], float)
        c = np.where(c <= 0.0031308, c * 12.92, 1.055 * np.maximum(c, 1e-9) ** (1 / 2.4) - 0.055)
        if "baseColorTexture" not in m:
            return np.tile(np.round(c * 255), (8, 8, 1)).astype(np.uint8)
        img = self.j["images"][self.j["textures"][m["baseColorTexture"]["index"]]["source"]]
        if "bufferView" not in img:
            raise SystemExit("the glTF file's pictures must be inside it")
        im = Image.open(io.BytesIO(self.bytes_of(img["bufferView"])[0])).convert("RGB")
        w, h = (min(128, max(8, 2 ** round(math.log2(s)))) for s in im.size)
        if (w, h) != im.size:
            im = im.resize((w, h), Image.Resampling.LANCZOS)
        return np.round(np.array(im) * c).astype(np.uint8)


def tenths(weights, limit=4):
    """A row of weights as a sorted tuple of (joint, weight), in tenths, at most four."""
    w = weights.copy()
    w[np.argsort(w)[:-limit]] = 0
    n = w / w.sum() * 10
    f = np.floor(n + 1e-6)
    for i in np.argsort(f - n)[:int(round(10 - f.sum()))]:
        f[i] += 1
    return tuple((int(i), float(f[i] / 10)) for i in np.nonzero(f)[0])


def fill_from_glb(model, path, sheets=None):
    """Puts a glTF file's meshes and materials into a parsed model. Returns a line about the result.

    sheets: {material number: a PNG with all its pictures, one below the other}
    """
    g = Gltf(path)
    nodes = model["nodes"]
    mesh = nodes[skinned_mesh(nodes)]
    old_pos, old_weights = skin(mesh)
    joints = [r["ref"][1] for r in mesh["joints"]]

    def slot_of(joint):
        if joint not in range(len(nodes)) or nodes[joint]["type"] != 1:
            raise SystemExit(f"{path}: the model has no joint_{joint}")
        if joint not in joints:
            joints.append(joint)
            mesh["joints"].append({"ref": (tfh.LOCAL, joint)})
            mesh["nJoints"] += 1
        return joints.index(joint)

    # Which of the original's materials each glTF material becomes.
    used = sorted({p.get("material") for x in g.nodes if "mesh" in x for p in g.j["meshes"][x["mesh"]]["primitives"]},
                  key=lambda m: -1 if m is None else m)
    if None in used:
        raise SystemExit(f"{path}: a mesh has no material")
    slots = {}
    for m in used:
        k = re.match(r"material_(\d+)(\.\d+)?$", g.j["materials"][m].get("name", ""))
        if k and int(k[1]) < mesh["nMaterials"]:
            slots[m] = int(k[1])
    free = [k for k in range(mesh["nMaterials"]) if k not in slots.values()]
    for m in used:
        if m not in slots:
            if not free:
                raise SystemExit(f"{path}: more materials than the original's {mesh['nMaterials']}")
            slots[m] = free.pop(0)

    r = lambda v, d: tuple(round(float(x), d) + 0.0 for x in v)  # noqa: E731 (+ 0.0 turns -0 into 0)
    tris = []
    for i, x in enumerate(g.nodes):
        if "mesh" not in x:
            continue
        for p in g.j["meshes"][x["mesh"]]["primitives"]:
            a = p["attributes"]
            if p.get("mode", 4) != 4 or not {"NORMAL", "TEXCOORD_0"} <= set(a):
                raise SystemExit(f"{path}: {x.get('name')} must be triangles with normals and UVs")
            pos, nrm, uv = (g.array(a[k]) for k in ("POSITION", "NORMAL", "TEXCOORD_0"))
            if "skin" in x and "JOINTS_0" in a:
                s = g.j["skins"][x["skin"]]
                inv = g.array(s["inverseBindMatrices"]).reshape(-1, 4, 4).transpose(0, 2, 1)
                bones = np.array([g.world(k) @ m for k, m in zip(s["joints"], inv)])
                names = [g.joint(k) for k in s["joints"]]
                ji, w = g.array(a["JOINTS_0"]).astype(int), g.array(a["WEIGHTS_0"])
                m = (bones[ji] * (w / w.sum(1)[:, None])[..., None, None]).sum(1)
                table = np.zeros((len(pos), len(nodes)))
                for c in range(4):
                    for v in np.nonzero(w[:, c])[0]:
                        table[v, slot_of(names[ji[v, c]])] += w[v, c]
                groups = [tenths(row) for row in table]
            else:
                m = np.tile(g.world(i), (len(pos), 1, 1))
                groups = None
                if g.joint(i) is not None:
                    groups = [((slot_of(g.joint(i)), 1.0),)] * len(pos)
            pos = np.einsum("nij,nj->ni", m[:, :3, :3], pos) + m[:, :3, 3]
            nrm = np.einsum("nij,ni->nj", np.linalg.inv(m[:, :3, :3]), nrm)
            nrm /= np.linalg.norm(nrm, axis=1)[:, None] + 1e-9
            if groups is None:
                groups = []
                for q in pos:
                    d = np.linalg.norm(old_pos - q, axis=1)
                    near = np.argsort(d)[:4]
                    k = 1 / (d[near] + 0.03) ** 2
                    groups.append(tenths((old_weights[near] * k[:, None]).sum(0)))
            c = [(r(P, 5), r(N, 2), r(U, 4), w) for P, N, U, w in zip(pos, nrm, uv, groups)]
            faces = g.array(p["indices"]).astype(int).reshape(-1) if "indices" in p else np.arange(len(pos))
            mirrored = np.linalg.det(m[0, :3, :3]) < 0
            for f in faces.reshape(-1, 3):
                t = tuple(c[v] for v in (f if mirrored else f[::-1]))  # the game's are clockwise
                if len({v[0] for v in t}) == 3:
                    tris.append((slots[p["material"]], t))

    sheets = {int(k): v for k, v in (sheets or {}).items()}
    if not set(sheets) <= set(range(mesh["nMaterials"])):
        raise SystemExit(f"{path}: pictures for materials {sorted(sheets)}, but there are {mesh['nMaterials']}")
    written = {}
    for k in range(mesh["nMaterials"]):
        mat = nodes[mesh["materials"][k]["ref"][1]]
        if mat["type"] != MATERIAL or not mat["slots"]:
            raise SystemExit(f"material {k} is not a plain textured one; replacing it is not supported")
        s = mat["slots"][0]
        at = s["ref"][1]
        tex = nodes[at]
        source = next((m for m, v in slots.items() if v == k), None)
        if k in sheets:
            sheet = np.array(Image.open(sheets[k]).convert("RGB"))
            if sheet.shape[0] % tex["nImages"]:
                raise SystemExit(f"{sheets[k]}: must hold {tex['nImages']} pictures, one below the other")
            if at in written:
                raise SystemExit(f"materials share texture node {at}; give its pictures to the first of them")
            s["xform"] = (1.0, 1.0, 0.0, 0.0, 0.0)
            written[at] = sheet.tobytes()
            palettes = tex["nPalettes"]
            tfh_mesh.set_texture(tex, np.split(sheet, tex["nImages"]), 32)
            tex["palettes"] *= palettes
            tex["nPalettes"] = palettes
            continue
        if source is None:
            if tex["nImages"] == 1 and at not in written:  # unused: shrink it
                written[at] = None
                new = np.zeros((8, 8, 3))
            else:
                continue
        else:
            new = g.picture(source)
            s["xform"] = (1.0, 1.0, 0.0, 0.0, 0.0)
            if new.shape[:2] == (tex["height"], tex["width"]) and \
                    abs(new.astype(int) - picture(tex, s["image"])[..., :3]).max() <= 2:
                written[at] = b"original"
                continue
            if written.get(at) not in (None, new.tobytes()):
                raise SystemExit(f"materials share texture node {at}, but their new pictures differ")
            written[at] = new.tobytes()
        count, palettes = tex["nImages"], tex["nPalettes"]
        colors = 16 if len(np.unique(new.reshape(-1, 3), axis=0)) <= 16 else 256 if new.size > 3 * 2048 else 64
        # Animations and recolored variants choose pictures and palettes by number: keep the counts.
        tfh_mesh.set_texture(tex, [new] * count, colors)
        tex["palettes"] *= palettes
        tex["nPalettes"] = palettes
    tfh_mesh.fill(mesh, tris)
    return (f"{len(tris)} triangles, {mesh['nPos']} positions, {mesh['nGroups']} skinning groups, "
            f"{mesh['nPrims']} primitives")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", default=allbin.DEFAULT_ISO, help="disc image")
    sub = ap.add_subparsers(dest="cmd", required=True)
    x = sub.add_parser("export", help="write a creature's model and animations as .glb")
    x.add_argument("name", metavar="ENTRY|0xMODULE")
    x.add_argument("out")
    x = sub.add_parser("pictures", help="write all pictures of a material as one .png")
    x.add_argument("name", metavar="ENTRY|0xMODULE")
    x.add_argument("material", type=int)
    x.add_argument("out")
    args = ap.parse_args()
    ident, members, entries = pack_of(tfh.Disc(args.iso), args.name)
    if args.cmd == "pictures":
        nodes = tfh.parse(members[0])["nodes"]
        mesh = nodes[skinned_mesh(nodes)]
        tex = nodes[nodes[mesh["materials"][args.material]["ref"][1]]["slots"][0]["ref"][1]]
        Image.fromarray(np.concatenate([picture(tex, i) for i in range(tex["nImages"])])).save(args.out)
        print(f"{tex['nImages']} pictures of {tex['width']}x{tex['height']} -> {args.out}")
        return
    animations, count = export(members, args.out)
    print(f"module {ident:#x} (entries {entries}): {count} triangles, {animations} animations -> {args.out}")


if __name__ == "__main__":
    main()
