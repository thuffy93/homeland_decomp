# How this repo works

A guide for anyone (human or agent) picking up the decompilation. `README.md` covers
building; this page covers the day-to-day loop: what the pieces are, how to make a
function match, how to land it, and which tools exist. Details live in the linked pages.

**Every function has matched since 2026-12-25** (`f6f054c5`). The matching steps below still apply
when you clean up a source file, replace a `MATCHING FORM` or rename something: the result has to
keep every function exact. Two units stay NonMatching in the English r3 version only
([main_dol_status.md](main_dol_status.md)).

## The pieces

- **Two versions:** `GHEJ91`, the Japanese retail disc (Rev 1), is the default. `GHEE91`, the English fan
  translation r3, is the same but for some texts; build it with `python3 configure.py -v GHEE91 && ninja`. The
  source writes such a text as `R3_TEXT("日本語", "English")` (`include/game/R3Text.h`); r3 filled the rest of the
  slot with zeros, so the English often ends in `\0`s that keep the size.
  Where r3's text runs over into the next object, the source uses `#ifdef VERSION_GHEE91` instead. `build.ninja` is for the version configured
  last, and the matching tools read `build/GHEJ91`: go back with `python3 configure.py` when you are done.
  See [code_scope.md](../game/code_scope.md#the-two-versions).
- **Five binaries:** `main.dol` (game core, SDK, runtime, MusyX, network stack), `start.rel`
  (boot and title), and three game modules that share most of their code:
  `alone.rel` (offline), `client.rel` (online client) and `server.rel` (the built-in host).
- **Units:** `config/GHEJ91/<module>/splits.txt` cuts each binary into translation units;
  `symbols.txt` names every symbol. They serve both versions. `configure.py` lists each unit as
  `Object(Matching | NonMatching, "<module>/<Unit>.cpp", ...)`. A **Matching** unit is linked
  from our compiled object; a NonMatching one is linked from the original's split asm, so
  the build always reproduces the original binaries byte for byte.
- **Shared sources:** the same class usually appears in two or three modules.
  `Object(..., source="shared/<folder>/X.cpp")` compiles one source for each module, with
  `-DMODULE_ALONE`, `-DMODULE_CLIENT` or `-DMODULE_SERVER`. Some units are thin wrappers
  (`src/alone/unk_X.cpp` containing `#include "shared/<folder>/Y.cpp"`). A change to a shared
  source affects every module that builds it: check all of them.
- **Prefix headers:** game code is compiled with a precompiled prefix
  (`include/prefix.pch++`, and `prefix_rel.pch++` for RELs). It reproduces the per-unit
  header statics (`COLOR_*`, `VEC*_ZERO`, and the REL-only `sUnkRelPrefixData`), so nothing
  matches without it. REL units that lack the extra static use `cflags_rel_bare`.
- **Compiler:** MWCC GC/2.6, `-O4,s -inline on -fp_contract off -RTTI on`. Some units carry
  their own pragmas or flags; follow what the surrounding code does.
- **Progress:** `build/GHEJ91/report.json` (objdiff) scores every function. A function counts
  only at 100%; a unit counts as complete only when it is Matching and every section matches.

## Making a function match

1. Find what isn't exact: `report.json` lists every function's score. After a source change
   that should be none; `tools/gate.py` names the functions that got worse.
2. Read the unit's header comment first. A `NONMATCHING` or `MATCHING FORM` comment records what was tried.
3. Compare with `python3 tools/permuter/fs.py <module> <Unit> [function]` (left: original,
   right: ours).
   `python3 tools/permuter/regdiag.py <module> <Unit> <function>` says what kind of miss it
   is and hints at the usual cause.
4. Try known source tricks. `tools/permuter/ptry.py <source> 'old' 'new'` scores an edit in
   every module without touching the tree (`|||` separates alternatives).
   `tools/permuter/tricks.py <source-regex>` tries the whole trick library on every
   non-exact function in parallel. `docs/guides/permuter.md` lists the tricks, explains how MWCC
   allocates registers and stack slots, and gives the decomp-permuter recipe for the rest.
5. When every function of a unit is at 100%, flip it: change `NonMatching` to `Matching` in
   `configure.py`, run `python3 configure.py`, and delete the unit's `NONMATCHING` comment.
   objdiff ignores relocations and data order, so 100% everywhere can still fail the
   checksum. `docs/guides/weak_vtables.md` covers the usual causes: weak copies, RTTI order, and
   data owned by the wrong unit.
   The same gap hides behaviour bugs in units that are still NonMatching: a function at
   100% there can name the wrong string, global or callee. PlayerLevelUpLine scored 100%
   with its mind and agility strings swapped (b0603b99); only linking the unit showed it.
   Run `tools/permuter/relocheck.py --mod alone --src UNIT` before the flip: it lists such targets.

## Landing (the gate)

On a fresh checkout, build once and save a baseline before your first change. Without one, the gate
warns and skips the check that no function got worse:

```sh
python3 configure.py && ninja && python3 tools/gate.py --save-baseline
```

Then, for each change:

```sh
python3 tools/gate.py               # rebuild, 5/5 sha1, no function worse than the baseline
git commit ...                      # only if the gate passed
python3 tools/gate.py --save-baseline   # after landing: new baseline (build/scratch/rb.json)
```

The gate checks `GHEJ91`. If you have the r3 disc, check `GHEE91` as well when a change touches a text, a shared
header or `configure.py` (it has its own baseline, saved with `--version GHEE91 --save-baseline`):

```sh
python3 configure.py -v GHEE91 && python3 tools/gate.py --version GHEE91
python3 configure.py                # back to the default
```

Rules the history has settled on:

- Land only with every checksum OK and no function dropped.
- Never commit game data (the ISO, `.dol`, `.rel`, anything under `orig/`).
- No fake matches: no do-nothing code added only to force a score.
  Three redundant tests are allowed by the maintainer (2026-12-25), because the original's
  extra branches are visible: `StreamReaderOpen`, `ScriptImage::Load` and `PsOn_017E`.
  For the last 11 functions (2026-12-25) the maintainer also allowed forms that exist only to
  match. They are probably not the original's text, so each has a `MATCHING FORM` comment (find
  them with `grep -rn "MATCHING FORM" src`). Replace one if you find a plainer exact form. They are in
  `mpsClientCipherManager::Receive`, `MpsOpenSession`, `CModeGameAccessory::UpdateView`,
  `CMyPlayer::OnHPZero`, `AppearanceCCreature::UpdateIdle` and `V18` (and `UnusedTell` in that
  file), `AT_IP6_Recv` and `PP_fsm_send`. This is not a precedent for other code.
