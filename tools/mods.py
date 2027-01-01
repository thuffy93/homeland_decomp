#!/usr/bin/env python3
"""Builds the custom models in mods/ into a disc, and previews them.

    tools/mods.py [--iso ISO] check [MOD...]             build in memory, report sizes
    tools/mods.py [--iso ISO] preview MOD OUT.png        the original and the mod in every animation
    tools/mods.py [--iso ISO] build OUT.iso [MOD...]     a disc with all mods, or those named
    tools/mods.py [--iso ISO] selftest                   every creature through export and import (a minute)

A mod is a folder with a mod.json:

    {"replaces": "0xbec", "model": "grumbun.glb", "pictures": {"3": "eyes.png"}}

where "replaces" is the module id of a creature's model and the .glb was made for
its skeleton (tools/tfh_gltf.py export). "pictures" is optional: sheets for the
materials whose pictures the animations change, such as eyes. "shadow", a color such as
"d2bcb8", is the light on the side away from the sun; without it the original's stays,
which can be too dark or tinted for new colors. A folder with a build.py instead is run as
"build.py REPLACE_DIR --iso ISO" and writes ENTRY.comp files itself.

A player character's model works the same way. Townspeople of its kind share the model and
change with it. tools/playtest.py takes these mod.json files too.

MOD@0xMODULE puts a mod.json mod in another creature's place, with the body and the
animations it was made for: grumbun@0x58 is the cake monster's Grumbun as the first
slime. Name, stats and the height of its head marker stay the slime's.

A mod may not take more memory than the model it replaces: the game hangs when a
full zone runs out.
"""

import argparse
import json
import math
import os
import re
import struct
import subprocess
import sys
import tempfile

import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402
import tfh  # noqa: E402
import tfh_gltf as G  # noqa: E402
import tfh_mesh  # noqa: E402
from comp import compress, decompress  # noqa: E402

MODS = os.path.join(HERE, "..", "mods")
ANIMATION_STORE = 0x24C000  # ArenaB in src/shared/creature/AppearanceCCreature.cpp


def join(members):
    offsets = [4 + 4 * (len(members) + 1)]
    for m in members:
        offsets.append(offsets[-1] + len(m))
    return struct.pack(f">{len(offsets) + 1}I", len(members), *offsets) + b"".join(members)


def make(disc, folder):
    """(original members, new members, entries) of a mod.json mod, with its sizes checked."""
    spec = json.load(open(os.path.join(folder, "mod.json")))
    _, old, entries = G.pack_of(disc, spec["replaces"])
    model = tfh.parse(old[0])
    before = tfh_mesh.memory(model)
    text = G.fill_from_glb(model, os.path.join(folder, spec["model"]),
                           {k: os.path.join(folder, v) for k, v in spec.get("pictures", {}).items()})
    if "shadow" in spec:
        color = bytes.fromhex(spec["shadow"]) + b"\xff"
        for _, _, at in G.material_slots(model["nodes"]):
            if "ambient" in model["nodes"][at]:
                model["nodes"][at]["ambient"] = color * model["nodes"][at]["nAmbient"]
    after = tfh_mesh.memory(model)
    data = tfh.build(model)
    data += bytes(-len(data) % 4)
    if tfh.build(tfh.parse(data)) != data:
        raise SystemExit("the new model does not read back")
    new = [data] + old[1:]
    print(f"{os.path.basename(folder)}: {text}\n  loaded {before[0]} -> {after[0]} bytes, matrices {before[1]} -> "
          f"{after[1]}, pack {len(join(old))} -> {len(join(new))}, {len(entries)} copies")
    if after[0] > before[0] or after[1] > before[1] or len(join(new)) > len(join(old)):
        raise SystemExit(f"{folder}: larger than the original; use fewer triangles, joints per vertex or pixels")
    return old, new, entries


def animations_by_use(module):
    """A creature's animation ids by what the game uses them for."""
    table = open(os.path.join(HERE, "..", "src", "shared", "creature", "CreatureAnims.cpp")).read()
    row = re.search(r"\{0x%X, \{([^}]*)\}\}" % module, table)
    if not row:
        raise SystemExit(f"{module:#x} is not in CreatureAnims.cpp")
    # The default animation comes first in the table.
    return [int(x, 16) if x.strip() != "-1" else None for x in row[1].split(",")]


