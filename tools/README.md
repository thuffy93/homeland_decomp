# Tools

The scripts behind the build, the decompilation, the translation and the mods. Run them from
the repo root, e.g. `python3 tools/gate.py`. Each one explains its arguments at the top of the
file, and most also take `--help`.

## Start here

| You want to | Use |
|---|---|
| Build, and check that nothing got worse | `python3 configure.py`, `ninja`, then `python3 tools/gate.py`; `-v GHEE91` and `--version GHEE91` for the English r3 version (see [docs/guides/workflow.md](../docs/guides/workflow.md)) |
| Match a function | `tools/permuter/fs.py <module> <Unit> [function]` shows the diff, `tools/permuter/regdiag.py` says what kind of miss it is, `tools/permuter/ptry.py` scores an edit ([docs/guides/permuter.md](../docs/guides/permuter.md)) |
| Build the English disc | `tools/translation/build_english.py OUT.iso`, from a plain ISO of the English r3 disc at `orig/GHEE91/homeland.iso` or `--iso` ([translation/README.md](../translation/README.md)) |
| Make a mod | `tools/playtest.py MOD.json` builds it and starts it in Dolphin, `tools/newcreature.py build MOD.json... OUT.iso` writes a disc ([docs/disc_layout.md](../docs/disc_layout.md)) |
| Run a test server | `tools/net/msserver.py --dns --local-world Test` and `tools/net/psserver.py` ([docs/game/network.md](../docs/game/network.md)) |

## Folders

