# Full-source build (`--link-all`)

`python3 configure.py --non-matching --link-all && ninja` links every
**NonMatching** source object too, instead of its asm. The result won't match
the retail files (the checksum step fails by design). It tests that our C/C++
links as a whole program, the first step toward a shiftable/moddable build.
Go back to the normal build with plain `python3 configure.py`.

(The template's own `--non-matching` only links objects marked `Equivalent`;
nothing is, so on its own it still builds the matching files.)

## Status (2026-12-02)

- **start, alone, client, server:** link.
- **main.dol:** blocked by one unit. `game/unk_8001BC04.cpp` (KtieEditor)
  declares its data `extern` by `lbl_` names instead of defining it (45
  undefined symbols).
- **Linker warnings:** "FORCEACTIVE symbol … is not a global symbol" for static
  functions and static initializers are harmless.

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
