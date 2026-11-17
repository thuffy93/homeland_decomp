# MusyX in main.dol

The unidentified library in `main.dol` is **Factor 5's MusyX GameCube runtime, version 2.0.3**. It was identified on 2026-11-16 by comparing it with public decomps that contain MusyX.

## Where it is

- **Code:** `.text` 0x800AC970–0x800CD370 (0x20A00 bytes, 348 functions), from `seqStartPlay` up to `__va_arg`.
- **DSP microcode:** `.data` `lbl_80179C80` (0x1EC0 bytes) is the MusyX `dspSlave`, byte-identical to the 2.0.1–2.0.3 variant in AxioDL/musyx `dsp_import.c`. Its length variable (`dspSlaveLength`) should be in `.sdata`.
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

Seven rows are flagged ambiguous; check them against the asm before renaming:
- adjacent same-size pairs: `mcmdAuxA/BFXSelect`, `inpGetAuxA/B`;
- spelling variants: `voiceSetPrioriety`;
- `hwDisableHRTF` vs `hwEnableCompressor` at 0x800CBFAC.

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

## Import plan

1. Rename the 348 functions in `config/GHEE91/symbols.txt` from `musyx_map.tsv`, after resolving the seven ambiguous rows. Name `dspSlave` (0x80179C80) and find `dspSlaveLength`.
2. Add splits `musyx/runtime/<unit>.c` with the ranges above, plus `dsp_import.c` (the ucode in `.data`) and `synth_dbtab.c` (data only). Work out each unit's data ranges.
3. Vendor the sources (CC0) into e.g. `src/musyx/`. Add a "musyx" lib to `configure.py` with the XD compiler and flags. The library probably needs a GC/1.3.2-era compiler rather than the game's GC/2.6; this is unconfirmed.
4. Iterate unit by unit with objdiff, starting with the units that match in XD and mkgp2. Check the 7 TTYD-only functions against TTYD's source.
