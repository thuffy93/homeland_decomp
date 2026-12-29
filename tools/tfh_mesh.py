"""Builds the vertex arrays, skinning groups and display lists of a TFH polygon
mesh (tools/tfh.py) from triangles, and palettized textures from pictures."""

import struct

import numpy as np

MAX_MATRICES = 10  # the position matrices a primitive can load


def strips(tris):
    """Joins triangles (tuples of vertices) into strips, keeping their winding."""
    edges = {}
    for t, (a, b, c) in enumerate(tris):
        for e in ((a, b), (b, c), (c, a)):
            edges.setdefault(e, []).append(t)
    left = set(range(len(tris)))

    def run(start):
        best = None
        for r in range(3):
            t = tris[start]
            s = [t[r], t[(r + 1) % 3], t[(r + 2) % 3]]
            used = {start}
            while True:
                # The next triangle shares the last edge, reversed when it is seen from the other side.
                e = (s[-1], s[-2]) if len(s) % 2 == 1 else (s[-2], s[-1])
                nxt = next((k for k in edges.get(e, ()) if k in left and k not in used), None)
                if nxt is None:
                    break
                used.add(nxt)
                s.append(next(v for v in tris[nxt] if v not in e))
            if best is None or len(s) > len(best[0]):
                best = (s, used)
        return best

    out = []
    while left:
        s, used = run(min(left))
        left -= used
        out.append(s)
    return out


def index(table, key):
    return table.setdefault(key, len(table))


def fill(mesh, tris):
    """Replaces a polygon node's geometry.

    tris: (material, corners) with three corners (position, normal, uv, weights),
    weights being a sorted tuple of (joint, weight); wound clockwise.
    """
    pos, nrm, uvs, groups = {}, {}, {}, {}
    parts = []  # (material, groups, triangles)
    for mat, corners in tris:
        t = tuple((index(groups, w), index(pos, p), index(nrm, n), index(uvs, u)) for p, n, u, w in corners)
        need = {v[0] for v in t}
        room = [q for q in parts if q[0] == mat and len(q[1] | need) <= MAX_MATRICES]
        if room:
            q = min(room, key=lambda q: len(q[1] | need) - len(q[1]))
            q[1].update(need)
            q[2].append(t)
        else:
            parts.append((mat, need, [t]))

    def ix(table, i):
        return struct.pack(">B" if len(table) < 256 else ">H", i)

    prims = []
    for mat, need, faces in sorted(parts, key=lambda q: q[0]):
        slot = {g: i for i, g in enumerate(sorted(need))}
        vert = {}

        def pack(v):
            if v not in vert:
                vert[v] = bytes([slot[v[0]] * 3]) + ix(pos, v[1]) + ix(nrm, v[2]) + ix(uvs, v[3])
            return vert[v]

        dl = bytearray()
        loose = []
        for s in strips(faces):
            if len(s) == 3:
                loose += s
            else:
                dl += struct.pack(">BH", 0x98, len(s)) + b"".join(map(pack, s))
        if loose:
            dl += struct.pack(">BH", 0x90, len(loose)) + b"".join(map(pack, loose))
        dl += bytes(-len(dl) % 32)
        prims.append({"material": mat, "hasNormals": 1, "nTex": 1, "nCol": 0, "nMtx": len(slot), "size": len(dl),
                      "copy": 0, "mtx": [{"group": g} for g in slot], "dl": bytes(dl)})

    def floats(table, n):
        return np.array(list(table), dtype=">f4").reshape(-1, n).tobytes()

    mesh.update(nPos=len(pos), nNrm=len(nrm), nTex=len(uvs), nCol=0, nMorphs=0, nGroups=len(groups),
                nPrims=len(prims), pos=floats(pos, 3), nrm=floats(nrm, 3), tex=floats(uvs, 2), col=b"", morphs=b"",
                groups=[{"n": len(w), "entries": [{"e": e} for e in w]} for w in groups], prims=prims)


def set_texture(node, pictures, colors=256):
    """Puts same-sized RGB pictures into a texture node as 8-bit palettized images."""
    from PIL import Image
    h, w = pictures[0].shape[:2]
    if w % 8 or h % 4:
        raise ValueError("a palettized picture's sides must be multiples of 8 and 4")
    sheet = Image.fromarray(np.concatenate(pictures).astype(np.uint8)).quantize(colors, dither=Image.Dither.NONE)
    pal = np.array(sheet.getpalette()[:colors * 3] + [0] * (colors * 3))[:colors * 3].reshape(-1, 3)
    idx = np.array(sheet).reshape(len(pictures), h, w)
    images = b"".join(i.reshape(h // 4, 4, w // 8, 8).transpose(0, 2, 1, 3).tobytes() for i in idx)
    r, g, b = (pal[:, k].astype(int) for k in range(3))
    node.update(width=w, height=h, format=9, nImages=len(pictures), imageSize=w * h, images=images, nPalettes=1,
                tlutFormat=1, nColors=colors, palettes=((r >> 3) << 11 | (g >> 2) << 5 | b >> 3).astype(">u2").tobytes())
    if node["imageSize"] % 32:
        raise ValueError("an image must fill whole 32-byte blocks")


def memory(module):
    """(bytes the loaded module takes, bytes of one instance's skinning matrices, at most)."""
    lo, hi = 0x14 + 4 * len(module["nodes"]), 0
    up = lambda n: (n + 31) & ~31  # noqa: E731
    mats = 0
    size = {0: 0x54, 1: 0xB4, 2: 0x20, 10: 0x58, 11: 0x48, 13: 0x4C}
    for n in module["nodes"]:
        t = n["type"]
        lo += size[t]
        if t < 2:
            lo += 12 * (n["nChildren"] + n["nConstraints"])
        elif t == 10:
            lo += 12 * (n["nMaterials"] + n["nJoints"]) + sum(8 + 8 * g["n"] for g in n["groups"])
            lo += sum(0x1C + 0x6C + (p["nMtx"] * 2 + 3 & ~3) for p in n["prims"])
            hi += up(len(n["pos"])) + up(len(n["nrm"])) + up(len(n["tex"])) + sum(p["size"] for p in n["prims"])
            mats += up(n["nGroups"] * 96)
        elif t == 11:
            lo += len(n["ambient"]) + 0x30 * len(n["slots"])
        elif t == 13:
            hi += len(n["images"]) + n["nPalettes"] * up(n["nColors"] * 2)
    return up(lo) + hi, mats
