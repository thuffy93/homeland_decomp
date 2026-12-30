#!/usr/bin/env python3
"""Read and write Homeland's TFH modules: models, their textures and animations.

A module is what src/game/TFHModule.cpp loads: u32 id, u32 node count, then
that many nodes, each a u32 type and the fields its Load reads, unaligned and
big-endian. Modules are raw all.bin entries or members of the COMP sub-archives
(member 0 of a creature's pack is its model, the others its animations).

One walk per node type serves reading and writing, so whatever parses can be
written back byte for byte ("check" does that for the whole disc).

Usage:
  tools/tfh.py [--iso ISO] check [--jobs N]      parse and rewrite every module
  tools/tfh.py [--iso ISO] find MODULE_ID        where a module is stored
  tools/tfh.py [--iso ISO] info ENTRY[/MEMBER]   its nodes, one per line
"""

import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import allbin  # noqa: E402
from comp import decompress  # noqa: E402

TYPES = ["Transform", "Joint", "ConstraintAim", "ConstraintOrient", "ConstraintPoint", "ConstraintScale",
         "ConstraintChild", "Camera", "LightAmbient", "LightPoint", "Polygon", "MaterialStandard",
         "MaterialEx", "Texture", "Animation"]
NONE = 0xFFFFFFFF
LOCAL = NONE  # a reference (LOCAL, i) is node i of the same module


class FormatError(Exception):
    pass


class Reader:
    reading = True

    def __init__(self, data):
        self.d, self.p = data, 0

    def raw(self, n, key, size):
        if size < 0 or self.p + size > len(self.d):
            raise FormatError("past the end")
        n[key] = self.d[self.p:self.p + size]
        self.p += size

    def v(self, n, key, fmt):
        """One value, or a tuple of them."""
        st = struct.Struct(">" + fmt)
        if self.p + st.size > len(self.d):
            raise FormatError("past the end")
        t = st.unpack_from(self.d, self.p)
        self.p += st.size
        n[key] = t[0] if len(t) == 1 else t

    def many(self, n, key, count):
        if count > 100000:
            raise FormatError("count")
        n[key] = [{} for _ in range(count)]
        return n[key]


class Writer:
    reading = False

    def __init__(self):
        self.out = bytearray()

    def raw(self, n, key, size):
        if len(n[key]) != size:
            raise FormatError(f"{key}: {len(n[key])} bytes, not {size}")
        self.out += n[key]

    def v(self, n, key, fmt):
        x = n[key]
        self.out += struct.pack(">" + fmt, *(x if isinstance(x, (tuple, list)) else (x,)))

    def many(self, n, key, count):
        if len(n[key]) != count:
            raise FormatError(f"{key}: {len(n[key])} records, not {count}")
        return n[key]


def refs(s, n, key, count):
    for r in s.many(n, key, count):
        s.v(r, "ref", "II")


def transform(s, n):
    s.v(n, "id", "I")
    for k in ("pos", "rot", "scale"):
        s.v(n, k, "3f")
    s.v(n, "object", "II")
    s.v(n, "nChildren", "I")
    s.v(n, "nConstraints", "I")
    s.v(n, "layer", "I")
    s.v(n, "billboard", "I")
    refs(s, n, "children", n["nChildren"])
    refs(s, n, "constraints", n["nConstraints"])


def joint(s, n):
    s.v(n, "jointAngles", "3f")
    s.v(n, "invBind", "12f")
    transform(s, n)


def polygon(s, n):
    s.v(n, "id", "I")
    s.v(n, "cull", "B")
    for k in ("nMaterials", "nJoints", "nMorphs"):
        s.v(n, k, "B")
    for k in ("nPos", "nNrm", "nTex", "nCol", "nGroups", "nPrims"):
        s.v(n, k, "H")
    s.v(n, "deformable", "B")
    s.v(n, "radius", "f")
    refs(s, n, "materials", n["nMaterials"])
    refs(s, n, "joints", n["nJoints"])
    s.raw(n, "pos", n["nPos"] * 12)
    s.raw(n, "nrm", n["nNrm"] * 12)
    s.raw(n, "tex", n["nTex"] * 8)
    s.raw(n, "col", n["nCol"] * 4)
    s.raw(n, "morphs", n["nMorphs"] * (4 + 12 * (n["nPos"] + n["nNrm"])))
    groups = s.many(n, "groups", n["nGroups"])
    for g in groups:
        s.v(g, "n", "B")
    for g in groups:
        for e in s.many(g, "entries", g["n"]):
            s.v(e, "e", "Bf")  # joint (index into joints), weight
    for p in s.many(n, "prims", n["nPrims"]):
        for k in ("material", "hasNormals", "nTex", "nCol", "nMtx"):
            s.v(p, k, "B")
        s.v(p, "size", "I")
        s.v(p, "copy", "B")
        for m in s.many(p, "mtx", p["nMtx"]):
            s.v(m, "group", "H")
        s.raw(p, "dl", p["size"])


