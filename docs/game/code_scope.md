# Code scope

What makes up the code in `main.dol` and the RELs, and how the two versions of the game differ. The sizes were surveyed on 2026-11-16. Byte counts come from `splits.txt` and `symbols.txt`. Library boundaries and dedup figures are **estimates**.

The decompilation has been finished since then: every function matches, every region below has source, and nearly every function has a name. The tables of names, difficulty and order are kept as the plan the work started from.

## The two versions

| | `GHEJ91` (default) | `GHEE91` |
|---|---|---|
| Disc | Japanese retail, **Rev 1**: [Redump 40960](http://redump.org/disc/40960/), SHA-1 `5e74644701364263bdd016d2d54d25dee1436345` | English fan translation r3 ([DOL-Translations/homeland](https://github.com/DOL-Translations/homeland/releases/tag/r3), originally by krom), made from that disc |
| Build | `python3 configure.py && ninja` | `python3 configure.py -v GHEE91 && ninja` |
| Own files | `config/GHEJ91/`: `config.yml`, `build.sha1`, and the symbols and splits for both | `config/GHEE91/`: `config.yml` and `build.sha1` |
| Units complete | 2,031 of 2,036 | 2,029 of 2,036 |

Rev 0 ([Redump 2285](http://redump.org/disc/2285/)) has different binaries and isn't supported.

**What r3 changed.** A `bass` script overwrites bytes at fixed offsets of the Japanese image, 637 writes in all. It rewrites texts in place and fills the rest of each slot with zeros: no hooks, added code or relocation edits, and nothing in `.text`. So every function and every address is the same in both versions. On the disc it also changes the ID from `GHEJ91` to `GHEE91`.

**In the source**, a text that differs has both forms, `R3_TEXT("日本語", "English")` (`include/game/R3Text.h`), and the compiler flag `-DVERSION_GHEE91` picks the English one. Where r3's text runs over into the next object, an `#ifdef VERSION_GHEE91` holds the whole stretch instead. Anything with neither is the same in both.

**Two units can't match in `GHEE91`.** r3 wrote over the type names in the RTTI of `ktie_editor_digits.cpp` (and the last row of its key table), and over one byte of a pointer in that of `MenuRingYesNo.cpp`. The compiler makes those bytes, so no source gives r3's. `configure.py` marks the two `RetailMatching`.

Comparing the five files of both versions byte by byte (2027-01-01) finds 4,111 bytes that differ, in these 40 units:

| Module | Units (bytes that differ) |
|---|---|
| main | `disc_system` (670), `KtieEditor` (137), `ktie_editor_digits` (66), `memory_card` (12), `MenuRingYesNo` (11), `MenuYesNo` (10) |
| start | `ModeStartCreatePlayData` (230), `TitleMenuTexts` (160), `ModeStartSelectPlayData` (157), `ModeStartLoadPlayData` (112), `FramePlayDataInfo_2` (25) |
| alone | `ClientTexts` (1,022), `ItemNameTable` (187), `MenuStrategyStatusMy` (122), `TechniqueNameTable` (91), `MenuStatusSub_Strategy` (48), `CModeGameFigure` (26), `PsSystemTexts` (24), `FigureNameTable` (22), `TakeBackBalloon` (18), `FrameEquipStatChange` (16), `MapTexts` (15), `MenuLevelUp_Strategy` (15), `FrameMenuShopMoney` (11), `CMoneyItem` (7), `CMyPlayer_2` (4) |
| client | `ClientTexts` (301), `ItemNameTable` (173), `TechniqueNameTable` (71), `MenuStrategyStatusMy` (53), `MenuStatusSub_Strategy` (48), `CitizenNames` (18), `FrameEquipStatChange` (16), `MenuLevelUp_Strategy` (15), `FrameMenuShopMoney` (11), `CMoneyItem` (7) |
| server | `ItemNameTable` (127), `PhenomenonResultTables` (20), `MenuGodTechChaseStrategy` (18), `GiftTexts` (15) |

**History.** The decompilation was made against r3 until 2027-01-01, when the Japanese disc became the default. The maintainer has no Japanese disc. The five `GHEJ91` files were rebuilt that day from the r3 files and the source of [mvit/homeland](https://github.com/mvit/homeland) (CC0), a decompilation of the Japanese disc, and have the SHA-1s that project lists. Those are the ones in `config/GHEJ91/build.sha1`.

Later translation builds (r19+, Discord only) rely on Gecko codes at runtime. They don't change what is on disc.

## main.dol (906 KB of code)

| Region | Bytes | Notes |
|---|---|---|
| Homeland game/engine code, 0x800056A0–0x8004B0CC | 285 KB | Contains Color, Angle, Frame, mpsCipher, MsgWriter and the Menu/Frame UI framework. |
| Dolphin SDK, 0x8004B0CC–0x80071F20 | 159 KB | The "4-20-2004" SDK (doldecomp/dolsdk2004, matching in TTYD), with OS/GX rebuilt Nov 2004. 96% named; see [sdk.md](../libraries/sdk.md). |
| ACCESS AVE-TCP 1.27 (May 18 2004), 0x80071F20–0x800A5970 | 214 KB | TCP/IP stack with PPP, IPv6, DNS and modem dial scripts. No public source when surveyed. All of it matches now; see [avetcp.md](../libraries/avetcp.md). |
| SDK MDM (modem) + ETH (broadband adapter), 0x800A5970–0x800AC970 | 44 KB | ETH matches (ported from mkdd's `eth.c`). MDM is written from asm and matches too. |
| MusyX 2.0.3 (Factor 5 sound library), 0x800AC970–0x800CD370 | 130 KB | 348 functions in 23 units. Matching sources exist (Pokémon XD / AxioDL musyx); see [musyx.md](../libraries/musyx.md). |
| Runtime / MSL_C / OdemuExi2 | 63 KB | Identified; matching sources exist (pikmin2, mkgp2). See [runtime.md](../libraries/runtime.md). |
| MetroTRK | 23 KB | Identified; see [runtime.md](../libraries/runtime.md). |

**Library names applied (2026-11-17):** 1,088 library functions in `config/GHEJ91/symbols.txt` were renamed from `sdk_map.tsv`, `runtime_map.tsv` and `musyx_map.tsv`. Guesses, ambiguous rows and duplicate static names (e.g. `AlarmHandler`) were left as `fn_`. The build still matches.

**Reuse outlook (2026-11-16):**
- MSL, Runtime and TRK should come from existing dtk projects.
- The SDK should mostly come from a 2004-era SDK decomp. Expect minor revision diffs.
- AVE-TCP, MDM and ETH (~256 KB) have no public matching source.

## Library code inside the game ranges

A scan on 2026-11-17 compared these ranges against 18 reference symbol maps. It also compiled all of dolsdk2004 with both the game's flags and the SDK's flags and compared masked opcodes. The results are in [`library_scan.tsv`](../libraries/library_scan.tsv), with guesses marked `GUESS`.

- **`OSAlloc` in main: `game/OSAlloc.cpp`, 0x80017894–0x80017D84. Matching, 12/12 functions (0x4F0 bytes).**
  - It is one game TU, not a library object: it has the per-TU header statics and `__sinit` (0x80017CB8) like every other game unit, so the old `unk_80017894` became this unit whole. It also owns `__OSCurrHeap` (.sdata 0x804D56B8).
  - 8 functions are dolsdk2004 `os/OSAlloc.c` (doldecomp, MIT) release bodies, built with the **game's** flags (GC/2.6, `-O4,s`) as C++ with C linkage. A ninth, `OSDestroyHeap` (0x80017CA4), is the older SDK body that only sets `size = -1`.
  - 2 are game additions, used only by `heaps.cpp`: `OSReferentCellSize` (whole cell size) and `OSAllocFromHeapTail` (searches the free list from its end and carves from the top of the cell). The names are guesses.
- **HVQM4 1.5 in `start.rel` (was `unk_007DC4`).** Sources are based on ShulkMaster/mk-da `src/hvqm4` (CC0-1.0, commit 3d6f177), the same code that SomeJakeGuy/lm-decomp `libs/hvqm4` (from projectPiki/pikmin, CC0) and ellierocks767/lsw1-decomp carry. They build with GC/1.3.2 and mk-da's SDK-style flags (`-O4,p`, `-fp_contract off`) plus the REL's `-sdata 0 -sdata2 0` (`cflags_hvqm4`). `HVQM4Pcm16` matches with GC/1.3.2 but not with GC/1.2.5 or GC/2.6. GC/1.3.2–2.7 score the same on the decoder.
  - **`hvqm4/hvqm4dec.c`** (0x7DC4–0xD584, 22 KB): **Matching, 36/36 functions** (2026-12-25; the last ones ported from mvit/homeland, CC0). Homeland's build is a variant of 1.5:
    - `VideoState` is 0x81A0 bytes, with two more 70×38 tables `nestMin`/`nestMax` built by the new `MakeNestMinMax`. `GetAotBasis`/`GetAot1` read the basis range from them instead of scanning the 16 samples.
    - `IntraAotBlock`, `GetAotSum`, `GetMCAotSum` and `GetMCAot1` are out-of-line functions again. `GetAotSum` needs an old-style definition to reproduce how `IntraAotBlock` passes `nbasis`.
    - The four `_MotionComp_xx` copies are hand-written word-wise assembly (written as `asm` functions).
    - `MCBlockDecMCNest` picks the nest window by orientation.
    - `spread_PB_descMap` needs a volatile read in `initMCBproc`/`initMCBtype` to reload the stream pointer.
    - Compilers tried 2026-12-21: GC/1.2.5, 1.2.5n and 2.0 for hvqm4dec, HVQM4Adpcm and HVQM4Adp8x gave the same scores as GC/1.3.2 (1.3 is worse); ellierocks767/lsw1-decomp (CC0), which matches the same HVQM4 1.5 build under GC/1.2.5, has the four functions that came last here unverified or below 100%: its IpicDcvDec, IpicPlaneDec, MCBlockDecMCNest and HVQM4InitDecoder bodies score the same or lower here, its ADPCM decoders (fn_80189934, fn_80189B30, fn_80189FFC) are ours with other names.
  - **Sound decoders** (0xD584–0xDF3C), four TUs as in mk-da:
    - `HVQM4Pcm16.c` and `HVQM4DecSnd.c` are **Matching** (2/2 and 4/4).
    - `HVQM4DecSnd` allocates a 0x24-byte context through `HVQM4Alloc`/`HVQM4Free` (0x10BFC/0x10C28, hooks at the end of the player code; names from PR #2, NewGBAXL, 2026-12-20, source asked on the PR) and keeps a copy of the format byte at +0x20.
    - `HVQM4Adpcm.c` is **Matching** (2/2, 2026-12-21): both decoders write through a second pointer `dst = out` taken after the stream offset is computed, and Ch1 tests `(samples & 1) == 0` for the byte count.
    - `HVQM4Adp8x.c` is **Matching** (1/1, 2026-12-24): like Adpcm, it reads through a second pointer taken after the stream offset.
  - **Player** (0xDF3C–0x10C54, ~11 KB), five TUs built with `-inline auto,deferred` (their functions come out in reverse source order; mk-da's player is an older version):
    - `HVQM4PlayerEx.c` (0xDF3C–0xF73C), the player thread and its API. `seqfile.c` (0xFE54–0x10BAC), the streaming DVD reader (in place of mk-da's SeqFile).
    - `HVQM4Bufa.c` and `HVQM4Bufv.c` (mk-da's, plus a queued-node count) and `HVQM4Alloc.c` (the `HVQM4Alloc`/`HVQM4Free` hooks, default OS heap 3, not deferred) are **Matching**.
- **Minor:** `Font.cpp` (`Font.cpp`) contains a near-copy of DEMOPuts `LoadSheet` (0x8002D390).
- **Nothing else.** The TFH* model/f-curve system and TCellArray are Chunsoft's own code. The alone, client and server RELs contain no library code.

## RELs

- **Overlap:** alone is essentially client ∪ server. By unit name, alone shares 224 units with client and 227 with server. 29 units appear in all three.
- **Dedup:** comparing function bodies with relocations masked, 539 of client's 718 KB is identical to alone, and 558 of server's 1031 KB. Most of the rest is the same classes compiled with `#ifdef` differences.
- **Unique code:** estimated at 1.3–1.7 MB in the RELs, plus 285 KB in main. That makes **~1.6–2.0 MB of real game code**, against the 4.06 MB headline. This is why shared code goes in `src/shared/*.inc` and is matched in every module at once.
- **HVQM4:** the decoder, sound decoders and video player ("HVQM4 1.5") are in `start.rel`. See [Library code inside the game ranges](#library-code-inside-the-game-ranges).

## Symbol quality

There is no map file and there are almost no assert strings. Unit and class names come from RTTI (e.g. `TMenuStrategyFix<void, MenuGray>`), but method names have to be worked out from vtables and behaviour.

| Module | Named functions | Auto-named (`fn_`) |
|---|---|---|
| main | 335 (mostly SDK/MSL/TRK) | 3644 |
| start | 52 | 228 |
| alone | 132 | 9099 |
| client | 120 | 4249 |
| server | 78 | 6704 |

These counts are as of 2026-11-16.

## Largest subsystems (unique bytes)

| Subsystem | Size | Difficulty |
|---|---|---|
| `S*` server simulation (SPlayer, SCreature, SZone, SMonster…) | 396 KB / 136 units | Hard: huge classes |
| `C*` client side (CCreature, CSocketPS, CMyPlayer…) | 247 KB / 41 units | Hard: float/GX math |
| main game framework/UI | 285 KB | Medium; other code depends on its headers |
| `Menu*` | 110 KB / 53 units | Medium; a repetitive strategy pattern |
| `MotionState*` | 95 KB / 103 units | Easy: small state classes |
| `Phenomenon*` | 58 KB / 62 units | Easy |
| mtStream / NetStream | 48 KB / 2 units | Probably easy, but large |
| `State*`, `mps*`, `Effect*`, Ser loaders | 31–43 KB each | |
| `ScriptBuiltins120990` (alone) / `ScriptBuiltins120990` (server) | 70 KB | Probably hard |

## Suggested order (2026-11-16, done)

1. Import MSL, Runtime and TRK, then the SDK, from existing decomps. Import MusyX following [musyx.md](../libraries/musyx.md).
2. The main game framework, starting with its small units.
3. The small REL class families as shared `.inc` files, matched in alone, client and server together: MotionState, Phenomenon, State, MoveAlgorithm, TargetFilter, Effect, Menu.
4. Mid-size units: Ser loaders, mt streams, Appearance, God*.
5. The big `S*` / `C*` classes, CSocketPS and the 70 KB monolith.
6. Last, or left as asm: AVE-TCP, MDM, ETH and HVQM4PlayerEx.

See also [disc_layout.md](../disc_layout.md) for the non-code contents of the disc.