def recast(disc, new, target):
    """A creature's members renumbered to stand in for module `target`, and the target's entries."""
    source = struct.unpack(">I", new[0][:4])[0]
    _, theirs, entries = G.pack_of(disc, hex(target))
    names = {}
    for mine, wanted in zip(animations_by_use(source), animations_by_use(target)):
        if wanted is not None:
            if mine is None:
                raise SystemExit(f"{source:#x} has no animation to use as {wanted:#x}")
            names[wanted] = mine
    have = {struct.unpack(">I", m[:4])[0]: m for m in new}
    out = [struct.pack(">I", target) + new[0][4:]]
    for m in theirs[1:]:
        ident = struct.unpack(">I", m[:4])[0]
        if names.get(ident) not in have:
            raise SystemExit(f"no animation to use as {ident:#x}")
        a = tfh.parse(have[names[ident]])
        a["id"] = ident
        for n in a["nodes"]:
            for c in n.get("curves", []):
                if c["ref"][0] == source:
                    c["ref"] = (target, c["ref"][1])
        out.append(tfh.build(a))

    was, now = (tfh_mesh.memory(tfh.parse(m[0])) for m in (theirs, out))
    print(f"  as {target:#x}: loaded {was[0]} -> {now[0]} bytes, matrices {was[1]} -> {now[1]}, {len(entries)} copies")
    if now[0] > was[0] or now[1] > was[1]:
        raise SystemExit(f"larger than {target:#x}")
    # An area's animations go to a store in ARAM, which leaves out what doesn't fit.
    size = lambda ms: sum(len(m) + 31 & ~31 for m in ms[1:])  # noqa: E731
    groups = struct.unpack(f">{2 * allbin.GROUP_COUNT}H", disc.src.dol_bytes(allbin.GROUP_TABLE, 4 * allbin.GROUP_COUNT))
    worst = 0
    for first, count in zip(groups[::2], groups[1::2]):
        area = range(first, first + count)
        mine = sum(e in area for e in entries)
        if first != 0xFFFF and mine:
            worst = max(worst, sum(size(disc.members(e)) for e in area) + mine * (size(out) - size(theirs)))
    print(f"  animations in one area: at most {worst} of {ANIMATION_STORE} bytes")
    if worst > ANIMATION_STORE:
        raise SystemExit("too many animation bytes for an area")
    return out, entries


def replace_files(iso, folder, out):
    """Writes a mod's ENTRY.comp files."""
    folder, _, target = folder.partition("@")
    script = os.path.join(folder, "build.py")
    if os.path.exists(script):
        if target:
            raise SystemExit(f"{folder} has its own build.py and can't be put in another creature's place")
        subprocess.run([sys.executable, script, out, "--iso", iso], check=True)
        return
    for e, data in replacements(tfh.Disc(iso), folder, target).items():
        with open(os.path.join(out, f"{e:05}.bin"), "wb") as f:
            f.write(data)


def replacements(disc, folder, target=""):
    """{entry: new contents} of a mod.json mod."""
    old, new, entries = make(disc, folder)
    if target:
        new, entries = recast(disc, new, int(target, 16))
    payload = join(new)
    pack = compress(payload)
    if decompress(pack) != payload:
        raise SystemExit("the compressed pack does not read back")
    # A player's model is also in a pack that is always loaded, which isn't compressed.
    out = {e: payload if tfh.is_pack(disc.entry(e)) else pack for e in entries}
    print(f"  compressed to {len(pack)} bytes; {sum(d is payload for d in out.values())} copies aren't compressed")
    return out


# ---- preview

def draw(nodes, yaw, size, box, pitch=0.2, lit=False):
    """A picture of a posed model; box is (center, extent) of the view.

    lit shades it with the materials' own shadow colors, about as the game does."""
    world = G.worlds(nodes)
    cy, sy, cp, sp = math.cos(yaw), math.sin(yaw), math.cos(pitch), math.sin(pitch)
    view = np.array([[1, 0, 0], [0, cp, -sp], [0, sp, cp]]) @ np.array([[cy, 0, sy], [0, 1, 0], [-sy, 0, cy]])
    out, depth = np.full((size, size, 3), 40.0), np.full((size, size), -1e9)
    for i in G.skinned_meshes(nodes):
        draw_mesh(nodes, nodes[i], world, view, size, box, out, depth, lit)
    return out.clip(0, 255).astype(np.uint8)


