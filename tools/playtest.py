#!/usr/bin/env python3
"""Builds mods into a test folder and starts them in Dolphin, without writing a disc.

    tools/playtest.py [--config FILE] [--no-launch] [--force] MOD.json...

Dolphin lays the folder's files over the base disc (its Riivolution patches), so the
base disc is only read. The first build writes a whole all.bin; later ones write only
the entries that changed, which takes seconds. The settings are in mods/playtest.json,
which isn't checked in:

    iso       the base disc
    folder    where the test files go (600 MB; best on the drive Dolphin runs from)
    dolphin   Dolphin.exe
    profile   a user folder for Dolphin, with the save and controller settings

An entry's size on the disc is the distance to the next one, so an entry can only
grow into the room behind it. The entries a mod changes get SLACK bytes of zeros.
When that isn't enough, the whole file is written again.
"""

import argparse
import hashlib
import json
import os
import struct
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402
import newcreature  # noqa: E402
import tfh  # noqa: E402

SLACK = 0x1000
STATE = "state.json"
XML = """<?xml version="1.0" encoding="UTF-8"?>
<wiidisc version="1">
  <options><section name="Homeland"><option name="Mods" id="mods" default="1"><choice name="On">
    <patch id="mods" />
  </choice></option></section></options>
  <patch id="mods">
{files}
  </patch>
</wiidisc>
"""


def windows(path):
    """A path as Dolphin.exe takes it."""
    path = os.path.abspath(path)
    if path.startswith("/mnt/"):
        return path[5].upper() + ":" + path[6:]
    return path


def in_use(folder):
    """Whether a Dolphin that was started on the test folder is still running."""
    out = subprocess.run(["powershell.exe", "-NoProfile", "-Command",
                          "Get-CimInstance Win32_Process -Filter \"Name='Dolphin.exe'\" | "
                          "ForEach-Object { $_.CommandLine }"], capture_output=True, text=True, errors="replace").stdout
    return windows(folder).lower() in out.replace("\\", "/").lower()


def save(path, data):
    """Writes a small file, so that it is either the old or the new one."""
    if os.path.exists(path):
        with open(path, "rb") as f:
            if f.read() == data:
                return False
    with open(path + ".tmp", "wb") as f:
        f.write(data)
    os.replace(path + ".tmp", path)
    return True


def write_all(disc, entries, path):
    """A whole all.bin with room behind the changed entries. Returns the offsets."""
    offsets, at = [], 0
    with open(path, "wb") as f:
        for i in range(allbin.ENTRY_COUNT):
            data = entries.get(i)
            if data is None:
                data = disc.entry(i)
            else:
                data += bytes(-len(data) % 4 + SLACK)
            offsets.append(at)
            f.write(data)
            at += len(data)
        offsets.append(at)
        f.write(bytes(disc.src.allbin_size - disc.offsets[-1]))
    return offsets


def update(disc, entries, state, path):
    """Writes the entries that differ from the last build. Returns how many, or None if one doesn't fit."""
    offsets = state["offsets"]
    old = {int(k): v for k, v in state["entries"].items()}
    todo = {}
    for i in set(old) | set(entries):
        data = entries.get(i) or disc.entry(i)
        room = offsets[i + 1] - offsets[i]
        if len(data) > room:
            return None
        if old.get(i) != hashlib.sha1(data).hexdigest():
            todo[i] = data + bytes(room - len(data))
    with open(path, "r+b") as f:
        for i, data in todo.items():
            f.seek(offsets[i])
            f.write(data)
    return len(todo)


