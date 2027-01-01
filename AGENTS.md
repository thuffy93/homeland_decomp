# Notes for AI agents

This repository is a matching decompilation of Homeland (GameCube), worked on mostly by AI agents under
one maintainer. Every function matches; the work now is names, clarity, documentation and tools, and it has
to keep every byte the same. Read [`docs/guides/workflow.md`](docs/guides/workflow.md) before changing code:
it explains units, shared sources, the tools, and how to land work. This file has the map, the commands, the
traps, and the rules that matter most.

## Where things are

- `src/`, `include/`: the source. `src/game/` is `main.dol`'s game code; `src/start/`, `alone/`, `client/`
  and `server/` are the four REL modules; `src/shared/<system>/` is compiled into several of them;
  `avetcp/`, `dolphin/`, `hvqm4/`, `musyx/`, `MSL_C/` and others are libraries.
- **To find code**, start with [`docs/game/code_map.md`](docs/game/code_map.md) (by game system), then grep
  [`docs/game/code_index.md`](docs/game/code_index.md) (one line per file).
- `config/GHEJ91/`: `symbols.txt` and `splits.txt` of every module, for both versions. `config/GHEE91/` has
  only its `config.yml` and `build.sha1`.
- `configure.py`: the list of units, their flags, and which are `Matching`.
- `tools/`: see [`tools/README.md`](tools/README.md). `docs/`: see [`docs/README.md`](docs/README.md).
- `orig/<version>/` (the user's game files) and `build/` are ignored by git. The original's disassembly is in
  `build/GHEJ91/asm/` (main.dol) and `build/GHEJ91/<module>/asm/`.

## Commands

Run them from the repo root.

| Command | Does | Success looks like |
|---|---|---|
| `python3 configure.py && ninja` | Builds the Japanese version, GHEJ91 (the default) | `5 files OK`, then the progress numbers |
| `python3 tools/gate.py --save-baseline` | Keeps the current scores to compare with; run it after a good build, before your first change | `baseline saved` |
| `python3 tools/gate.py` | Rebuilds, checks the SHA-1s and that no function got worse | `sha1: 5/5 OK`, `0 down`, `GATE: PASSED` |
| `python3 configure.py -v GHEE91 && python3 tools/gate.py --version GHEE91` | The same for the English r3 version | the same; then run `python3 configure.py` to go back |
| `python3 tools/permuter/fs.py <module> <Unit> [function]` | Rebuilds one unit and scores its functions; with a function, shows the differences | `100.0` on every line |
| `python3 tools/codemap.py` | Rewrites `code_index.md` after files or their header comments change | `--check` exits with 0 |
| `sh tools/linkall/regen.sh` | The full-source build; `python3 configure.py && ninja` goes back | `link-all build links` |

## Which page for which task

| Task | Read |
|---|---|
| Change, name or clean up code | [workflow.md](docs/guides/workflow.md); renaming tools: [tools/codegen/README.md](tools/codegen/README.md#renaming) |
| A function stopped matching | [permuter.md](docs/guides/permuter.md) |
| Every function is 100% but a SHA-1 is wrong | [weak_vtables.md](docs/guides/weak_vtables.md) |
| Edit `symbols.txt` or `splits.txt` | [symbols.md](docs/dtk/symbols.md), [splits.md](docs/dtk/splits.md) |
| The two versions, or where library code came from | [code_scope.md](docs/game/code_scope.md) |
| The full-source build | [full_source_build.md](docs/guides/full_source_build.md) |
| Translation | [translation/README.md](translation/README.md) |
| Mods and file formats | [disc_layout.md](docs/disc_layout.md) |
| Online protocol | [network.md](docs/game/network.md), [protocol_ps.md](docs/game/protocol_ps.md) |

## Traps

- **Two versions, one tree.** `build.ninja` is for the version configured last. The gate fails if it checks the
  other one, and `fs.py`, `progress.py` and most matching tools only read `build/GHEJ91`. Texts that differ are
  written `R3_TEXT("日本語", "English")` (`include/game/R3Text.h`), or in a few places under
  `#ifdef VERSION_GHEE91`: keep both, and both sizes.
- **Flags and prefix headers are part of the match.** Game code needs the precompiled `include/prefix*.pch++`,
  and libraries have their own compiler versions and flags, all set in `configure.py`. Don't compile by hand
  with guessed flags; build the object with ninja.
- **One source, several modules.** Most files in `src/shared/` are built two or three times with
  `-DMODULE_ALONE`, `-DMODULE_CLIENT` or `-DMODULE_SERVER`. Check every module after an edit.
- **File names are in the symbols.** A static initializer is called `__sinit_<file>_cpp`, and `symbols.txt` has
  to agree. Rename units with `tools/units/rename_unit.py`; it refuses shared sources, so don't rename those
  casually.
- **100% doesn't prove the data or the relocations.** objdiff ignores which symbol a function refers to, so it
  can use the wrong string or callee and still score 100%. Only the SHA-1s prove it.
- **The gate only covers the build.** Some tools open sources by path (`tools/script.py` and `tools/mods.py`
  read files in `src/shared/`), and docs name files too. After moving or renaming one, grep `tools/` and `docs/`.
- **Generated files:** don't edit `docs/game/code_index.md`, `docs/game/protocol_ps.md`,
  `include/game/ScriptBuiltinCallees.h` (`configure.py` rewrites it), `src/linkall/*_auto.s`, `*_alias.s` or
  anything in `build/`. The data tables "generated by data2c" are the opposite: they were edited afterwards, so
  don't regenerate them.
- **Line endings.** Git stores LF. With `core.autocrlf=true`, as on the maintainer's machine, files are CRLF on
  disc: match strings accordingly, and don't leave a file with mixed endings. Sources are UTF-8; the build
  converts them to Shift-JIS.

## What counts as done

- A function is done only when objdiff scores it 100% (`build/GHEJ91/report.json`, rewritten by every `ninja`).
  Check scores there or with `tools/permuter/fs.py`; don't claim a match from compiler output alone.
- A unit is flipped to `Matching` only when every function and section matches, and the full build still
  reproduces all five binaries.

## Landing

- Run `python3 tools/gate.py` before every commit. Land only if it passes: 5/5 SHA-1 OK and no function scoring
  lower than the baseline. If you have the r3 files, check GHEE91 too when a change touches a text, a shared
  header or `configure.py`.
- Never modify the gate, `config/*/build.sha1`, objdiff, or the compilers to make work pass. If the checker
  seems wrong, stop and report it.
- Work in your own git worktree and branch; land with `git merge --ff-only`. Other sessions may be editing
  `main` at the same time: stage only your own changes, and never restore whole files such as `configure.py` or
  `symbols.txt` from a snapshot.

## Source rules

- **No fake matches.** No do-nothing code, dead stores or meaningless casts added only to steer the compiler. If
  a function only matches that way, leave it NonMatching and record what was tried in its `NONMATCHING` comment.
- **Unused locals that size the frame are allowed, within limits.** MWCC keeps a stack slot for every declared
  local, so a frame or stack offsets that are too big show the original declared something the optimizer dropped.
  You may declare unused locals to reproduce that, but only when the frame size or offsets show the gap. Never add
  statements, stores or calls for it. Name them plainly (`unused0`) and comment why (`/* sizes the original frame */`).
- **Keep behaviour.** Automated rewrites (statement swaps, tricks.py, rsearch.py) can change what non-matching
  code does. Review every kept change in a function that isn't exact yet.
- **Don't force data.** No new `.data`/`.rodata` objects the original doesn't have.
- Prefer file-local fixes to shared-header changes; a header change moves code in many units.
- **Write constants inline.** Use `printf("text")` and `x * 0.5f`, not `printf(lbl_...)` or an `extern f32 lbl_...`,
  wherever the string or float sits in the unit's own pool. Keep the extern only when the original really loads a
  pointer variable, or the data belongs to another unit or binary. If so, say which in a comment. For data-table
  units, `tools/codegen/inline_strings.py` does this.

## Names, outside material and writing

- Use a real name only with evidence: game strings, RTTI, SDK headers, a symbol map, or a clear match with a known
  library. Say where it came from in the commit message. Otherwise keep the placeholder (`fn_`, `unk_`, `lbl_`), or
  pick a plainly descriptive name and don't present it as original.
- Never commit game data: no ISO, `.dol`, `.rel`, or anything under `orig/`.
- Import outside source code only if its licence allows it (CC0, MIT or similar). Code with no licence is out,
  however useful. State in the commit message where outside symbol names came from.
- Commit messages say what changed and why, plainly. Record dead ends where the next person will look: in the
  unit's `NONMATCHING` comment or the matching `docs/` page.
