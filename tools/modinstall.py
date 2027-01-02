#!/usr/bin/env python3
"""Puts a modpack made by tools/modpatch.py together from a player's own disc.

This is the program inside a modpack's .pyz, so it needs nothing but Python 3.8 or newer:

    python PACK.pyz                     asks for the disc
    python PACK.pyz DISC.iso [FOLDER]   FOLDER gets the files (600 MB); beside the .pyz if left out

The disc is only read. The pack holds pack.json and new.bin. In pack.json each changed
file has its parts in order: [source, from, length] is a piece of something on the
player's disc, [length] the next bytes of new.bin. A source is a file of the disc, an
entry of all.bin (a number), or the unpacked contents of one ("u" and the number).
"""

import hashlib
import json
import os
import shutil
import subprocess
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import allbin  # noqa: E402
import packfolder  # noqa: E402
import tfh  # noqa: E402
from comp import compress, decompress  # noqa: E402

FORMAT = 1
IMAGES = {b"RVZ\1": "an RVZ", b"WIA\1": "a WIA", b"CISO": "a CISO", b"WBFS": "a WBFS", b"\1\xc0\x0b\xb1": "a GCZ"}


class Problem(Exception):
    """Something the player can do something about."""


def sha1(data):
    return hashlib.sha1(data).hexdigest()


def open_disc(path):
    """The player's disc, if it is an image of the game at all."""
    if not os.path.isfile(path):
        raise Problem(f"There is no file {path}")
    with open(path, "rb") as f:
        head = f.read(0x20)
    if head[:4] in IMAGES:
        raise Problem(f"This is {IMAGES[head[:4]]} file. In Dolphin, right-click the game, choose Convert File "
                      "and make an ISO of it, then use that.")
    if head[0x1C:] != b"\xc2\x33\x9f\x3d" or head[:3] != b"GHE":
        raise Problem("This is not a disc image (.iso) of Homeland.")
    try:
        return tfh.Disc(path)
    except (SystemExit, Exception) as e:
        raise Problem(f"This disc image can't be read ({e}). Is it complete?")


def check_disc(disc, base):
    """Stops unless the files the pack is made from are the ones it was made with."""
    files = disc.src.fst_files()
    wrong = []
    for name, (size, digest) in base["files"].items():
        if name == "main.dol":
            good = sha1(disc.src.dol) == digest
        elif name not in files or files[name][2] != size:
            good = False
        else:
            h, at, left = hashlib.sha1(), files[name][1], size
            while left:
                data = disc.src._read(at, min(left, 1 << 24))
                if not data:
                    break
                h.update(data)
                at += len(data)
                left -= len(data)
            good = h.hexdigest() == digest
        if not good:
            wrong.append(name)
    if wrong:
        raise Problem(f"This is not the disc the modpack is for: it needs {base['name']}, without changes. "
                      f"Different here: {', '.join(wrong)}.")


class Sources:
    """What the parts of a pack are taken from."""

    def __init__(self, disc):
        self.disc, self.files, self.kept = disc, disc.src.fst_files(), {}

    def __getitem__(self, name):
        if name not in self.kept:
            if isinstance(name, int):
                data = self.disc.entry(name)
            elif name == "main.dol":
                data = self.disc.src.dol
            elif name[0] == "u" and name[1:].isdigit():
                data = decompress(self.disc.entry(int(name[1:])))
            else:
                data = self.disc.src._read(*self.files[name][1:])
            self.kept[name] = bytes(data)
        return self.kept[name]


def put_together(disc, pack, new):
    """(entries, files) as tools/newcreature.py made them."""
    sources, entries, files, at = Sources(disc), {}, {}, 0
    for item in pack["changed"]:
        out = bytearray()
        for part in item["parts"]:
            if len(part) == 1:
                out += new[at:at + part[0]]
                at += part[0]
            else:
                name, start, size = part
                out += sources[name][start:start + size]
        data = compress(bytes(out)) if item.get("pack") else bytes(out)
        if sha1(data) != item["sha1"]:
            raise Problem(f"{item['name']} came out wrong. Is the download complete?")
        (entries if isinstance(item["name"], int) else files)[item["name"]] = data
    if at != len(new):
        raise Problem("The modpack is damaged. Is the download complete?")
    return entries, files


