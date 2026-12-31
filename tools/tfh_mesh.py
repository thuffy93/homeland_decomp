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


def fill(mesh, tris, uv_sets=1, colors=False, rigid=False):
    """Replaces a polygon node's geometry.

    tris: (material, corners) with three corners (position, normal, uv, weights),
    weights being a sorted tuple of (joint, weight); wound clockwise. With colors,
    a corner has a fifth part, its (r, g, b, a). The UVs are repeated uv_sets times,
    for materials with several textures. A rigid mesh follows its transform node and has
    no joints; the weights don't matter then.
    """
    pos, nrm, uvs, groups, cols = {}, {}, {}, {}, {}
    parts = []  # (material, groups, triangles)
    for mat, corners in tris:
        t = tuple((index(groups, w), index(pos, p), index(nrm, n), index(uvs, u),
                   index(cols, c[0]) if colors else 0) for p, n, u, w, *c in corners)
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
                vert[v] = ((b"" if rigid else bytes([slot[v[0]] * 3])) + ix(pos, v[1]) + ix(nrm, v[2])
                           + (ix(cols, v[4]) if colors else b"") + ix(uvs, v[3]) * uv_sets)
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
        if rigid:
            slot = {}
        prims.append({"material": mat, "hasNormals": 1, "nTex": uv_sets, "nCol": int(colors),
                      "nMtx": len(slot), "size": len(dl), "copy": 0, "mtx": [{"group": g} for g in slot], "dl": bytes(dl)})

    def floats(table, n):
        return np.array(list(table), dtype=">f4").reshape(-1, n).tobytes()

    if rigid:
        groups = {}
    mesh.update(nPos=len(pos), nNrm=len(nrm), nTex=len(uvs), nCol=len(cols), nMorphs=0, nGroups=len(groups),
                nPrims=len(prims), pos=floats(pos, 3), nrm=floats(nrm, 3), tex=floats(uvs, 2),
                col=b"".join(bytes(c) for c in cols), morphs=b"",
                groups=[{"n": len(w), "entries": [{"e": e} for e in w]} for w in groups], prims=prims)


def set_texture(node, pictures, colors=256):
    """Puts same-sized RGB or RGBA pictures into a texture node as palettized images, 4-bit ones for up to 16 colors."""
    from PIL import Image
    h, w = pictures[0].shape[:2]
    if w % 8 or h % 4:
        raise ValueError("a palettized picture's sides must be multiples of 8 and 4")
    sheet = np.concatenate(pictures).astype(np.uint8)
    alpha = sheet[..., 3] if sheet.shape[2] == 4 and sheet[..., 3].min() < 250 else None
    soft = alpha is not None and ((alpha > 16) & (alpha < 239)).any()
    flat, back = np.unique(sheet.reshape(-1, sheet.shape[2]), axis=0, return_inverse=True)
    if soft and len(flat) <= colors:  # few enough to keep them all
        im = Image.fromarray(back.reshape(sheet.shape[:2]).astype(np.uint8), "P")
        im.putpalette(flat.tobytes(), "RGBA")
    elif soft:
        im = Image.fromarray(sheet).quantize(colors, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE)
    else:
        # A cutout's hole is the last color.
        im = Image.fromarray(sheet[..., :3]).quantize(colors - (alpha is not None), dither=Image.Dither.NONE)
    pal = np.array(im.getpalette("RGBA"), int).reshape(-1, 4)[:colors]
    pal = np.vstack([pal, np.tile([0, 0, 0, 255], (colors - len(pal), 1))]).astype(int)
    idx = np.array(im)
    if alpha is not None and not soft:
        pal[-1] = 0
        idx[alpha < 128] = colors - 1
    small = colors <= 16 and h % 8 == 0  # the 4-bit format has blocks of 8 by 8
    rows = 8 if small else 4
    images = b"".join(i.reshape(h // rows, rows, w // 8, 8).transpose(0, 2, 1, 3).tobytes()
                      for i in idx.reshape(len(pictures), h, w))
    if small:
        two = np.frombuffer(images, np.uint8).reshape(-1, 2)
        images = (two[:, 0] << 4 | two[:, 1]).astype(np.uint8).tobytes()
    r, g, b, a = pal.T
    gray = soft and (r == g).all() and (g == b).all()
    if gray:  # the only palette with more than 8 degrees of opacity
        words = a << 8 | r
    elif alpha is None:
        words = (r >> 3) << 11 | (g >> 2) << 5 | b >> 3
    else:
        words = np.where(a >= 239, 0x8000 | (r >> 3) << 10 | (g >> 3) << 5 | b >> 3,
                         (a >> 5) << 12 | (r >> 4) << 8 | (g >> 4) << 4 | b >> 4)
    node.update(width=w, height=h, format=8 if small else 9, nImages=len(pictures),
                imageSize=len(images) // len(pictures), images=images, nPalettes=1,
                tlutFormat=0 if gray else 1 if alpha is None else 2, nColors=colors, palettes=words.astype(">u2").tobytes())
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
        lo += size.get(t, 0)  # a new mesh or texture doesn't change the others
        if t < 2:
            lo += 12 * (n["nChildren"] + n["nConstraints"])
        elif t == 10:
            lo += 12 * (n["nMaterials"] + n["nJoints"]) + sum(8 + 8 * g["n"] for g in n["groups"])
            lo += sum(0x1C + 0x6C + (p["nMtx"] * 2 + 3 & ~3) for p in n["prims"])
            hi += up(len(n["pos"])) + up(len(n["nrm"])) + up(len(n["tex"])) + up(len(n["col"]))
            hi += len(n["morphs"]) + sum(p["size"] for p in n["prims"])
            mats += up(n["nGroups"] * 96)
        elif t == 11:
            lo += len(n["ambient"]) + 0x30 * len(n["slots"])
        elif t == 13:
            hi += len(n["images"]) + n["nPalettes"] * up(n["nColors"] * 2)
    return up(lo) + hi, mats
