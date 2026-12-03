# Full-source build (`--link-all`)

`python3 configure.py --non-matching --link-all && ninja` links every
**NonMatching** source object too, instead of its asm. The result won't match
the retail files (the checksum step fails by design). It tests that our C/C++
links as a whole program, the first step toward a shiftable/moddable build.
Go back to the normal build with plain `python3 configure.py`.

(The template's own `--non-matching` only links objects marked `Equivalent`;
nothing is, so on its own it still builds the matching files.)

## Status (2026-12-02)

- **main.dol:** links.
  - KtieEditor's data is defined (f2063be2).
  - The TFH renderer's zero-initialized objects are defined at the end of `src/game/unk_80036870.cpp`. Its initialized `.data`/`.rodata`/`.sdata` objects are in `src/linkall/unk_80036870_data.c`.
  - `src/linkall/unk_80036870_data.c` also defines `M2C_STRUCT_COPY`, an m2c leftover called as a function in `src/avetcp/unk_8007F22C.c` (twice). That call still needs replacing with the real struct copy.
- **start:** links.
- **client, alone, server:** `dtk rel make` fails. It only runs once main.elf exists, so these hadn't been reached before. Undefined at REL time:
  - client `lbl_3_data_3854` and alone `lbl_2_data_3854`: Item.cpp's item-description table (0x5CC bytes), declared extern but never defined.
  - server `lbl_4_rodata_6368`: 0x1C00 bytes of `.rodata` in `server/unk_003250.cpp`.

  These RELs need the same treatment for their own units, plus a REL equivalent of `LINK_ALL_EXTRA_DOL` in configure.py.
- **Linker warnings:** "FORCEACTIVE symbol … is not a global symbol" for static functions and static initializers are harmless.

### Declaration fixes found by the full-source link

The link-all build fails when code reaches a large object through small-data (sda21) addressing. That means an `extern` declares it with a type of 8 bytes or less, which the original doesn't do. Two such declarations were fixed:
- `lbl_80170400` in the TFH renderer is a 0x20-byte display list, not an `s32`. fn_800390B0 rose 95.31 → 95.66%.
- `lbl_804605AC` in KtieEditor is the screen-layer array (`unk_800308CC`), not an `int`. fn_8001CB2C dropped 86.11 → 85.55%: the original's unfolded `addi`/`lwz 0` load isn't reproduced yet. The old small-data form scored higher, but it was wrong and made the link impossible.

## Fixed along the way

- **server unk_0A4860:** its `.bss` split now covers `lbl_4_bss_69588` and
  `lbl_4_bss_695A4`, which its source defines. They had been in an auto block,
  so the link-all build defined them twice.
- **Static functions:** `OnWaitClosed__FPv`, `OnErrorClosed__FPv` (client,
  alone, server) and `OnNetError__FPvUc` (client) are `static` in their
  sources, so they're now `scope:local`.

## Next

1. Define KtieEditor's data in its source, so main.dol links.
2. Boot the link-all build in Dolphin. A unit that crashes or misbehaves there
   has a real logic bug; a NonMatching score alone doesn't show that.
3. Shiftability: add padding to one function and check the game still runs.
