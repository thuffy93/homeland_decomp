# Documentation

Find what you want to do, then the page. Tools are listed in [tools/README.md](../tools/README.md).

## Build the game

- [README](../README.md#building): what you need, and the normal build of either version.
- [guides/full_source_build.md](guides/full_source_build.md): link everything from source, and start the result in Dolphin.
- [dtk/dependencies.md](dtk/dependencies.md): installing Python and ninja on Windows, macOS and Linux.

## Read the code

- [game/code_map.md](game/code_map.md): which files hold which part of the game. Start here.
- [game/code_index.md](game/code_index.md): every source file, one line each (generated).
- [game/code_scope.md](game/code_scope.md): the two versions and how they differ, how big each part of the binaries is, and where library code came from.
- [game/combat_feel.md](game/combat_feel.md): how combat is timed, in frames and milliseconds.

## Change the code

- [CONTRIBUTING](../CONTRIBUTING.md): the short version. [AGENTS](../AGENTS.md): the rules, commands and traps, written for AI agents.
- [guides/workflow.md](guides/workflow.md): units, shared sources, matching, and landing a change.
- [guides/permuter.md](guides/permuter.md): how the compiler allocates registers and stack slots, and the tricks and tools for matching a function.
- [guides/weak_vtables.md](guides/weak_vtables.md): when every function matches but the checksum doesn't.
- [guides/main_dol_status.md](guides/main_dol_status.md): the two units that can't match in the r3 version, and lessons from `main.dol`.
- [dtk/symbols.md](dtk/symbols.md) and [dtk/splits.md](dtk/splits.md): the format of `symbols.txt` and `splits.txt`.

## Translate

- [translation/README.md](../translation/README.md): the text files, and how each is applied.
- [translation/GLOSSARY.md](../translation/GLOSSARY.md): terms and formatting rules.
- [game/translation.md](game/translation.md): where the game's text is, how to build the English disc, and what isn't translated.

## Make a mod, or learn a file format

- [disc_layout.md](disc_layout.md): the files on the disc, the formats of `all.bin`, models, scripts and areas, and how the modding tools add creatures, people, accessories and areas.

## Learn the online protocol

- [game/network.md](game/network.md): the layers, encryption, the master server, and the history of online play.
- [game/protocol_ps.md](game/protocol_ps.md): every message between a player and the host of a world.

## The libraries

What each library in `main.dol` is, how it was identified, and where its source came from.

- [libraries/sdk.md](libraries/sdk.md): the Dolphin SDK, the network settings library and the modem and Ethernet drivers. Data: [sdk_map.tsv](libraries/sdk_map.tsv) (functions), [sdk_units.txt](libraries/sdk_units.txt) (units).
- [libraries/runtime.md](libraries/runtime.md): the C and C++ runtime, the standard library and the debugger stub. Data: [runtime_map.tsv](libraries/runtime_map.tsv).
- [libraries/musyx.md](libraries/musyx.md): MusyX, the sound library. Data: [musyx_map.tsv](libraries/musyx_map.tsv).
- [libraries/avetcp.md](libraries/avetcp.md): AVE-TCP, the network stack, with the log of how it was matched.
- [libraries/library_scan.tsv](libraries/library_scan.tsv): library code found inside the game's own code ([code_scope.md](game/code_scope.md#library-code-inside-the-game-ranges) explains it).

## Pages from the dtk-template

General pages that came with the project template. They describe the build tools, not Homeland.

- [dtk/dtk_template.md](dtk/dtk_template.md): what the template is, and links to the tools.
- [dtk/getting_started.md](dtk/getting_started.md): setting up a new decompilation project.
- [dtk/comment_section.md](dtk/comment_section.md): the `.comment` section of CodeWarrior objects.
- [dtk/common_bss.md](dtk/common_bss.md): common BSS and the linker's inflation bug.
- [dtk/github_actions.md](dtk/github_actions.md): an example CI setup, which this repository doesn't use.

## Licences

- [licenses/pso-decomp-MIT.txt](licenses/pso-decomp-MIT.txt): the licence of pso-decomp, which some of `src/avetcp` is based on. MusyX's is in [src/musyx/LICENSE](../src/musyx/LICENSE).
