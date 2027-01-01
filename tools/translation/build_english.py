#!/usr/bin/env python3
"""Build the English Homeland disc from the original GHEE91 (r3) image.

Runs the whole translation pipeline with the data in translation/:

  1. scripts      tools/cndy.py insert                   translation/scripts.tsv
  2. code text    tools/translation/relstr.py insert     code/cities/game/chat.tsv
                  (main.dol + RELs, incl. the balloon-font ASCII and
                  lower-case keyboard patches)
  3. banners      tools/banner.py batch                  translation/banners.tsv
  4. map labels   tools/translation/maplabels.py apply   translation/maplabels.tsv
  5. UI labels    tools/translation/uitext.py apply      translation/uilabels.tsv
  6. font         tools/translation/balloonfont.py       (on top of step 5's 15175.tpl)
  7. disc         tools/allbin.py build-iso

Usage:
  tools/translation/build_english.py OUT.iso [--iso ISO] [--work DIR] [--keep]

Needs Python with numpy, Pillow and scipy (for the texture steps). Takes a
few minutes; most of it is re-encoding the map tiles and writing the disc.
"""

import argparse
import os
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TOOLS = os.path.join(ROOT, "tools")
TR = os.path.join(ROOT, "translation")
DEFAULT_ISO = os.path.join(ROOT, "orig", "GHEE91", "homeland.iso")
MODULES = ("start.rel", "alone.rel", "client.rel", "server.rel", "main.dol")


def run(step, *args):
    t = time.time()
    print(f"[{step}] ...", flush=True)
    r = subprocess.run([sys.executable, *args], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit(f"[{step}] failed")
    last = [l for l in r.stdout.strip().splitlines() if l][-1:] or [""]
    print(f"[{step}] {last[0]}  ({time.time() - t:.0f}s)", flush=True)


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("out")
    p.add_argument("--iso", default=DEFAULT_ISO)
    p.add_argument("--work", help="working directory (default: a temporary one)")
    p.add_argument("--keep", action="store_true", help="keep the working directory")
    a = p.parse_args()

    iso = os.path.abspath(a.iso)
    if not os.path.exists(iso):
        raise SystemExit(f"{iso}: no such disc image")
    work = os.path.abspath(a.work) if a.work else tempfile.mkdtemp(prefix="homeland-en-")
    repl, mods, ui = (os.path.join(work, d) for d in ("repl", "modules", "ui"))
    for d in (repl, mods, ui):
        os.makedirs(d, exist_ok=True)
    t0 = time.time()
    try:
        tool = lambda name: os.path.join(TOOLS, name)  # noqa: E731
        run("scripts", tool("cndy.py"), "insert", os.path.join(TR, "scripts.tsv"), repl, "--iso", iso)
        run("code text", tool("translation/relstr.py"), "insert", os.path.join(TR, "code.tsv"), mods,
            "--add", os.path.join(TR, "cities.tsv"), "--add", os.path.join(TR, "game.tsv"),
            "--add", os.path.join(TR, "chat.tsv"), "--iso", iso)
        run("banners", tool("banner.py"), "batch", os.path.join(TR, "banners.tsv"), repl, "--iso", iso)
        run("map labels", tool("translation/maplabels.py"), "apply", os.path.join(TR, "maplabels.tsv"), repl, "--iso", iso)
        run("UI labels", tool("translation/uitext.py"), "apply", os.path.join(TR, "uilabels.tsv"), ui, "--iso", iso)
        for f in os.listdir(ui):
            shutil.copy(os.path.join(ui, f), repl)
        run("font", tool("translation/balloonfont.py"), repl, "--base", os.path.join(ui, "15175.tpl"), "--iso", iso)
        files = []
        for m in MODULES:
            path = os.path.join(mods, m)
            if os.path.exists(path):
                files += ["--file", f"{m}={path}"]
        run("disc", tool("allbin.py"), "--iso", iso, "build-iso", repl, os.path.abspath(a.out), *files)
    finally:
        if not a.keep and not a.work:
            shutil.rmtree(work, ignore_errors=True)
    print(f"done in {time.time() - t0:.0f}s: {a.out}")


if __name__ == "__main__":
    main()
