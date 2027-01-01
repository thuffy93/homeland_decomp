# Homeland decompilation

A matching decompilation of **Homeland** (Chunsoft, 2005) for the Nintendo GameCube,
built on [decomp-toolkit](https://github.com/encounter/decomp-toolkit) via
[dtk-template](https://github.com/encounter/dtk-template) (see `docs/dtk-template.md`).

**Every function matches**, and the game built entirely from this source boots and plays in Dolphin. What is
left is making the code easier to read: many names are still placeholders, and some code still uses raw offsets.

## Target

| Version | Disc ID | Notes |
|---------|---------|-------|
| English fan translation "r3" | `GHEE91` rev 1 | Current target. Patched from Japanese retail (`GHEJ91`); two units can't match, because the translation patch overwrote bytes in them (`docs/main_dol_status.md`). |

| File | SHA-1 |
|------|-------|
| `sys/main.dol` | `09172009944c6dd4e3678dc87cbc5a7c366347fd` |
| `files/start.rel` | `8e169672fb16cc44a208f8b6cfda5cf4bad977ff` |
| `files/alone.rel` | `f1515edd344f14d37d23e8dfbce4cd447db22de2` |
| `files/client.rel` | `facfb1527bb84c9eb4e8fa342387f24312b14355` |
| `files/server.rel` | `7858f9b3ec59e6511ab37ed5eb2acb36fffd19dd` |

Code layout: `main.dol` holds the Dolphin SDK, MSL/runtime and network stack; game code lives in
four RELs — `start` (boot), `alone` (single player), `client` and `server` (online play).
Each REL links only against the DOL.

## Building

Requirements: Python 3.8+, [ninja](https://ninja-build.org/). On Linux/macOS, `wibo` is fetched
automatically to run the Windows compilers.

1. Place your disc image in `orig/GHEE91/` (any of ISO / GCM / RVZ / NKit).
   **Never commit game files** — `orig/` is gitignored.
2. `python3 configure.py`
3. `ninja`

The build splits the original binaries, relinks them, and verifies every output against
`config/GHEE91/build.sha1`.

To work on the decompilation, start with [`docs/workflow.md`](docs/workflow.md): how units,
shared sources and the landing gate (`python3 tools/gate.py`) work, and which tools exist.

## Status

As of 2027-01-01 (`a4ead50b`), counting only byte-exact functions and fully matching units (data: 98.3% matched):

| Module | Code matched | Functions | Units complete |
|--------|-------------:|----------:|---------------:|
| `main.dol` | 100.00% | 3,976 / 3,976 | 460 / 467 |
| `start.rel` | 100.00% | 280 / 280 | 33 / 33 |
| `alone.rel` | 100.00% | 9,199 / 9,199 | 679 / 679 |
| `client.rel` | 100.00% | 4,361 / 4,361 | 380 / 380 |
| `server.rel` | 100.00% | 6,760 / 6,760 | 477 / 477 |
| **Total** | **100.00%** | **24,576 / 24,576** | **2,029 / 2,036** |

- The matching build reproduces all five binaries byte for byte.
- **Full-source build:** `tools/linkall/regen.sh` links every object from source, including the seven units
  that aren't Matching (data the sources don't define is copied from your disc). Checked on 2027-01-01 from a
  fresh checkout: the result boots in Dolphin, loads a save and plays (talking, menus, walking between areas);
  fights, saving and online play weren't tried that day. `python3 configure.py && ninja` goes back to the
  matching build. See `docs/full_source_build.md`.
- The Dolphin SDK, MSL/runtime and MusyX libraries are matched (see `docs/sdk.md`,
  `docs/runtime.md`, `docs/musyx.md`), and so is all of the AVE-TCP network stack (`docs/avetcp.md`).
- **Not Matching, and staying so:** two units whose bytes the translation patch overwrote
  (`docs/main_dol_status.md`) and five data blocks without code.
- Eight functions match only with forms that are probably not the original's text. They are marked
  `MATCHING FORM` in the source and listed in `docs/workflow.md`.
- Techniques that closed functions are in `docs/permuter.md`.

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
  accepted (see `docs/workflow.md`). Automated rewrites of non-matching functions are reviewed
  for changes in behaviour before they land.
- **The full-source build runs.** Linking every unit from source, including the few that can't
  match, produces a game that boots and plays in Dolphin.
- **Names are only as good as their evidence.** Many functions and fields still have
  placeholder names (`fn_`, `unk_`, `lbl_`). Names come from strings in the game, SDK headers,
  RTTI and other evidence; names an agent inferred from behaviour alone may be wrong, and
  corrections are welcome.
- **No outside code without a licence**, and never any game data.

Rules for agents working in this repository are in [`AGENTS.md`](AGENTS.md). Contributions are
welcome whether or not you use AI tools; the same gate applies to everyone.

## Modding

`tools/` can also change the game: replace models, and add creatures, people to talk to, shops, bosses, areas,
accessories, a mascot, and C++ code. A mod is a folder with a `mod.json`; `tools/playtest.py MOD.json...` runs
mods in Dolphin without making a new disc. You need your own disc image, and no mods or game files are
included. [`docs/disc_layout.md`](docs/disc_layout.md) has the file formats, the list of tools and what was
tried in the game; each tool's description has its part of `mod.json`.

Online, everybody in a world needs the same build, and the host turns others away. This was tried with one host
and one player on one PC. The added mascot and accessories only work in solo play so far.

## Progress

After `ninja`, `python3 tools/progress.py` prints matched code, functions and complete units per
module (`--units` lists the complete units). To log a commit, build it and run
`python3 tools/progress.py --record`; this updates `progress/history.json`, which is committed.
`--export DIR` writes `history.csv`, `modules.csv` and `units.csv` for the dashboard.

## Layout

- `config/GHEE91/` — `config.yml`, plus per-module `symbols.txt` / `splits.txt`
- `src/`, `include/` — decompiled source (as it's written). [`docs/code_map.md`](docs/code_map.md) says which files hold which game systems; [`docs/code_index.md`](docs/code_index.md) lists every file
- `build/GHEE91/<module>/asm/` — generated disassembly for reference / decomp.me

## Credits

- [mvit/homeland](https://github.com/mvit/homeland) (CC0): a decompilation of the Japanese version
  (GHEJ91). Commits that port work from it say which functions.
- [zeroz41/pso-decomp](https://github.com/zeroz41/pso-decomp) (MIT, copyright (c) 2026 zeroz41 and
  all pso-decomp contributors): Phantasy Star Online uses the same network library. Some functions in
  `src/avetcp` are based on its `middleware/avetcp`, partly by way of mvit/homeland; the licence is in
  [`docs/licenses/pso-decomp-MIT.txt`](docs/licenses/pso-decomp-MIT.txt).