def tex_ref(s, n):
    s.v(n, "ref", "II")
    s.v(n, "image", "I")


def tex_xform(s, n):
    s.v(n, "coord", "B")
    s.v(n, "xform", "5f")  # tiling u v, offset u v, rotation


def material(s, n):
    s.v(n, "id", "I")
    s.v(n, "blend", "I")


def material_standard(s, n):
    material(s, n)
    for k in ("tev", "diffuse", "specular"):
        s.v(n, k, "4B")
    s.v(n, "specRange", "f")
    s.v(n, "env", "B")
    s.v(n, "nAmbient", "I")
    for k in ("nSlots", "hasLayerA", "hasLayerC", "lit", "vertexColor"):
        s.v(n, k, "B")
    s.raw(n, "ambient", n["nAmbient"] * 4)
    for t in s.many(n, "slots", n["nSlots"]):
        tex_ref(s, t)
        s.v(t, "mode", "I")
        tex_xform(s, t)
    for t in s.many(n, "layerA", 1 if n["hasLayerA"] else 0):
        tex_ref(s, t)
        tex_xform(s, t)
    for t in s.many(n, "envTex", 1 if n["env"] else 0):
        tex_ref(s, t)
    for t in s.many(n, "layerC", 1 if n["hasLayerC"] else 0):
        tex_ref(s, t)
        tex_xform(s, t)


def material_ex(s, n):
    material(s, n)
    for k in ("nChannels", "nStages", "nTex"):
        s.v(n, k, "I")
    s.v(n, "tev0", "4B")
    s.v(n, "tev1", "4B")
    for c in s.many(n, "channels", n["nChannels"]):
        s.v(c, "lighting", "I")
        s.v(c, "color", "4B")
        s.v(c, "nAmbient", "I")
        s.v(c, "sceneAmbient", "B")
        s.v(c, "matSrc", "I")
        s.v(c, "ambSrc", "I")
        s.v(c, "range", "f")
        s.raw(c, "ambient", c["nAmbient"] * 4)
    for b in s.many(n, "stages", n["nStages"]):
        s.raw(b, "stage", 0x4A)
    for t in s.many(n, "texs", n["nTex"]):
        tex_ref(s, t)
        s.v(t, "texGen", "I")
        s.v(t, "xform", "5f")


def texture(s, n):
    s.v(n, "id", "I")
    for k in ("wrapS", "wrapT", "minFilter", "magFilter"):
        s.v(n, k, "I")
    s.v(n, "lodBias", "f")
    s.v(n, "lod", "3B")  # edge lod, min, max
    s.v(n, "nPalettes", "I")
    s.v(n, "tlutFormat", "B")
    s.v(n, "nColors", "I")
    s.v(n, "width", "H")
    s.v(n, "height", "H")
    s.v(n, "format", "I")
    s.v(n, "nImages", "I")
    s.v(n, "imageSize", "I")
    s.raw(n, "images", n["nImages"] * n["imageSize"])
    s.raw(n, "palettes", n["nPalettes"] * n["nColors"] * 2)


def animation(s, n):
    s.v(n, "id", "I")
    s.v(n, "nCurves", "I")
    for c in s.many(n, "curves", n["nCurves"]):
        s.v(c, "type", "I")
        if c["type"] > 25:
            raise FormatError("curve type")
        if c["type"] >= 16:  # a texture or color curve: its channel
            s.v(c, "index", "I")
        s.v(c, "ref", "II")
        s.v(c, "nKeys", "I")
        s.v(c, "angleScale", "f")
        s.raw(c, "keys", c["nKeys"] * 12)  # u16 frame * 10, f32, s8, s8, u32