def build(config, mods, force):
    folder = config["folder"]
    os.makedirs(folder, exist_ok=True)
    disc = tfh.Disc(config["iso"])
    entries, files = newcreature.make(disc, mods)
    path, state_path = os.path.join(folder, "all.bin"), os.path.join(folder, STATE)
    base = [os.path.abspath(config["iso"]), os.path.getsize(config["iso"]), os.path.getmtime(config["iso"])]
    state = None
    if os.path.exists(state_path) and os.path.exists(path) and not force:
        with open(state_path) as f:
            state = json.load(f)
        if state["base"] != base or os.path.getsize(path) != state["size"]:
            state = None
        os.remove(state_path)  # a build that is cut short leaves none, and the next one starts over
    count = update(disc, entries, state, path) if state else None
    if count is None:
        offsets = write_all(disc, entries, path)
        print(f"wrote all of all.bin, with {len(entries)} changed entries")
    else:
        offsets = state["offsets"]
        print(f"wrote {count} changed entries of all.bin")

    files["main.dol"] = allbin.patched_dol(disc.src, offsets, files["main.dol"])
    lines = ['    <file disc="/all.bin" external="all.bin" />']
    for name, data in files.items():
        local = os.path.basename(name)
        if save(os.path.join(folder, local), data):
            print(f"wrote {local}")
        # Dolphin knows the program by its bare name; a path from the root would be a file of the disc.
        where = name if name == "main.dol" else "/" + name
        lines.append(f'    <file disc="{where}" external="{local}" />')
    save(os.path.join(folder, "mods.xml"), XML.format(files="\n".join(lines)).encode())
    preset = {"type": "dolphin-game-mod-descriptor", "version": 1, "base-file": windows(config["iso"]),
              "display-name": "Homeland mod test", "riivolution": {"patches": [{
                  "xml": windows(os.path.join(folder, "mods.xml")), "root": windows(folder),
                  "options": [{"section-name": "Homeland", "option-id": "mods", "choice": 1}]}]}}
    save(os.path.join(folder, "homeland.json"), json.dumps(preset, indent=2).encode())

    check(disc, folder, offsets, entries, files)
    with open(state_path, "w") as f:
        json.dump({"base": base, "size": os.path.getsize(path), "offsets": offsets,
                   "entries": {i: hashlib.sha1(d).hexdigest() for i, d in entries.items()}}, f)


def check(disc, folder, offsets, entries, files):
    """Reads back what was written, and samples what wasn't."""
    with open(os.path.join(folder, "main.dol"), "rb") as f:
        dol = f.read()
    at = disc.src.dol_offset(allbin.OFFSET_TABLE, 4 * len(offsets))
    if list(struct.unpack_from(f">{len(offsets)}I", dol, at)) != offsets:
        raise SystemExit("main.dol has the wrong offsets")
    with open(os.path.join(folder, "all.bin"), "rb") as f:
        for i in sorted(set(entries) | set(range(0, allbin.ENTRY_COUNT, 97))):
            want = entries.get(i) or disc.entry(i)
            f.seek(offsets[i])
            got = f.read(offsets[i + 1] - offsets[i])
            if got[:len(want)] != want or any(got[len(want):]):
                raise SystemExit(f"entry {i} of all.bin is wrong")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("mods", nargs="+", metavar="mod")
    ap.add_argument("--config", default=os.path.join(HERE, "..", "mods", "playtest.json"))
    ap.add_argument("--no-launch", action="store_true")
    ap.add_argument("--force", action="store_true", help="write the whole all.bin again")
    args = ap.parse_args()
    with open(args.config) as f:
        config = json.load(f)
    if in_use(config["folder"]):
        raise SystemExit("the last test is still open in Dolphin; save and close it first")
    start = time.time()
    build(config, args.mods, args.force)
    print(f"ready in {time.time() - start:.0f} s")
    if not args.no_launch:
        with open(os.path.join(config["folder"], "dolphin.log"), "w") as log:
            subprocess.Popen([config["dolphin"], "-u", windows(config["profile"]), "-e",
                              windows(os.path.join(config["folder"], "homeland.json"))], stdout=log, stderr=log,
                             cwd=os.path.dirname(config["dolphin"]), start_new_session=True)
        print("started Dolphin")


if __name__ == "__main__":
    main()
