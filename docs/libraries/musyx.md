# MusyX in main.dol

The unidentified library in `main.dol` is **Factor 5's MusyX GameCube runtime, version 2.0.3**. It was identified on 2026-11-16 by comparing it with public decomps that contain MusyX.

## Where it is

- **Code:** `.text` 0x800AC970–0x800CD370 (0x20A00 bytes, 348 functions), from `seqStartPlay` up to `__va_arg`.
- **DSP microcode:** `.data` `dspSlave` (0x80179C80, 0x1EC0 bytes) is byte-identical to the 2.0.1–2.0.3 variant in AxioDL/musyx `dsp_import.c`. Its length variable, `dspSlaveLength`, is at `.sdata` 0x804D6C90.
- **`DSPInitCode`** (`.data` 0x80173350) is ordinary Dolphin SDK `dsp.c` data, not part of MusyX.

## Evidence

- **Function sizes:** our 348 functions match the MusyX functions of other dtk projects in the same order and at the same sizes. Pokémon XD (MusyX 2.0.3) has 341 of them. The other 7 match by name and size in TTYD and MSSB; XD's link dropped them. They are:
  - `seqKillInstancesByGroupID`, `sndPopGroup`
  - `dataRemoveSDir`, `dataRemoveFX`
  - `synthKillVoicesByMacroReferences`, `synthKillVoicesBySampleReferences`
  - `s3dKillEmitterByFXID`

  Older MusyX builds (Colosseum, Mario Party 4/5) differ in 35–64 functions.
- **2.0.3, not 2.0.2:**
  - `CalcEmitter` (0x800C6D80) tests `flags & 0x180`; 2.0.2 tests `0x100`.
  - `LowPrecisionHandler` uses the unmasked `Modulation >> 7`.

## Function names

[`musyx_map.tsv`](musyx_map.tsv) maps each of our addresses to a name and unit. Its columns are address, size, name, unit, the references that matched, and a note.

Seven rows were flagged ambiguous. Compiling the 2.0.3 source settled them (their notes now say `resolved`):
- The 2.0.3 source defines the B variant before the A variant. So 0x800BCD14 is `mcmdAuxBFXSelect` and 0x800BCE90 is `mcmdAuxAFXSelect`, and 0x800CA504 is `inpGetAuxB` and 0x800CA5B8 is `inpGetAuxA`. The vote had them the other way round.
- The source spells it `voiceSetPriority` and `seqGetInstanceForVoice`.
- 0x800CBFAC is `hwDisableHRTF`: it stores 0 to `dspHRTFOn`. `hwEnableHRTF` was dead-stripped.

## Units (.text ranges)

The order matches Pokémon XD. The reverb, chorus and delay FX units were dead-stripped.

| Unit | Start | End |
|---|---|---|
| seq | 800AC970 | 800B08D4 |
| synth | 800B08D4 | 800B3D4C |
| seq_api | 800B3D4C | 800B3F4C |
| snd_synthapi | 800B3F4C | 800B42A0 |
| stream | 800B42A0 | 800B87C4 |
| synthdata | 800B87C4 | 800BA4D0 |
| synthmacros | 800BA4D0 | 800BF3B8 |
| synthvoice | 800BF3B8 | 800C1198 |
| synth_ac | 800C1198 | 800C12B8 |
| synth_adsr | 800C12B8 | 800C1A78 |
| synth_vsamples | 800C1A78 | 800C2410 |
| s_data | 800C2410 | 800C3020 |
| hw_dspctrl | 800C3020 | 800C6690 |
| hw_volconv | 800C6690 | 800C6D80 |
| snd3d | 800C6D80 | 800C86A4 |
| snd_init | 800C86A4 | 800C8810 |
| snd_math | 800C8810 | 800C8970 |
| snd_midictrl | 800C8970 | 800CAC80 |
| snd_service | 800CAC80 | 800CAF54 |
| hardware | 800CAF54 | 800CC00C |
| hw_aramdma | 800CC00C | 800CCD94 |
| hw_dolphin | 800CCD94 | 800CD2E4 |
| hw_memory | 800CD2E4 | 800CD370 |

The data-section ranges still have to be worked out by following references. Pokémon XD's `config/GXXE01/splits.txt` (lines ~2562–3016) gives each unit's expected section sizes, e.g. `synthmacros` `.data` 0x448.

## Sources

- **AxioDL/musyx** (`src/musyx/runtime/*.c`, `include/musyx/`): CC0, from the PrimeDecomp lineage, with `MUSY_VERSION_*` switches.
- **Decomp-Robot/pokemon-xd** `src/ext/musyx_sdk/`: vendored from AxioDL at commit 2a0e01ae, and every MusyX object matches. This is the best starting point. Its build (`config/GXXE01/libs.toml`, lib "runtime") uses `GC/1.3.2r` with these flags:
  - `-DMUSY_VERSION_MAJOR=2 -DMUSY_VERSION_MINOR=0 -DMUSY_VERSION_PATCH=3`
  - `-fp_contract off`
  - `-D__GEKKO__`