def fields(fmt_list):
    def walk(s, n):
        s.v(n, "id", "I")
        for key, fmt in fmt_list:
            s.v(n, key, fmt)
    return walk


TARGET = [("target", "II")]
WALK = [transform, joint, fields(TARGET + [("aim", "I"), ("up", "I")])] + [fields(TARGET)] * 4 + [
    fields([("near", "f"), ("far", "f"), ("fov", "f")]),
    fields([("color", "4B")]),
    fields([("color", "4B"), ("distFunc", "I"), ("refDistance", "f"), ("refBrightness", "f"), ("spotFunc", "I"),
            ("cutoff", "f")]),
    polygon, material_standard, material_ex, texture, animation]


def parse(data):
    """{"id", "nodes", "tail"} of a module (the tail is its zero padding)."""
    s = Reader(data)
    m = {}
    s.v(m, "id", "I")
    s.v(m, "count", "I")
    if not 0 < m["count"] < 5000:
        raise FormatError("node count")
    for n in s.many(m, "nodes", m["count"]):
        s.v(n, "type", "I")
        if n["type"] >= len(WALK):
            raise FormatError("node type")
        WALK[n["type"]](s, n)
    m["tail"] = data[s.p:]
    if len(m["tail"]) >= 32 or any(m["tail"]):
        raise FormatError("data after the last node")
    return m


def build(m):
    s = Writer()
    s.v(m, "id", "I")
    s.v({"count": len(m["nodes"])}, "count", "I")
    for n in m["nodes"]:
        s.v(n, "type", "I")
        WALK[n["type"]](s, n)
    return bytes(s.out) + m["tail"]


def split(payload):
    """The members of an unpacked COMP payload."""
    n = struct.unpack(">I", payload[:4])[0]
    off = struct.unpack(f">{n + 1}I", payload[4:8 + 4 * n])
    return [payload[off[i]:off[i + 1]] for i in range(n)]


def is_pack(d):
    """Whether an entry is a creature pack that isn't compressed, as the players' are."""
    n = struct.unpack(">I", d[:4])[0] if len(d) >= 12 else 0
    if not 2 <= n <= 64 or len(d) < 8 + 4 * n:
        return False
    off = struct.unpack(f">{n + 1}I", d[4:8 + 4 * n])
    return off[0] == 8 + 4 * n and all(a < b for a, b in zip(off, off[1:])) and off[-1] <= len(d)


class Disc:
    def __init__(self, iso):
        self.src = allbin.Source(iso=iso)
        self.offsets, _ = allbin.load_index(self.src)

    def entry(self, i):
        return self.src._read(self.src.allbin_off + self.offsets[i], self.offsets[i + 1] - self.offsets[i])

    def members(self, i):
        d = self.entry(i)
        kind = allbin.kind_of(d)
        return split(decompress(d)) if kind == "comp" else split(d) if is_pack(d) else [d] if kind == "bin" else []

    def module(self, name):
        e, _, m = name.partition("/")
        return parse(self.members(int(e))[int(m or 0)])


def _check(job):
    iso, first, step = job
    disc = Disc(iso)
    good = other = 0
    bad = []
    for i in range(first, allbin.ENTRY_COUNT, step):
        for j, d in enumerate(disc.members(i)):
            try:
                m = parse(d)
            except FormatError:
                other += 1
                continue
            if build(m) == d:
                good += 1
            else:
                bad.append((i, j))
    return good, other, bad


def cmd_check(args):
    from multiprocessing import Pool
    with Pool(args.jobs) as pool:
        res = pool.map(_check, [(args.iso, k, args.jobs) for k in range(args.jobs)])
    bad = sum((r[2] for r in res), [])
    print(f"{sum(r[0] for r in res)} modules rewritten byte for byte, {len(bad)} differ, "
          f"{sum(r[1] for r in res)} entries are something else")
    if bad:
        raise SystemExit(f"differ: {bad[:20]}")


def is_module(d):
    try:
        parse(d)
    except FormatError:
        return False
    return True