| Folder | For |
|---|---|
| [`units/`](#units) | Bookkeeping for translation units: renaming, sharing between modules, split boundaries |
| [`permuter/`](#permuter) | Matching: scoring, diagnosing and searching source variants |
| `codegen/` | Generating C++ from the assembly (wrappers, data tables, m2c drafts) and renaming symbols and fields; see [its README](codegen/README.md) |
| `avetcp/` | Drafting and fitting the C of the AVE-TCP library; method in [docs/libraries/avetcp.md](../docs/libraries/avetcp.md) |
| `linkall/` | The full-source build (`configure.py --link-all`): generates what it lacks and checks it; see [docs/guides/full_source_build.md](../docs/guides/full_source_build.md) |
| [`translation/`](#translation) | The English translation |
| [`net/`](#net) | Test servers and the network message tables |
| `modcode/` | C++ that the mod tools compile into the game's modules (`modcode.py`) |

The mod tools and the disc file formats they share with the translation are in `tools/` itself,
because they import each other from there. They work on the English r3 disc (`orig/GHEE91/homeland.iso`); the matching
tools read the build of the Japanese version (`build/GHEJ91`).

## In this folder

### Build and checks

| Script | Does |
|---|---|
| `gate.py` | The landing gate: rebuilds, checks every binary's SHA-1 and that no function scores lower than the baseline |
| `progress.py` | Prints progress per module; `--record` adds a snapshot to `progress/history.json` |
| `codemap.py` | Writes `docs/game/code_index.md`, one line per source file; `--check` says if it is out of date |
| `nmlint.py` | Lists `NONMATCHING` comments in sources whose units are all Matching |
| `datasync.py` | Brings the data symbols in `symbols.txt` in line with our objects for Matching units |
| `gen_script_callees.py` | Writes `include/game/ScriptBuiltinCallees.h`; `configure.py` runs it |

From [dtk-template](https://github.com/encounter/dtk-template), used by the build:

| Script | Does |
|---|---|
| `project.py` | Generates `build.ninja` and `objdiff.json` for `configure.py` |
| `ninja_syntax.py` | Writes ninja files (from ninja itself) |
| `download_tool.py` | Downloads the build tools from their GitHub releases |
| `transform_dep.py` | Turns Windows paths in the compiler's `.d` files into Unix ones |
| `decompctx.py` | Makes a context file for [decomp.me](https://decomp.me) |
| `changes_fmt.py` | Formats objdiff-cli's report of changed scores as text or Markdown |

### Disc files

| Script | Does |
|---|---|
| `allbin.py` | Lists, extracts and repacks `all.bin`, and builds a disc image |
| `comp.py` | Compresses and decompresses COMP files |
| `cndy.py` | Dumps, disassembles and reinserts the text of the event scripts (CNDY) |
| `tpl.py` | Exports and reimports textures (TPL) |
| `rel.py` | Library: reads `.rel` modules and their relocations |
| `banner.py` | Draws English area-name banners; the translation and `area.py` use it |
| `tfh.py` | Reads and writes models, their textures and animations (TFH modules) |
| `tfh_mesh.py` | Library: builds TFH meshes and palettized textures from triangles and pictures |
| `tfh_gltf.py` | Exports creature models to glTF for Blender and imports them again |

### Mods

| Script | Does |
|---|---|
| `playtest.py` | Builds mods into a test folder and starts them in Dolphin, without writing a disc |
| `precheck.py` | Pictures a mod's new creatures beside those of their area, with remarks on what doesn't fit |
| `place.py` | Puts a mod's person where the player stands in the running game |
| `mods.py` | Replaces creature models: checks, previews and builds the mods in `mods/` |
| `dsp.py` | The game's music files: a `.wav` into a pair of `.dsp` files, and back |
| `newcreature.py` | Adds creatures beside the original ones, and builds a disc from `mod.json` files of every kind |
| `mascot.py` | Adds a mascot to the shelf in the bedroom |
| `spell.py` | Library: a skill of a mascot's own, for `mascot.py` |
| `accessories.py` | Gives accessories a model, and adds more to the dresser |
| `marks.py` | Library: marks that each player has for themselves, such as having beaten an area's boss |
| `area.py` | Reads and writes the files of an area, and shows what is in it |
| `godview.py` | Library: shows new areas and creatures on the maps of the host, who plays as the god |
| `gamedata.py` | Lists items, monsters and shops, and changes them through a mod |
| `script.py` | Turns event scripts into text and back, and checks them for mistakes |
| `rig.py` | Library: builds a creature's skeleton, model module and animations from nothing |
| `rigimport.py` | Makes a creature's pack from a `.glb` or `.dae` with a skeleton and animations of its own |
| `modcode.py` | Library: compiles C++ and links it into a `.rel` |
| `modpatch.py` | Makes one file of mods for others, with an installer and without any of the game's data |
| `modinstall.py` | Library: that installer, which puts the modpack together from a player's own disc |
| `packfolder.py` | Library: writes the folder that Dolphin lays over the disc |
| `packcheck.py` | Library: has a host turn away players whose mods differ from its own |

## units

| Script | Does |
|---|---|
| `rename_unit.py` | Renames a unit's source file in the config, the sources and the docs; not for shared sources or units that wrap one. The gate skips renamed units, so check with `--verify` |
| `share_unit.py` | Builds one source into several modules and names the symbols after it |
| `share_client_unit.py` | Points the alone and client units at a source already in `src/shared/` |
| `alone_pairs.py` | Library: pairs a unit's functions between modules, by position or by size |
| `alone_aliases.py` | Writes `include/alone/<Unit>.h`, the alone names of a client source's address-named symbols |
| `alone_pair_names.py` | Names a shared unit's alone functions after the client ones |
| `server_aliases.py` | Writes the same kind of header for server, from the alone one |
| `twinport.py` | Builds another module's unit from a shared source: wrapper, alias header and symbol names |
| `twindata.py` | Adds the data names that `twinport.py` left unmapped, by their offset in the section |
| `fix_rodata_splits.py` | Finds `.rodata` split boundaries again from each unit's static initializer |
| `fix_rtti_splits.py` | Moves RTTI and vtable blocks back to the unit that defines them |
| `fix_sinit_dtor_splits.py` | Moves compiler-generated destructors back to the unit whose initializer registers them |

The `fix_*` scripts only report unless given `--apply`.

## permuter

[docs/guides/permuter.md](../docs/guides/permuter.md) describes most of these scripts in detail. The ones missing from its table:

| Script | Does |
|---|---|
| `m2c.sh` | Drafts C++ for one function with m2c |
| `mwcc_debug.sh` | Dumps the compiler's passes and register allocation for one function |
| `permute.py` | A small permuter: swaps statements and moves declarations of one function in the real source |
| `newsize.py` | Finds `new` calls whose size differs from the original's |
| `od.py` | Rebuilds one unit and prints a function's instructions beside the original's, by its report.json name |
| `var.py` | Scores source variants of one function, given as edits in a spec file, then restores the source |
| `apply1.py` | Writes one variant of a `var.py` spec into the source |
| `autojoin.py` | Tries joining consecutive `if (a) return x;` guards into one `if (a \|\| b)` |
| `autoswap.py` | Tries swapping neighbouring local declarations |
| `rescan.py` | Tries one rewrite at every place it matches, keeping each only if the full build still passes and no score drops |
| `repdiff.py` | Lists the functions whose score differs between two `report.json` files |

## translation

| Script | Does |
|---|---|
| `build_english.py` | Builds the English disc: runs the insert tools below plus `cndy.py`, `banner.py` and `allbin.py` |
| `relstr.py` | Dumps and reinserts the text in `main.dol` and the `.rel` modules |
| `dol.py` | Library: reads and patches `main.dol`, including the font and keyboard patches |
| `romaji.py` | Romanizes the place names of the world-location picker |
| `uitext.py` | Replaces labels drawn on UI textures |
| `maplabels.py` | Replaces the place labels on the minimap tiles |
| `balloonfont.py` | Draws half-width English letters into the speech-balloon font |

## net

| Script | Does |
|---|---|
| `msserver.py` | A minimal master server, for testing our reading of the protocol; `--selftest` needs no game |
| `msserver_worlds.example.json` | An example for its `--worlds` |
| `psserver.py` | An experimental world host (port 9003), to see what the client expects next |
| `ps_messages.py` | Prints the message tables of `docs/game/protocol_ps.md` from the built assembly |
| `gen_ps_readers.py` | Generates the C++ of the message readers from the assembly |
