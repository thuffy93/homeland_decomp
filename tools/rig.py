#!/usr/bin/env python3
"""Builds a creature's skeleton, model module and animations from nothing (used by the mods' own scripts).

The game knows a creature's first twelve nodes by their number (AppearanceCCreature.cpp):

    0      the root, which it moves           1      a second one, unused here
    2 3 4  points at the head, chest, hips    5 6    the hands, left (+x) and right
    7 8    the shoulders, which turn towards a partner's hand when two walk hand in hand
    9 10   the eyes' materials (picture 1 is shut), 11 the one of a hidden plane every creature has

The rest is free. Here the root has the mover (for hops and turns of the whole body), which has the
first joint. The joints stand upright at rest, arms sideways, so an animation's angles are about the
world's axes: x to its left, y up, z forward; first about x, then y, then z.
"""

import math
import struct

import numpy as np

import tfh
import tfh_mesh

LINEAR, STEP = 1, 0
FIRST_JOINT = 12
FRAMES = 2  # a key every so many frames


def ref(i):
    return {"ref": (tfh.LOCAL, i)}


def transform(i, pos=(0, 0, 0), scale=1.0, shows=tfh.LOCAL):
    return {"type": 0, "id": i, "pos": tuple(map(float, pos)), "rot": (0.0,) * 3, "scale": (scale,) * 3,
            "object": (tfh.LOCAL, shows), "nChildren": 0, "nConstraints": 0, "layer": 0, "billboard": 0,
            "children": [], "constraints": []}


def material(i, texture, ambient, count=2, blend=0):
    return {"type": 11, "id": i, "blend": blend, "tev": (255,) * 4, "diffuse": (204, 204, 204, 255),
            "specular": (0, 0, 0, 255), "specRange": 10.0, "env": 0, "nAmbient": count, "nSlots": 1, "hasLayerA": 0,
            "hasLayerC": 0, "lit": 1, "vertexColor": 0, "ambient": bytes((*ambient, 255)) * count,
            "slots": [{**ref(texture), "image": 0, "mode": 2, "coord": 0, "xform": (1.0, 1.0, 0.0, 0.0, 0.0)}],
            "layerA": [], "envTex": [], "layerC": []}


def texture(i, images=1, palettes=2):
    n = {"type": 13, "id": i, "wrapS": 0, "wrapT": 0, "minFilter": 1, "magFilter": 1, "lodBias": 0.0, "lod": (0, 0, 0)}
    tfh_mesh.set_texture(n, [np.zeros((8, 8, 3), np.uint8)] * images, 16)
    n["palettes"] *= palettes
    n["nPalettes"] = palettes
    return n


def polygon(i, materials, joints=(), cull=0, radius=8.0):
    return {"type": 10, "id": i, "cull": cull, "nMaterials": len(materials), "nJoints": len(joints), "deformable": 0,
            "radius": radius, "materials": [ref(m) for m in materials], "joints": [ref(j) for j in joints]}


def model(module, joints, points, materials, shadow, radius):
    """A module without shapes yet, for tfh_gltf.fill_from_glb.

    joints     {name: (parent's name, position)}, parents first; the first has none
    points     {"head", "chest", "hips", "left hand", "right hand": a joint}, and "left shoulder" and "right
               shoulder": the joints that begin the arms
    materials  [pictures of material 0, 1, ...]; or ("left eye" or "right eye", pictures)
    shadow     the light on the side away from the sun

    Returns (the module, {name: node}).
    """
    at = {name: FIRST_JOINT + k for k, name in enumerate(joints)}
    free = FIRST_JOINT + len(at)
    mover, body, plane, aim = free, free + 1, free + 2, free + 3
    mesh, flat = free + 5, free + 6
    nodes = {0: transform(0), 1: transform(1), mover: transform(mover), body: transform(body, shows=mesh),
             plane: transform(plane, scale=0.0, shows=flat)}

    def under(parent, child):
        nodes[parent]["children"].append(ref(child))
        nodes[parent]["nChildren"] += 1

    for k in (mover, 1, body, plane):
        under(0, k)
    where = {name: np.array(p, float) for name, (_, p) in joints.items()}
    shoulders = {points["left shoulder"]: 7, points["right shoulder"]: 8}
    for name, (parent, _) in joints.items():
        i, p = at[name], where[name] - (where[parent] if parent else 0)
        n = transform(i, p)
        n.update(type=1, jointAngles=(0.0,) * 3,
                 invBind=tuple(float(v) for v in np.hstack([np.eye(3), -where[name][:, None]]).reshape(-1)))
        nodes[i] = n
        owner = at[parent] if parent else mover
        if name in shoulders:  # the point the game may turn has the arm
            s = shoulders[name]
            nodes[s] = transform(s, p)
            nodes[s]["constraints"], nodes[s]["nConstraints"] = [ref(aim + s - 7)], 1
            n["pos"] = (0.0,) * 3
            under(owner, s)
            owner = s
        under(owner, i)
    for k, name in enumerate(("head", "chest", "hips", "left hand", "right hand")):
        nodes[2 + k] = transform(2 + k)
        under(at[points[name]], 2 + k)
    # What the shoulders turn to is set when a hand is held: targets 4 and 5 of the game.
    nodes[aim] = {"type": 2, "id": aim, "target": (0x80000000, 4), "aim": 0, "up": 1}
    nodes[aim + 1] = {"type": 2, "id": aim + 1, "target": (0x80000000, 5), "aim": 3, "up": 1}

    slots, k = [], flat + 1
    for m in materials:
        eye, images = m if isinstance(m, tuple) else (None, m)
        i = {"left eye": 9, "right eye": 10}.get(eye)
        if i is None:
            i, k = k, k + 1
        slots.append((i, images))
    shown = [i for i, _ in slots]
    slots.append((11, 1))
    slots += [(i, 2) for i in (9, 10) if i not in shown]  # the game blinks these, so they are always there
    for i, images in slots:
        nodes[i] = material(i, k, shadow if i != 11 else (0, 0, 0), 1 if i < 12 else 2)
        nodes[k] = texture(k, images, 1 if i == 11 else 2)
        k += 1
    nodes[mesh] = polygon(mesh, shown, at.values(), radius=radius)
    dot = ((0.0, 0.0, 0.0), (0.0, 1.0, 0.0), (0.0, 0.0), ((0, 1.0),))
    tfh_mesh.fill(nodes[mesh], [(0, (dot,) * 3)])
    nodes[flat] = polygon(flat, [11], radius=1.0)
    square = [((x, 0.0, z), (0.0, 1.0, 0.0), (0.5 + x / 2, 0.5 + z / 2), ()) for x, z in ((-1.0, -1.0), (1.0, -1.0), (1.0, 1.0), (-1.0, 1.0))]
    tfh_mesh.fill(nodes[flat], [(0, tuple(square[j] for j in t)) for t in ((0, 1, 2), (0, 2, 3))], rigid=True)
    out = {"id": module, "count": len(nodes), "tail": b"", "nodes": [nodes[j] for j in range(len(nodes))]}
    return out, {**at, "mover": mover, **{f"material {j}": i for j, i in enumerate(shown)}}