- Don't add new `.data`/`.rodata` objects that the original doesn't have.
- Prefer file-local fixes over changes to shared headers. A header change can move code in
  dozens of units. When a header must differ for one unit (a weak copy the original kept
  elsewhere), use a per-file switch (`#define X_OWN_DTOR` before the include) rather than
  per-module `#ifdef` reorderings.
- After flipping units, run `python3 tools/datasync.py --write` (data symbols for complete
  units) and `python3 tools/nmlint.py` (stale `NONMATCHING` comments).
- Log progress for a landed commit with `python3 tools/progress.py --record`.

## Parallel sessions

Several sessions have worked at once, each in its own git worktree and branch, landing by
fast-forwarding `main` (`git merge --ff-only <branch>`). Agree on who owns which units and
shared headers before editing someone else's. Rebase onto `main` before landing.

## Tools

The main ones. [`tools/README.md`](../../tools/README.md) lists the scripts by folder.

| Tool | Does |
|---|---|
| `tools/gate.py` | The landing gate (above). |
| `tools/progress.py` | Progress per module; `--record` logs history, `--export` writes dashboard CSVs. Warns when the report is older than the sources. |
| `tools/datasync.py` | Rewrites data symbols in `symbols.txt` from our objects for complete units whose bytes already match (bookkeeping: lets objdiff pair data). |
| `tools/codemap.py` | Regenerates `docs/game/code_index.md` (`--check` reports if it is stale). |
| `tools/nmlint.py` | Lists `NONMATCHING` comments in sources whose units are all Matching. |
| `tools/permuter/` | Matching tools: `fs.py`, `ptry.py`, `tricks.py`, `pscore.py`, `autowrap.py`, `dbgvar.py` and more. See `docs/guides/permuter.md`. |
| `tools/units/share_unit.py`, `tools/units/share_client_unit.py` | Turn a matched unit into a shared source for another module. |
| `tools/units/fix_rtti_splits.py`, `fix_rodata_splits.py`, `fix_sinit_dtor_splits.py` | Repair common splitter mistakes. |
| `configure.py --non-matching --link-all` | The full-source build: links every object from C/C++ (`docs/guides/full_source_build.md`). |

## Further reading

- `docs/README.md`: the index of all pages.
- `docs/game/code_map.md`: where each game system lives; `docs/game/code_index.md` (from
  `tools/codemap.py`): every source file in one line.
- `docs/guides/permuter.md`: register allocation, stack slots, tricks, decomp-permuter.
- `docs/guides/weak_vtables.md`: link-level mismatches when every function is at 100%.
- `docs/guides/main_dol_status.md`: the two units that can't match in r3, and lessons from main.dol.
- `docs/dtk/splits.md`, `docs/dtk/symbols.md`: the config files.
- `docs/game/network.md`, `docs/game/protocol_ps.md`: the online protocol.