- **Also useful:**
  - **doldecomp/ttyd:** 2.0.3, built with GC/1.3.2. Partly matching, and the only reference that exercises the 7 functions XD dropped.
  - **naari3/mkgp2-decomp:** 2.0.2, all units matching.

## Imported (matching)

All 25 MusyX objects are split, built from source and marked `Matching`: the 23 code units above, plus `synth_dbtab.c` and `dsp_import.c`, which hold only data. The build check still reports 5 files OK.

- **Totals:** 133,632 code bytes (0x20A00), 348/348 functions and 180,952 data bytes, all at 100% in `report.json`. Game-code progress is unchanged.
- **The 7 functions XD dropped** (`seqKillInstancesByGroupID`, `sndPopGroup`, and the rest) are in XD's vendored source and match as-is. TTYD's copy wasn't needed.

### Sources and flags

- **Sources:** `src/musyx/runtime/*.c` come from Decomp-Robot/pokemon-xd `src/ext/musyx_sdk/`, which vendors AxioDL/musyx at commit 2a0e01ae. The license file is `src/musyx/LICENSE`.
- **Headers:** `include/musyx/*.h`. Three libc shims sit in `include/musyx/msl/`, and only this library searches that directory:
  - XD's `math.h` shim;
  - `float.h` and `stdint.h` from XD's dolphin_sdk libc.
- **Flags:** the `MusyXLib` helper in `configure.py` uses `GC/1.3.2r` with `cflags_base`, the same as XD's base flags. It adds `-D__GEKKO__`, `-DMUSY_VERSION_MAJOR=2 -DMUSY_VERSION_MINOR=0 -DMUSY_VERSION_PATCH=3` and `-fp_contract off`. The game and SDK flags are unchanged.
- **One source change:** in `synthdata.c`, Homeland's `dataMacSubTabmem` has 2048 entries (0x4000 bytes), while XD's has 4096. The code is identical; only `.bss` differs.

### Data layout

Each unit's data ranges come from following asm references. Object section sizes alone were not enough: the linker strips constants that only dead functions use. For example, `snd_synthapi`'s `.sdata2`, 4 bytes of `snd_math`'s `.sdata2` and 0x50 bytes of `snd3d`'s `.bss` are gone. Data symbols in `symbols.txt` now use the linked ELF's names, sizes and scopes.

| Section | MusyX range | Order |
|---|---|---|
| `.rodata` | 800F5838–800F5AB0 | hw_dspctrl, snd_midictrl, snd_service, hardware |
| `.data` | 80176730–8017BB40 | seq, synthmacros, synth_ac, synth_dbtab, *(AX table)*, hw_dspctrl, hw_volconv, snd_midictrl, snd_service, dsp_import |
| `.bss` | 804A9EE0–804D21E0 | seq … hw_dolphin, the same order as `.text` |
| `.sdata` | 804D6C78–804D6C98 | snd_service, hardware, dsp_import (`dspSlaveLength`) |
| `.sbss` | 804D8DD8–804D8FA8 | seq … hw_dolphin |
| `.sdata2` | 804D9FA8–804DA158 | seq … hardware |

Notes on the layout:

- **The AX compressor table:** `.data` 0x80177760–0x801791A0 is `__AXCompressorTable` (0x1A40 bytes). It comes from the Dolphin SDK's `AXComp.c`, which sits inside the MusyX link order, as in XD. It is split as `dolphin/ax/AXComp.c` and compiled from dolsdk2004 (see [sdk.md](sdk.md)).
  - `synth_dbtab.c`'s `.data` must end at 0x80177750, not 0x80177760. The 0x10 bytes of padding belong to the auto-generated gap; if the split covers them, the linker packs the table 0x10 bytes early.
- **A false pointer:** the 4 bytes at `.data` 0x800F8680, inside the game's `lbl_800F8650`, read as 0x804D204F. That value looks like a pointer into `hw_dolphin.c`'s `.bss`, but it is text. `config.yml` now blocks that relocation; without the block, the link fails on `lbl_804D204F`.
- **`sqrtConsts`:** this symbol (0x800F5980, in `snd_service`) is declared explicitly. Code only references `sqrtConsts+8`, so without the declaration dtk would stretch `inpWarmMIDIDefaults` over the `.rodata` split boundary.

## Import plan (original)

1. Rename the 348 functions in `config/GHEE91/symbols.txt` from `musyx_map.tsv`, after resolving the seven ambiguous rows. Name `dspSlave` (0x80179C80) and find `dspSlaveLength`.
2. Add splits `musyx/runtime/<unit>.c` with the ranges above, plus `dsp_import.c` (the ucode in `.data`) and `synth_dbtab.c` (data only). Work out each unit's data ranges.
3. Vendor the sources (CC0) into e.g. `src/musyx/`. Add a "musyx" lib to `configure.py` with the XD compiler and flags. The library probably needs a GC/1.3.2-era compiler rather than the game's GC/2.6; this is unconfirmed.
4. Iterate unit by unit with objdiff, starting with the units that match in XD and mkgp2. Check the 7 TTYD-only functions against TTYD's source.
