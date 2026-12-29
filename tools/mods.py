#!/usr/bin/env python3
"""Builds the custom models in mods/ into a disc, and previews them.

    tools/mods.py [--iso ISO] check [MOD...]             build in memory, report sizes
    tools/mods.py [--iso ISO] preview MOD OUT.png        the original and the mod in every animation
    tools/mods.py [--iso ISO] build OUT.iso [MOD...]     a disc with all mods, or those named

A mod is a folder with a mod.json:

    {"replaces": "0xbec", "model": "grumbun.glb", "pictures": {"3": "eyes.png"}}

where "replaces" is the module id of a creature's model and the .glb was made for
its skeleton (tools/tfh_gltf.py export). "pictures" is optional: sheets for the
materials whose pictures the animations change, such as eyes. A folder with a build.py instead is run as
"build.py REPLACE_DIR --iso ISO" and writes ENTRY.comp files itself.

A mod may not take more memory than the model it replaces: the game hangs when a
full zone runs out.
"""

import argparse
import json
import math
import os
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


def replace_files(iso, folder, out):
    """Writes a mod's ENTRY.comp files."""
    script = os.path.join(folder, "build.py")
    if os.path.exists(script):
        subprocess.run([sys.executable, script, out, "--iso", iso], check=True)
        return
    disc = tfh.Disc(iso)
    old, new, entries = make(disc, folder)
    payload = join(new)
    pack = compress(payload)
    if decompress(pack) != payload:
        raise SystemExit("the compressed pack does not read back")
    print(f"  compressed {len(disc.entry(entries[0]))} -> {len(pack)} bytes")
    for e in entries:
        with open(os.path.join(out, f"{e:05}.comp"), "wb") as f:
            f.write(pack)


# ---- preview

def draw(nodes, yaw, size, box, pitch=0.2):
    """A picture of a posed model; box is (center, extent) of the view."""
    mesh = nodes[G.skinned_mesh(nodes)]
    world = G.worlds(nodes)
    pos = np.frombuffer(mesh["pos"], ">f4").reshape(-1, 3).astype(float)
    bones = np.array([world[r["ref"][1]] @ np.vstack([np.reshape(nodes[r["ref"][1]]["invBind"], (3, 4)), [0, 0, 0, 1]])
                      for r in mesh["joints"]])
    groups = np.array([sum(e["e"][1] * bones[e["e"][0]] for e in g["entries"]) for g in mesh["groups"]])
    tex = np.frombuffer(mesh["tex"], ">f4").reshape(-1, 2)
    cy, sy, cp, sp = math.cos(yaw), math.sin(yaw), math.cos(pitch), math.sin(pitch)
    view = np.array([[1, 0, 0], [0, cp, -sp], [0, sp, cp]]) @ np.array([[cy, 0, sy], [0, 1, 0], [-sy, 0, cy]])
    out, depth = np.full((size, size, 3), 40.0), np.full((size, size), -1e9)
    pictures = {}
    for p, v, faces in G.triangles(mesh):
        slot = nodes[mesh["materials"][p["material"]]["ref"][1]]["slots"][0]
        key = slot["ref"][1], min(slot["image"], nodes[slot["ref"][1]]["nImages"] - 1)
        if key not in pictures:
            pictures[key] = G.picture(nodes[key[0]], key[1])
        img = pictures[key]
        m = groups[[p["mtx"][k // 3]["group"] for k in v["m"]]]
        P = np.einsum("nij,nj->ni", m[:, :3, :3], pos[v["p"]]) + m[:, :3, 3]
        V = (P - box[0]) @ view.T
        S = V[:, :2] * [size / box[1], -size / box[1]] + size / 2
        UV = tex[v["t0"]] * slot["xform"][:2] + slot["xform"][2:4]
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
            t = np.floor(w @ UV[f] * [img.shape[1], img.shape[0]]).astype(int)
            c = img[t[..., 1] % img.shape[0], t[..., 0] % img.shape[1]]
            ok &= c[..., 3] > 100
            depth[y0:y1, x0:x1][ok] = z[ok]
            out[y0:y1, x0:x1][ok] = c[ok, :3] * light
    return out.clip(0, 255).astype(np.uint8)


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
    args = ap.parse_args()
    root = os.path.abspath(args.mods_dir)
    names = args.mods or sorted(d for d in os.listdir(root) if any(
        os.path.exists(os.path.join(root, d, f)) for f in ("mod.json", "build.py")))
    args.mods = [os.path.join(root, n) for n in names]
    {"check": cmd_check, "preview": cmd_preview, "build": cmd_build}[args.cmd](args)


if __name__ == "__main__":
    main()
