#!/usr/bin/env python3
"""Writes a folder that Dolphin lays over the base disc (its Riivolution patches).

Used by tools/playtest.py and by the installer that tools/modpatch.py makes, so this
needs nothing but Python's own library. The folder holds all.bin and the programs, as
they are on the disc, mods.xml, which says what replaces what, and homeland.json,
which is what one opens in Dolphin.
"""

import json
import os
import struct

import allbin

SLACK = 0x1000  # zeros behind a changed entry, for it to grow into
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
    """A path as Dolphin.exe takes it: with backslashes it starts the game without the mods, and doesn't say so."""
    path = os.path.abspath(path)
    if path.startswith("/mnt/"):
        return path[5].upper() + ":" + path[6:]
    return path.replace("\\", "/") if os.name == "nt" else path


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


def write_files(disc, folder, iso, offsets, files, name):
    """Everything but all.bin, whose entries are at these offsets. files: {path on the disc: contents}."""
    files["main.dol"] = allbin.patched_dol(disc.src, offsets, files["main.dol"])
    lines = ['    <file disc="/all.bin" external="all.bin" />']
    for path, data in files.items():
        local = os.path.basename(path)
        if save(os.path.join(folder, local), data):
            print(f"wrote {local}")
        # Dolphin knows the program by its bare name; a path from the root would be a file of the disc.
        where = path if path == "main.dol" else "/" + path
        lines.append(f'    <file disc="{where}" external="{local}" />')
    save(os.path.join(folder, "mods.xml"), XML.format(files="\n".join(lines)).encode())
    preset = {"type": "dolphin-game-mod-descriptor", "version": 1, "base-file": windows(iso),
              "display-name": name, "riivolution": {"patches": [{
                  "xml": windows(os.path.join(folder, "mods.xml")), "root": windows(folder),
                  "options": [{"section-name": "Homeland", "option-id": "mods", "choice": 1}]}]}}
    save(os.path.join(folder, "homeland.json"), json.dumps(preset, indent=2).encode())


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
