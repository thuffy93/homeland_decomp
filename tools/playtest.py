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
grow into the room behind it. The entries a mod changes get some zeros (packfolder.SLACK).
When that isn't enough, the whole file is written again.
"""

import argparse
import hashlib
import json
import os
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import newcreature  # noqa: E402
import packfolder  # noqa: E402
import tfh  # noqa: E402

STATE = "state.json"
def in_use(folder):
    """Whether a Dolphin that was started on the test folder is still running."""
    out = subprocess.run(["powershell.exe", "-NoProfile", "-Command",
                          "Get-CimInstance Win32_Process -Filter \"Name='Dolphin.exe'\" | "
                          "ForEach-Object { $_.CommandLine }"], capture_output=True, text=True, errors="replace").stdout
    return packfolder.windows(folder).lower() in out.replace("\\", "/").lower()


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
    entries, files, _ = newcreature.make(disc, mods)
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
        offsets = packfolder.write_all(disc, entries, path)
        print(f"wrote all of all.bin, with {len(entries)} changed entries")
    else:
        offsets = state["offsets"]
        print(f"wrote {count} changed entries of all.bin")

    packfolder.write_files(disc, folder, config["iso"], offsets, files, "Homeland mod test")
    packfolder.check(disc, folder, offsets, entries, files)
    with open(state_path, "w") as f:
        json.dump({"base": base, "size": os.path.getsize(path), "offsets": offsets,
                   "entries": {i: hashlib.sha1(d).hexdigest() for i, d in entries.items()}}, f)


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
            subprocess.Popen([config["dolphin"], "-u", packfolder.windows(config["profile"]), "-e",
                              packfolder.windows(os.path.join(config["folder"], "homeland.json"))], stdout=log, stderr=log,
                             cwd=os.path.dirname(config["dolphin"]), start_new_session=True)
        print("started Dolphin")


if __name__ == "__main__":
    main()
