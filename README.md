# Homeland decompilation

A matching decompilation of **Homeland** (Chunsoft, 2005) for the Nintendo GameCube: C and C++ source
that compiles to the same bytes as the game. **Every function matches**, and the game built entirely from this
source boots and plays in Dolphin. What is left is making the code easier to read: some names are still
placeholders, and some code still uses raw offsets. The repository also has the
tools and text for an English translation, and tools for making mods.

It is built on [decomp-toolkit](https://github.com/encounter/decomp-toolkit) via
[dtk-template](https://github.com/encounter/dtk-template). You need your own copy of the game; there
is no game data here.

## Where to go

| To | Start with |
|---|---|
| build the game's binaries | [Building](#building), below |
| read the code, or find what does something in the game | [`docs/game/code_map.md`](docs/game/code_map.md) |
| change, name or clean up code | [`CONTRIBUTING.md`](CONTRIBUTING.md) and [`docs/guides/workflow.md`](docs/guides/workflow.md) |
| fix or extend the English translation, or build the English disc | [`translation/README.md`](translation/README.md) |
| make a mod | [Modding and translation tools](#modding-and-translation-tools), below |
| learn a file format | [`docs/disc_layout.md`](docs/disc_layout.md) |
| learn the online protocol | [`docs/game/network.md`](docs/game/network.md) |
| find anything else | [`docs/README.md`](docs/README.md), the index of all pages, and [`tools/README.md`](tools/README.md), the list of tools |

## Target

| Version | Disc | Notes |
|---------|------|-------|
| `GHEJ91`, the default | Japanese retail, **Rev 1** ([Redump 40960](http://redump.org/disc/40960/)), SHA-1 `5e74644701364263bdd016d2d54d25dee1436345` | Rev 0 has different binaries and isn't supported. |
| `GHEE91` | English fan translation "r3", made from that disc | The same code at the same addresses; only texts differ ([details](docs/game/code_scope.md#the-two-versions)). The English translation and the mods are made for this disc. |

SHA-1 of the five binaries:

| File | `GHEJ91` | `GHEE91` |
|------|----------|----------|
| `sys/main.dol` | `4a3f257d341ad579e3f0a182617adf322d4150a2` | `09172009944c6dd4e3678dc87cbc5a7c366347fd` |
| `files/start.rel` | `4ab2f62bb015510bd2b5e61b323b6e8618722c6d` | `8e169672fb16cc44a208f8b6cfda5cf4bad977ff` |
| `files/alone.rel` | `49c30e0715424d01b4796a51167fbd1df5a25f71` | `f1515edd344f14d37d23e8dfbce4cd447db22de2` |
| `files/client.rel` | `7622f673850bc896867966b73960fbf0599f5b18` | `facfb1527bb84c9eb4e8fa342387f24312b14355` |
| `files/server.rel` | `6363380dcec5d35f36d292fd920fc8902eb9d15d` | `7858f9b3ec59e6511ab37ed5eb2acb36fffd19dd` |

Code layout: `main.dol` holds the Dolphin SDK, MSL/runtime and network stack; game code lives in
four RELs — `start` (boot), `alone` (single player), `client` and `server` (online play).
Each REL links only against the DOL.

## Building

Requirements: Python 3.8+, [ninja](https://ninja-build.org/). On Linux/macOS, `wibo` is fetched
automatically to run the Windows compilers.

1. Place your disc image in `orig/GHEJ91/` (any of ISO / GCM / RVZ / NKit; create the folder if it isn't there).
   **Never commit game files** — `orig/` is gitignored.
2. `python3 configure.py`
3. `ninja`

The build splits the original binaries, relinks them, and verifies every output against
`config/GHEJ91/build.sha1`.

### The English r3 version

With the r3 disc in `orig/GHEE91/`:

```sh
python3 configure.py -v GHEE91 && ninja    # builds into build/GHEE91
python3 configure.py                       # go back to the default version
```

The translation and modding tools read this disc too, and need it as a plain ISO, `orig/GHEE91/homeland.iso`.

### Building entirely from source

The normal build takes what has no matching source from the original: five blocks of data and, in the r3
version, two units. The full-source build links our code for those two units as well, and is a test that the source
makes a whole, working game:

```sh
sh tools/linkall/regen.sh            # generate what it needs from your disc, then build (GHEE91 as argument: r3)
python3 configure.py && ninja        # go back to the normal build
```

Its files differ from the originals by design. [`docs/guides/full_source_build.md`](docs/guides/full_source_build.md)
says how to put them on a disc image and start it in Dolphin.

## Status

As of 2027-01-01, for `GHEJ91`, counting only byte-exact functions and fully matching units (data: 98.3% matched):

| Module | Code matched | Functions | Units complete |
|--------|-------------:|----------:|---------------:|
| `main.dol` | 100.00% | 3,976 / 3,976 | 462 / 467 |
| `start.rel` | 100.00% | 280 / 280 | 33 / 33 |
| `alone.rel` | 100.00% | 9,199 / 9,199 | 679 / 679 |
| `client.rel` | 100.00% | 4,361 / 4,361 | 380 / 380 |
| `server.rel` | 100.00% | 6,760 / 6,760 | 477 / 477 |
| **Total** | **100.00%** | **24,576 / 24,576** | **2,031 / 2,036** |

- **The matching build** reproduces all five binaries byte for byte, for both versions.
- **Five units aren't complete:** blocks of data without code. `GHEE91` has two more, because the translation
  overwrote bytes that the compiler makes ([`docs/guides/main_dol_status.md`](docs/guides/main_dol_status.md)).
- **The full-source build** of `GHEE91` was checked on 2027-01-01 from a fresh checkout: it boots in Dolphin, loads a save
  and plays (talking, menus, walking between areas). Fights, saving and online play weren't tried that day.
- **The libraries match too:** the Dolphin SDK, the C runtime, MusyX and the AVE-TCP network stack
  ([index](docs/README.md#the-libraries)).
- **Matching, but probably not the original's text:** a few functions match only with unnatural forms. They are marked
  `MATCHING FORM` in the source and listed in [`docs/guides/workflow.md`](docs/guides/workflow.md).
- **Names:** a naming pass over functions, files, data labels and struct fields finished on 2026-12-25. Most names
  are descriptive, not the original ones (see below).

After `ninja`, `python3 tools/progress.py` prints these numbers for your build. Recorded snapshots are in
`progress/history.json`.

## Modding and translation tools

Each tool explains itself at the top of its file. They read your disc image of the English r3
version and write a new one or a test folder; the original isn't changed. Those that draw or build pictures and models need
numpy and Pillow, and some need scipy.

- **Translation:** the text is in [`translation/`](translation/README.md), and one command builds the English disc.
  The name-entry keyboard picture, the movies and the network setup program aren't translated.
- **Looking inside the disc:** list and extract the files of `all.bin`, unpack COMP files, export and import
  textures (`tpl.py`), and turn event scripts into text and back (`script.py`).
- **Models:** export creature and player-character models to glTF for Blender and put new ones in their
  place (`tfh_gltf.py`, `mods.py`).
- **Items, monsters and shops:** list them as tables and change them (`gamedata.py`).
- **New things beside the original ones:** creatures and talking townspeople (`newcreature.py`), areas
  (`area.py`), and a mascot and accessories (`mascot.py`, `accessories.py`). `modcode.py` adds compiled C++ to a module for the mods that need it.
- **Giving mods to others:** `modpatch.py` makes one file without any of the game's data, which puts the modpack
  together from the player's own disc.
- **Trying a mod:** `playtest.py` starts it in Dolphin without writing a disc; it was made for Dolphin on
  Windows with the repository in WSL.

A mod is a folder with a `mod.json`; each tool's description has its part of that file. Mods live in `mods/`,
which git ignores, so the repository has no example mods. [`docs/disc_layout.md`](docs/disc_layout.md) describes
what each tool does to the game, what was tried in the game and what is still open.

Online, everybody in a world needs the same build, and the host turns others away. This was tried with one
host and two players on one PC.

`msserver.py` and `psserver.py` are test servers for checking our reading of the protocol, not servers for
play; for one, see the server described in [`docs/game/network.md`](docs/game/network.md#history-of-online-play).

## How this decompilation is made

This project is developed by one person working with AI coding agents (Claude, via Claude Code).
The agents write most of the source, tools and documentation, and most commits are co-authored
by Claude. We say so plainly because it matters to how much you can trust the result, and to
what the decompilation community expects.

What keeps the output honest:

- **The compiler is the judge.** A function counts only when the original compiler (MWCC
  GC/2.6) turns our source into the same bytes. objdiff scores every function, and a unit
  is linked from source only when all of it matches.
- **Every landing passes the gate.** `tools/gate.py` rebuilds, requires all five binaries to
  match their SHA-1 byte for byte, and rejects any change that makes a function worse.
- **No fake matches.** Code that exists only to steer the compiler, and does nothing, is not
  accepted (see `docs/guides/workflow.md`). Automated rewrites of non-matching functions are reviewed
  for changes in behaviour before they land.
- **The full-source build runs.** Linking every unit that has source from it, tried with the r3 version,
  produces a game that boots and plays in Dolphin.
- **Names are only as good as their evidence.** Some come from strings in the game, SDK headers,
  RTTI, outside symbol names and other evidence. Most were chosen to describe what the code does, and names
  an agent inferred from behaviour alone may be wrong; corrections are welcome. Some data labels
  and fields, and a few functions, still have placeholder names (`lbl_`, `unk`, `fn_`).
- **No outside code without a licence**, and never any game data.

Rules for agents working in this repository are in [`AGENTS.md`](AGENTS.md). Contributions are
welcome whether or not you use AI tools; the same gate applies to everyone.

## Layout

| Path | What is there |
|---|---|
| `src/`, `include/` | The decompiled source. [`docs/game/code_map.md`](docs/game/code_map.md) says which files hold which game systems; [`docs/game/code_index.md`](docs/game/code_index.md) lists every file |
| `config/GHEJ91/` | `config.yml`, `build.sha1`, and each module's `symbols.txt` and `splits.txt`, which serve both versions |
| `config/GHEE91/` | `config.yml` and `build.sha1` of the r3 version |
| `configure.py` | The list of units and compiler flags; writes the ninja build |
| `docs/` | The documentation ([index](docs/README.md)) |
| `tools/` | Tools for building, matching, translating and modding ([list](tools/README.md)) |
| `translation/` | The English text |
| `progress/` | The history of the matching numbers |
| `orig/GHEJ91/`, `orig/GHEE91/` | Where your disc images go (ignored by git) |
| `build/` | Everything generated, such as the original's disassembly in `build/GHEJ91/<module>/asm/` (ignored by git) |
| `mods/` | Your mods (ignored by git) |

## Credits

- [mvit/homeland](https://github.com/mvit/homeland) (CC0): another decompilation of the Japanese version.
  The SHA-1s of the `GHEJ91` binaries come from it, and commits that port work from it say which functions.
- [zeroz41/pso-decomp](https://github.com/zeroz41/pso-decomp) (MIT, copyright (c) 2026 zeroz41 and
  all pso-decomp contributors): Phantasy Star Online uses the same network library. Some functions in
  `src/avetcp` are based on its `middleware/avetcp`, partly by way of mvit/homeland; the licence is in
  [`docs/licenses/pso-decomp-MIT.txt`](docs/licenses/pso-decomp-MIT.txt).