def find(disc, module_id):
    """(entry, member) of every copy of a module."""
    key = struct.pack(">I", module_id)
    out = []
    for i in range(allbin.ENTRY_COUNT):
        d = disc.entry(i)
        kind = allbin.kind_of(d)
        if kind == "bin" and d[:4] == key and is_module(d):
            out.append((i, 0))
        elif is_pack(d):
            out += [(i, j) for j, x in enumerate(split(d)) if x[:4] == key and is_module(x)]
        elif kind == "comp":
            # Only the head is needed for member 0, which is the model.
            if decompress_head(d, 0x800, key):
                out += [(i, j) for j, x in enumerate(split(decompress(d))) if x[:4] == key and is_module(x)]
    return out


def decompress_head(d, size, key):
    """Whether key is in the first bytes a COMP entry unpacks to."""
    out, acc, bits, pos = bytearray(), 0, 0, 8
    while len(out) < size and pos < len(d) + 4:
        while bits < 24:
            acc |= (d[pos] if pos < len(d) else 0) << bits
            pos += 1
            bits += 8
        if not acc & 1:
            out.append(acc >> 1 & 0xFF)
            acc >>= 9
            bits -= 9
            continue
        n = (acc >> 1 & 15) + 3
        if n == 18:
            break
        dist = acc >> 5 & 0x1FFF
        acc >>= 18
        bits -= 18
        for _ in range(n):
            k = len(out) - dist
            out.append(out[k] if k >= 0 else 0)
    return key in out


def cmd_find(args):
    for e, m in find(Disc(args.iso), int(args.module, 0)):
        print(f"{e}/{m}")


def cmd_info(args):
    m = Disc(args.iso).module(args.name)
    print(f"module {m['id']:#x}, {len(m['nodes'])} nodes")
    for i, n in enumerate(m["nodes"]):
        t = TYPES[n["type"]]
        extra = ""
        if t in ("Transform", "Joint"):
            extra = "pos (%.3f %.3f %.3f) rot (%.2f %.2f %.2f)" % (*n["pos"], *n["rot"])
            extra += f" layer {n['layer']}" + (f" billboard {n['billboard']}" if n["billboard"] else "")
            if n["object"] != (NONE, NONE):
                extra += f" object {n['object'][1]}"
            extra += "".join(f" {k} {[r['ref'][1] for r in n[k]]}" for k in ("children", "constraints") if n[k])
        elif t == "Polygon":
            extra = (f"{n['nPos']} positions, {n['nNrm']} normals, {n['nTex']} uvs, {n['nCol']} colors, "
                     f"{n['nGroups']} groups, {n['nPrims']} prims, cull {n['cull']}, radius {n['radius']:.3f}, "
                     f"materials {[r['ref'][1] for r in n['materials']]}, joints {[r['ref'][1] for r in n['joints']]}")
        elif t == "MaterialStandard":
            extra = (f"blend {n['blend']} tev {n['tev']} diffuse {n['diffuse']} specular {n['specular']} "
                     f"range {n['specRange']:.2f} env {n['env']} lit {n['lit']} vertexColor {n['vertexColor']} "
                     f"ambient {n['ambient'].hex()} slots {[(x['ref'][1], x['image'], x['mode'], x['coord']) for x in n['slots']]}")
        elif t == "Texture":
            extra = f"{n['width']}x{n['height']} format {n['format']} images {n['nImages']} palettes {n['nPalettes']}"
        elif t == "Animation":
            extra = f"{n['nCurves']} curves"
        elif "target" in n:
            extra = f"target {n['target'][1]}"
        print(f"{i:4} {t:16} {extra}")


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("--iso", default=allbin.DEFAULT_ISO, help="disc image")
    sub = p.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("check", help="parse and rewrite every module on the disc")
    c.add_argument("--jobs", type=int, default=min(6, os.cpu_count() or 1))
    f = sub.add_parser("find", help="where a module is stored")
    f.add_argument("module")
    i = sub.add_parser("info", help="list a module's nodes")
    i.add_argument("name", metavar="ENTRY[/MEMBER]")
    args = p.parse_args()
    {"check": cmd_check, "find": cmd_find, "info": cmd_info}[args.cmd](args)


if __name__ == "__main__":
    main()
