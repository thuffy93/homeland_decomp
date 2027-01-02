#!/usr/bin/env python3
"""Puts a mod's person where the player stands in the running game.

    tools/place.py                      says where the player is
    tools/place.py MOD.json [--move]    puts the mod's person there, facing the same way

Reads the game's memory in a Dolphin on this Windows PC, started by tools/playtest.py
or not, and changes nothing in it. The player has to stand still for a second. The spot
goes to the mod's "people" for that area; with --move it leaves its other areas. The mod
is built first, and stays as it was if that fails. To see it, run tools/playtest.py again.
"""

import argparse
import base64
import contextlib
import io
import json
import math
import os
import re
import struct
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402
import newcreature  # noqa: E402
import packfolder  # noqa: E402
import precheck  # noqa: E402
import script  # noqa: E402
import tfh  # noqa: E402

MODULES = 0x800030C8  # the first loaded .rel (OSModuleInfo)
GAMES = {2: "alone", 3: "client"}  # the .rels that have a local player, by module id
BSS = 6
ZONE = {"alone": 0xC0, "client": 0x104}  # the area's number in gCamera (CameraOfs.h)
POS, FACING = 0x28, 0x50  # CCreature
# Finds the console's 24 MB in each Dolphin by the disc id at its start, and copies them to a file.
READER = r"""
$ProgressPreference = 'SilentlyContinue'
Add-Type @"
using System; using System.IO; using System.Runtime.InteropServices;
public class Mem {
  [StructLayout(LayoutKind.Sequential)] public struct Info {
    public IntPtr Base, AllocBase; public uint AllocProtect, P0; public IntPtr Size; public uint State, Protect, Type, P1; }
  [DllImport("kernel32.dll")] static extern IntPtr OpenProcess(uint access, bool inherit, int id);
  [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
  [DllImport("kernel32.dll")] static extern IntPtr VirtualQueryEx(IntPtr h, IntPtr at, out Info i, IntPtr size);
  [DllImport("kernel32.dll")] static extern bool ReadProcessMemory(IntPtr h, IntPtr at, byte[] b, IntPtr n, out IntPtr got);
  public static bool Copy(int id, string path) {
    IntPtr h = OpenProcess(0x410, false, id), n; long at = 0; Info i; bool found = false;
    while (!found && VirtualQueryEx(h, (IntPtr)at, out i, (IntPtr)Marshal.SizeOf(typeof(Info))) != IntPtr.Zero) {
      long size = (long)i.Size;
      if (i.State == 0x1000 && size >= 0x1800000 && size <= 0x4000000) {
        byte[] b = new byte[6];
        if (ReadProcessMemory(h, i.Base, b, (IntPtr)6, out n) && System.Text.Encoding.ASCII.GetString(b) == "GHEE91") {
          b = new byte[0x1800000];
          found = ReadProcessMemory(h, i.Base, b, (IntPtr)b.Length, out n) && (long)n == b.Length;
          if (found) File.WriteAllBytes(path, b);
        }
      }
      at = (long)i.Base + size;
    }
    CloseHandle(h);
    return found;
  }
}
"@
$k = 0
foreach ($p in Get-Process Dolphin -ErrorAction SilentlyContinue) { if ([Mem]::Copy($p.Id, 'OUT' + $k)) { $k++ } }
"games $k"
"""


class Place:
    """Where the player is: .zone, .x, .z, .facing. Raises SystemExit if not in an area."""

    def __init__(self, memory):
        self.memory = memory
        at = self.word(MODULES)
        name = None
        while at and not name:
            name = GAMES.get(self.word(at))
            info, at = at, self.word(at + 4)
        if not name:
            raise SystemExit("the game isn't being played yet; load your save first")
        bss = self.word(self.word(info + 16) + 8 * BSS) & ~3
        symbols = {}
        with open(os.path.join(newcreature.CONFIG, name, "symbols.txt")) as f:
            for m in re.finditer(r"^(gLocalPlayer|gCamera) = \.bss:0x(\w+);", f.read(), re.M):
                symbols[m[1]] = bss + int(m[2], 16)
        player = self.word(symbols["gLocalPlayer"])
        self.zone = self.word(symbols["gCamera"] + ZONE[name])
        if not 0x80000000 <= player < 0x81800000 or self.zone >= 327:
            raise SystemExit("the player isn't in an area right now")
        self.x, self.z, = struct.unpack_from(">2f", memory, player - 0x80000000 + POS)
        self.facing, = struct.unpack_from(">f", memory, player - 0x80000000 + FACING)
        if not all(math.isfinite(v) and abs(v) < 5000 for v in (self.x, self.z, self.facing)):
            raise SystemExit("the player's position makes no sense")

    def word(self, at):
        if not 0x80000000 <= at < 0x81800000 - 3:
            raise SystemExit("the game's memory isn't as expected; is it still loading?")
        return struct.unpack_from(">I", self.memory, at - 0x80000000)[0]