def install(disc, iso, pack, new, folder):
    mark = os.path.join(folder, "modpack.txt")
    if os.path.isdir(folder) and os.listdir(folder) and not os.path.exists(mark):
        raise Problem(f"The folder {folder} has other files in it. Choose another one.")
    print("Checking the disc...")
    check_disc(disc, pack["base"])
    print("Putting the changed files together...")
    entries, files = put_together(disc, pack, new)
    os.makedirs(folder, exist_ok=True)
    here = os.path.join(folder, "all.bin")
    free = shutil.disk_usage(folder).free + (os.path.getsize(here) if os.path.exists(here) else 0)
    if free < disc.src.allbin_size + (64 << 20):
        raise Problem("There is not enough room on that drive: the modpack needs 600 MB.")
    with open(mark, "w") as f:
        f.write("Not finished\n")
    print("Writing the folder...")
    offsets = packfolder.write_all(disc, entries, here)
    packfolder.write_files(disc, folder, iso, offsets, files, pack["name"])
    packfolder.check(disc, folder, offsets, entries, files)
    with open(mark, "w") as f:
        f.write(f"{pack['name']}\nNumber for online play: {pack['number'] or 'none'}\n")


WINDOW = """[Console]::OutputEncoding = [Text.Encoding]::UTF8
Add-Type -AssemblyName System.Windows.Forms
$d = New-Object System.Windows.Forms.OpenFileDialog
$d.Title = 'Choose your disc image of Homeland'
$d.Filter = 'Disc image (*.iso;*.gcm)|*.iso;*.gcm|All files|*.*'
if ($d.ShowDialog() -eq 'OK') { $d.FileName }"""


def ask():
    """A file chosen by the player, in a window if there can be one."""
    title = "Choose your disc image of Homeland"
    print(title + ".")
    try:
        if sys.platform == "win32":
            path = subprocess.run(["powershell", "-NoProfile", "-STA", "-Command", WINDOW], check=True,
                                  stdout=subprocess.PIPE).stdout.decode("utf-8")
        else:
            import tkinter
            from tkinter import filedialog
            root = tkinter.Tk()
            root.withdraw()
            path = filedialog.askopenfilename(title=title, filetypes=[("Disc image", "*.iso *.gcm"), ("All files", "*")])
            root.destroy()
    except Exception:  # no window system, or a Python without it
        try:
            path = input("Drag it here, or type where it is, and press Enter: ")
        except EOFError:
            path = ""
    return path.strip("\ufeff \r\n\"'")


def main():
    args, asked = [a for a in sys.argv[1:] if a], False
    sys.stdout.reconfigure(errors="replace")
    if len(args) > 2 or args[:1] in (["-h"], ["--help"]):
        raise SystemExit(__doc__)
    here = os.path.abspath(sys.argv[0])
    try:
        try:
            with zipfile.ZipFile(here) as z:
                pack, new = json.loads(z.read("pack.json")), z.read("new.bin")
        except (OSError, KeyError, zipfile.BadZipFile) as e:
            raise Problem(f"The modpack can't be read ({e}). Is the download complete?")
        if pack["format"] != FORMAT:
            raise Problem("This modpack was made for another version of the installer.")
        print(f"{pack['name']}\nfor {pack['base']['name']}\n")
        if not args:
            asked = True
            args = [ask()]
            if not args[0]:
                raise Problem("No disc image was chosen.")
        iso = os.path.abspath(args[0])
        folder = os.path.abspath(args[1] if len(args) > 1 else os.path.splitext(here)[0])
        install(open_disc(iso), iso, pack, new, folder)
        print(f"\nDone. In Dolphin, choose File > Open and open\n  {os.path.join(folder, 'homeland.json')}")
        print("Leave your disc image where it is: the game still needs it.")
        if pack["number"]:
            print(f"To play together online, everybody needs the modpack with this number: {pack['number']}")
        code = 0
    except Problem as e:
        print(f"\n{e}")
        code = 1
    except OSError as e:
        print(f"\nA file can't be read or written: {e}")
        code = 1
    if asked and "MODPACK_BAT" not in os.environ:  # Install.bat waits itself
        input("\nPress Enter to close this.")
    sys.exit(code)


if __name__ == "__main__":
    main()