def wrapped(t, size, mode):
    """Pixel numbers inside of a picture: 0 keeps to its edge, 1 repeats it, 2 mirrors it."""
    if mode == 0:
        return t.clip(0, size - 1)
    if mode == 2:
        t = t % (2 * size)
        return np.where(t < size, t, 2 * size - 1 - t)
    return t % size


def draw_mesh(nodes, mesh, world, view, size, box, out, depth, lit=False, at=None):
    """at: the matrix of a mesh without joints."""
    pos = np.frombuffer(mesh["pos"], ">f4").reshape(-1, 3).astype(float)
    bones = np.array([world[r["ref"][1]] @ np.vstack([np.reshape(nodes[r["ref"][1]]["invBind"], (3, 4)), [0, 0, 0, 1]])
                      for r in mesh["joints"]])
    groups = np.array([sum(e["e"][1] * bones[e["e"][0]] for e in g["entries"]) for g in mesh["groups"]])
    tex = np.frombuffer(mesh["tex"], ">f4").reshape(-1, 2)
    pictures = {}
    for p, v, faces in G.triangles(mesh):
        material = nodes[mesh["materials"][p["material"]]["ref"][1]]
        if p["material"] not in pictures:
            pictures[p["material"]] = G.surface(nodes, material)
        img = pictures[p["material"]]
        if at is None:
            m = groups[[p["mtx"][k // 3]["group"] for k in v["m"]]]
            P = np.einsum("nij,nj->ni", m[:, :3, :3], pos[v["p"]]) + m[:, :3, 3]
        else:
            P = pos[v["p"]] @ at[:3, :3].T + at[:3, 3]
        V = (P - box[0]) @ view.T
        S = V[:, :2] * [size / box[1], -size / box[1]] + size / 2
        UV = np.zeros((len(v), 2))
        if G.layers(material) and p["nTex"]:
            x = G.layers(material)[0]["xform"]
            UV = (tex[v["t0"]] * x[:2] + x[2:4]) * [1, -1] + [0, 1]  # turned over, as in gFlipTexMtx
        wrap = 1, 1
        if G.layers(material):
            wrap = [nodes[G.layers(material)[0]["ref"][1]][k] for k in ("wrapS", "wrapT")]
        ambient = material.get("ambient") if lit and material.get("lit", 1) else None
        ambient = np.frombuffer(ambient[:3], np.uint8) / 255 if ambient else None
        # Scenery has its light painted on the corners.
        painted = None
        if material.get("vertexColor") and p["nCol"] and at is not None:
            painted = np.frombuffer(mesh["col"], np.uint8).reshape(-1, 4)[v["c0"]] / 255
        for f in faces:
            a, b, d = S[f]
            area = (b[0] - a[0]) * (d[1] - a[1]) - (b[1] - a[1]) * (d[0] - a[0])
            # Clockwise faces are the front ones; y points down here.
            if abs(area) < 1e-6 or (mesh["cull"] == 0 and area < 0):
                continue
            x0, y0 = np.maximum(np.floor(S[f].min(0)).astype(int), 0)
            x1, y1 = np.minimum(np.ceil(S[f].max(0)).astype(int) + 1, size)
            if x0 >= x1 or y0 >= y1:
                continue
            X, Y = np.meshgrid(np.arange(x0, x1) + 0.5, np.arange(y0, y1) + 0.5)
            w1 = ((X - a[0]) * (d[1] - a[1]) - (Y - a[1]) * (d[0] - a[0])) / area
            w2 = ((b[0] - a[0]) * (Y - a[1]) - (b[1] - a[1]) * (X - a[0])) / area
            w = np.stack([1 - w1 - w2, w1, w2], -1)
            z = w @ V[f, 2]
            ok = (w >= -1e-6).all(-1) & (z > depth[y0:y1, x0:x1])
            n = np.cross(V[f[1]] - V[f[0]], V[f[2]] - V[f[0]])
            light = 0.55 + 0.45 * abs(n @ [0.4, 0.5, 0.77]) / (np.linalg.norm(n) + 1e-12)
            if ambient is not None:
                n = n if area > 0 else -n  # the front, for either winding
                light = np.minimum(1, ambient + 0.6 * max(0, -(n @ [0.4, 0.5, 0.77]) / (np.linalg.norm(n) + 1e-12)))
            t = np.floor(w @ UV[f] * [img.shape[1], img.shape[0]]).astype(int)
            c = img[wrapped(t[..., 1], img.shape[0], wrap[1]), wrapped(t[..., 0], img.shape[1], wrap[0])]
            if painted is not None:
                tint = w @ painted[f]
                c, light = c * tint, 1
                if material["blend"] == 1:
                    part = c[ok, 3:] / 255
                    out[y0:y1, x0:x1][ok] = out[y0:y1, x0:x1][ok] * (1 - part) + c[ok, :3] * part
                    continue
            ok &= (c[..., 3] > 100) | (material["blend"] == 0)
            depth[y0:y1, x0:x1][ok] = z[ok]
            out[y0:y1, x0:x1][ok] = c[ok, :3] * light


def frame(job):
    members, animation, part, yaw, size, box = job
    nodes = tfh.parse(members[0])["nodes"]
    if animation:
        curves, length = G.animation_of(members[animation])
        G.pose(nodes, curves, length * part)
    return draw(nodes, yaw, size, box)


def cmd_preview(args):
    from multiprocessing import Pool
    old, new, _ = make(tfh.Disc(args.iso), args.mods[0])
    nodes = tfh.parse(old[0])["nodes"]
    pos = np.frombuffer(nodes[G.skinned_mesh(nodes)]["pos"], ">f4").reshape(-1, 3)
    box = (pos.min(0) + pos.max(0)) / 2, np.linalg.norm(np.ptp(pos, axis=0)) * 1.05
    size = args.size
    jobs = [(m, 0, 0, yaw, size, box) for m in (old, new) for yaw in (0, 0.6, 1.57, 3.14)]
    for a in range(1, len(old)):
        if G.animation_of(old[a])[1]:
            jobs += [(m, a, part, 0.5, size, box) for m in (old, new) for part in (0.15, 0.4, 0.6, 0.85)]
    with Pool(min(8, os.cpu_count() or 1)) as pool:
        tiles = np.array(pool.map(frame, jobs))
    rows = tiles.reshape(-1, 8, size, size, 3).transpose(0, 2, 1, 3, 4).reshape(-1, 8 * size, 3)
    Image.fromarray(rows).save(args.out)
    print(f"{args.out}: left the original, right the mod; first row at rest, then one animation a row")


def cmd_check(args):
    for m in args.mods:
        with tempfile.TemporaryDirectory() as tmp:
            replace_files(args.iso, m, tmp)


def cmd_build(args):
    if os.path.exists(args.out) and os.path.samefile(args.out, args.iso):
        raise SystemExit("the new disc can't replace the one it is made from")
    with tempfile.TemporaryDirectory() as tmp:
        owner = {}
        every = os.path.join(tmp, "all")
        os.mkdir(every)
        for m in args.mods:
            one = os.path.join(tmp, os.path.basename(m))
            os.mkdir(one)
            replace_files(args.iso, m, one)
            for f in os.listdir(one):
                if f in owner:
                    raise SystemExit(f"{m} and {owner[f]} both replace entry {f}")
                owner[f] = m
                os.rename(os.path.join(one, f), os.path.join(every, f))
        subprocess.run([sys.executable, os.path.join(HERE, "allbin.py"), "--iso", args.iso, "build-iso", every,
                        args.out], check=True)
    print(f"{args.out}: {', '.join(os.path.basename(m) for m in args.mods)} ({len(owner)} entries)")


def creature_packs(job):
    iso, first, step = job
    disc, out = tfh.Disc(iso), {}
    for e in range(first, allbin.ENTRY_COUNT, step):
        if allbin.kind_of(disc.entry(e)) == "comp":
            model = disc.members(e)[0]
            if tfh.is_module(model) and G.skinned_meshes(tfh.parse(model)["nodes"]):
                out.setdefault(struct.unpack(">I", model[:4])[0], e)
    return out


def round_trip(job):
    """(module, entry, share of pixels that changed or the error, bytes gained) of a model exported and put back."""
    iso, module, entry = job
    members = tfh.Disc(iso).members(entry)
    model = tfh.parse(members[0])
    before = tfh_mesh.memory(model)[0]
    try:
        with tempfile.TemporaryDirectory() as tmp:
            G.export(members, os.path.join(tmp, "a.glb"))
            G.fill_from_glb(model, os.path.join(tmp, "a.glb"))
        new = tfh.build(model)
        nodes = tfh.parse(members[0])["nodes"]
        pos = np.concatenate([np.frombuffer(nodes[i]["pos"], ">f4").reshape(-1, 3) for i in G.skinned_meshes(nodes)])
        box = (pos.min(0) + pos.max(0)) / 2, np.linalg.norm(np.ptp(pos, axis=0))
        worst = 0
        for animation, yaw in ((0, 0.6), (0, 3.6), (min(1, len(members) - 1), 0.5)):
            a, b = (frame(([m] + members[1:], animation, 0.4, yaw, 90, box)).astype(int) for m in (members[0], new))
            worst = max(worst, (abs(a - b).max(2) > 40).sum() / max(1, (a != 40).any(2).sum()))
        return module, entry, float(worst), tfh_mesh.memory(tfh.parse(new))[0] - before
    except (Exception, SystemExit) as e:
        return module, entry, f"{type(e).__name__}: {e}", 0


def cmd_selftest(args):
    from multiprocessing import Pool
    jobs = min(8, os.cpu_count() or 1)
    with Pool(jobs) as pool:
        packs = {}
        for found in pool.map(creature_packs, [(args.iso, k, jobs) for k in range(jobs)]):
            for module, e in found.items():
                packs[module] = min(e, packs.get(module, e))
        done = pool.map(round_trip, [(args.iso, m, e) for m, e in sorted(packs.items())], chunksize=1)
    failed = [d for d in done if isinstance(d[2], str)]
    changed = sorted((d for d in done if not isinstance(d[2], str) and d[2] > 0.03), key=lambda d: -d[2])
    grown = [d for d in done if d[3] > 0]
    print(f"{len(done)} creature models: {len(failed)} failed, {len(changed)} look different, {len(grown)} grew")
    for d in failed + changed + grown:
        print(f"  {d[0]:#x} (entry {d[1]}): {d[2] if isinstance(d[2], str) else f'{d[2]:.1%} of pixels'}, {d[3]:+} bytes")
    print("Parts that lie in the same place may be drawn in another order: 0x1954, 0x1955 and 0xbbd do that.")
    if failed or grown or {d[0] for d in changed} - {0x1954, 0x1955, 0xBBD}:
        raise SystemExit(1)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", default=allbin.DEFAULT_ISO, help="disc image to start from")
    ap.add_argument("--mods-dir", default=MODS)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("check", help="build in memory and report sizes")
    c.add_argument("mods", nargs="*")
    p = sub.add_parser("preview", help="picture of a mod beside the original")
    p.add_argument("mods", nargs=1, metavar="MOD")
    p.add_argument("out")
    p.add_argument("--size", type=int, default=200, help="pixels per picture")
    b = sub.add_parser("build", help="write a disc")
    b.add_argument("out")
    b.add_argument("mods", nargs="*")
    sub.add_parser("selftest", help="export and import every creature and compare the pictures")
    args = ap.parse_args()
    if args.cmd == "selftest":
        return cmd_selftest(args)
    root = os.path.abspath(args.mods_dir)
    names = args.mods or sorted(d for d in os.listdir(root) if any(
        os.path.exists(os.path.join(root, d, f)) for f in ("mod.json", "build.py")))
    args.mods = [os.path.join(root, n) for n in names]
    {"check": cmd_check, "preview": cmd_preview, "build": cmd_build}[args.cmd](args)


if __name__ == "__main__":
    main()