def curve(kind, module, node, values, how=LINEAR, step=FRAMES):
    """A curve through values at every step-th frame, without the keys it doesn't need."""
    keys = [(k * step, float(v)) for k, v in enumerate(values)]
    if how == STEP:
        keep = [keys[0]] + [b for a, b in zip(keys, keys[1:]) if a[1] != b[1]]
    else:
        keep = [keys[0]]
        for k in range(1, len(keys) - 1):
            a, b, c = keep[-1], keys[k], keys[k + 1]
            straight = a[1] + (c[1] - a[1]) * (b[0] - a[0]) / (c[0] - a[0])
            if abs(straight - b[1]) > 2e-3:
                keep.append(b)
        keep.append(keys[-1])
        if all(abs(v - keep[0][1]) < 1e-4 for _, v in keep):
            keep = keep[:1]
    out = {"type": kind, "ref": (module, node), "nKeys": len(keep), "angleScale": math.inf,
           "keys": b"".join(struct.pack(">HfbbI", round(t * 10), v, 0, 0, how) for t, v in keep)}
    if kind >= 16:
        out["index"] = 0
    return out


def animation(module, target, names, length, pose, rest=None):
    """An animation module of `target`, the model's module.

    pose(frame) -> {joint: (x, y, z) angles in degrees, "at": the mover's place, "turn": its angles,
    "material K": number of the picture, "joint +": how far it is moved from its place in rest, {joint: that place}}. A length of 0 is a single pose. What isn't named rests; the eyes' pictures
    are left alone, for the game to blink, if no frame names them.
    """
    times = range(0, length + 1, FRAMES) if length else [0]
    if length % FRAMES:
        raise SystemExit(f"an animation's length must be a multiple of {FRAMES}")
    frames = [pose(t) for t in times]
    rest = rest or {}
    known = set(names) | {"at", "turn"} | {f"{j} +" for j in rest}
    if any(set(f) - known for f in frames):
        raise SystemExit(f"no such joint: {set().union(*frames) - known}")
    curves = []
    for name, node in names.items():
        if name.startswith("material"):
            if any(name in f for f in frames):
                curves.append(curve(16, module_of(target), node, [f[name] for f in frames], STEP))
            continue
        at_rest = (0, 0, 0)
        if name == "mover":
            for k in range(3):
                curves.append(curve(k, module_of(target), node, [f.get("at", at_rest)[k] for f in frames]))
        if any(f"{name} +" in f for f in frames):
            for k in range(3):
                curves.append(curve(k, module_of(target), node, [rest[name][k] + f.get(f"{name} +", at_rest)[k] for f in frames]))
        key = "turn" if name == "mover" else name
        for k in range(3):
            curves.append(curve(3 + k, module_of(target), node, [math.radians(f.get(key, at_rest)[k]) for f in frames]))
    if length:  # the curves' last keys say how long it is
        still = curves[0]
        if all(struct.unpack_from(">H", c["keys"], 12 * (c["nKeys"] - 1))[0] < length * 10 for c in curves):
            v = still["keys"][2:]
            still.update(nKeys=2, keys=still["keys"][:12] + struct.pack(">H", length * 10) + v[:10])
    data = tfh.build({"id": module, "count": 1, "tail": b"",
                      "nodes": [{"type": 14, "id": 0, "nCurves": len(curves), "curves": curves}]})
    return data + bytes(-len(data) % 4)


def module_of(target):
    return target["id"] if isinstance(target, dict) else target


def ease(t, *keys):
    """Between keys (frame, value), softly; a value may be a tuple."""
    if t <= keys[0][0]:
        return keys[0][1]
    for (a, v), (b, w) in zip(keys, keys[1:]):
        if t <= b:
            u = (t - a) / (b - a)
            u = u * u * (3 - 2 * u)
            return tuple(p + (q - p) * u for p, q in zip(v, w)) if isinstance(v, tuple) else v + (w - v) * u
    return keys[-1][1]