def look(folder):
    """The Place in the one Dolphin that runs the game."""
    with tempfile.TemporaryDirectory(dir=folder) as tmp:
        code = READER.replace("OUT", packfolder.windows(os.path.join(tmp, "memory")))
        out = subprocess.run(["powershell.exe", "-NoProfile", "-EncodedCommand",
                              base64.b64encode(code.encode("utf-16le")).decode()], capture_output=True, text=True, errors="replace")
        count = re.search(r"games (\d+)", out.stdout)
        if not count:
            raise SystemExit(f"can't read Dolphin's memory: {out.stderr.strip()[:300]}")
        if count[1] != "1":
            raise SystemExit("Homeland isn't running in Dolphin" if count[1] == "0" else "the game is open more than once")
        with open(os.path.join(tmp, "memory0"), "rb") as f:
            return Place(f.read())


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("mod", nargs="?")
    ap.add_argument("--move", action="store_true", help="take the person out of its other areas")
    ap.add_argument("--config", default=os.path.join(HERE, "..", "mods", "playtest.json"))
    args = ap.parse_args()
    with open(args.config) as f:
        config = json.load(f)
    spec = None
    if args.mod:
        with open(args.mod) as f:
            spec = json.load(f)
        if "says" not in spec:
            raise SystemExit(f"{spec['name']} is not a person: the mod has no \"says\"")

    first = look(config["folder"])
    time.sleep(0.5)
    here = look(config["folder"])
    if first.zone != here.zone or math.dist((first.x, first.z), (here.x, here.z)) > 0.05:
        raise SystemExit("the player is moving; stand still and try again")
    x, z = round(here.x, 2), round(here.z, 2)
    facing = round(round(here.facing / math.tau * 16) % 16 * math.tau / 16, 3)  # the game places people in 16 directions

    disc = tfh.Disc(config["iso"])
    raw = disc.src.dol_bytes(allbin.GROUP_TABLE, 4 * allbin.GROUP_COUNT)
    group = lambda g: struct.unpack_from(">HH", raw, 4 * g)  # noqa: E731
    area = precheck.Area(disc, script.worlds(disc), here.zone, group, {})
    print(f"area {here.zone}, at {x}, {z}, facing {math.degrees(facing):.0f} degrees")
    print("ground:", ", ".join(f"{h:.1f}" for h in area.height(x, z)) or "none")
    near = sorted((math.dist(p, (x, z)), who[1].replace("_", " ")) for who in area.people for p in area.places(who))
    if near:
        print(f"nearest: {near[0][1]}, {near[0][0]:.1f} away" + (" (that is very close)" if near[0][0] < 2.5 else ""))
    if not spec:
        return

    spot = {"at": [x, z], "facing": facing}
    others = [k for k in spec.get("people", {}) if int(k) != here.zone]
    spec["people"] = {**({} if args.move else spec.get("people", {})), str(here.zone): spot}
    # The trial goes beside the mod, for its pack.
    with tempfile.NamedTemporaryFile("w", dir=os.path.dirname(os.path.abspath(args.mod)), suffix=".json", delete=False) as f:
        json.dump(spec, f, indent=2)
        f.write("\n")
    try:
        said = io.StringIO()
        with contextlib.redirect_stdout(said):
            newcreature.make(disc, [f.name])
        os.chmod(f.name, os.stat(args.mod).st_mode & 0o777)
        os.replace(f.name, args.mod)
    except SystemExit as e:
        raise SystemExit(f"{spec['name']} can't be put here: {e}\n{args.mod} is unchanged")
    finally:
        if os.path.exists(f.name):
            os.remove(f.name)
    if re.search(rf"^zone {here.zone}: .* placed by script .*False", said.getvalue(), re.M):
        print("only in one of the game's modes: the other's script has no way to place people")
    print(f"{spec['name']} now stands here" + (f", and still in area {', '.join(others)}" if others and not args.move else ""))


if __name__ == "__main__":
    main()
