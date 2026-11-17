# Runtime, MSL_C, OdemuExi2 and MetroTRK in main.dol

The code after MusyX, from 0x800CD370 to the end of `.text` at 0x800E2460, together with `.init` and `extab`, is the CodeWarrior runtime, the C standard library (MSL_C), the debugger driver and the MetroTRK debug stub. They were identified on 2026-11-17 by comparing them with public dtk decomps.

**Coverage:** 309 of the 313 `.text` functions have a same-name, same-size counterpart in at least one reference. The other 4 were named from their code, and 2 of those names are guesses. [`runtime_map.tsv`](runtime_map.tsv) maps every address to a name and unit. Its columns are address, size, name, unit, the references that matched, and a note.

No single reference matches all four libraries; each has a different best match.

## Libraries

Link order is Runtime, MSL_C, OdemuExi2, TRK.

| Library | Range | Functions | Best reference (functions / bytes matched) |
|---|---|---|---|
| Runtime | 800CD370–800CE12C | 30 | pikmin2 27 / 89%; tp and mkgp2 about the same |
| MSL_C | 800CE12C–800DBCF0 | 114 | bfbb 101 / 93%, pikmin2 98 / 90%; all references together cover 100% of bytes |
| OdemuExi2 (`DebuggerDriver.c`) | 800DBCF0–800DC770 | 14 | identical in every 2004+ reference |
| TRK_MINNOW_DOLPHIN | 800DC770–800E2460 | 155 | mkgp2 147 / 98%; references together cover 100% |
| `.init` | 80003100–80005544 | 15 | tp: same addresses and sizes |

### Units

- **Runtime:**
  - `__va_arg`, `global_destructor_chain`, `CPlusLibPPC`
  - `NMWException` (to 800CD6F4), `ptmf` (to 800CD7B0), `runtime` (to 800CDE8C), `__init_cpp_exceptions` (to 800CDF08)
  - `Gecko_setjmp` (guess, to 800CE00C), `Gecko_ExceptionPPC`, `GCN_mem_alloc`
- **MSL_C:**
  - `abort_exit` … `printf` (800D3124–800D5300)
  - `qsort`, `rand`, `scanf`, `signal`, `string`, `strtold`, `strtoul`
  - `uart_console_io_gcn` (800D80C8), `wchar_io`
  - `e_acos` … `w_pow`, `math_ppc`
- **TRK:**
  - `mainloop` … `targimpl`, which ends at 800E0C48 followed by 8 bytes of padding
  - `targsupp.s` (800E0C50), `mpc_7xx_603e`, `dolphin_trk` (800E0FE0), `main_TRK`, `dolphin_trk_glue`
  - `targcont`, `target_options`, `mslsupp`, `UDP_Stubs`
  - `EXI2_DDH_GCN/main` (800E1ABC), `CircleBuffer`, `EXI2_GDEV_GCN/main` (800E2068), `MWTrace`, `MWCriticalSection_gc`
- **`.init`:** `__start.c` 80003100–80003458, `__mem.c` to 80003590, `mem_TRK.c` to 800035E4, `exception.s` to 80005518, `dolphin_trk.c` (`__TRK_reset`) to 80005544.
- **`extab` / `extabindex`:** 80005600–80005628 and 80005640–80005664 all belong to `NMWException.cp` (`__destroy_arr`, `__construct_array` and the partial-array destructor).

The data, rodata and bss ranges of every unit are in `config/GHEE91/splits.txt`. They were found by following references in the asm.

## Version notes

- **MSL_C mixes builds.**
  - The printf family (`float2str` 0x71C, `long2str`, `longlong2str`) matches the 2004+ builds in pikmin2, ttyd and tp.
  - `_fseek` (0x23C), `ftell` (0xA8) and `e_acos` / `e_asin` / `e_pow` match the older builds in bfbb and mkgp2.
- **TRK** is version 2.0, as in mkgp2. `TRKDoWriteMemory`, `TRKDoReadMemory`, `TRKSuppAccessFile` and `TRKTargetAccessFP` match only mkgp2's sizes. See "Imported (matching)" for the other differences.
- **`symbols.txt` fixes (done):**
  - `InitMetroTRK` is 0x98 bytes, not 0x94: dtk had split its trailing `blr` into a gap.
  - 800E0C48 is alignment padding before `targsupp.s`.
- **Guesses, all confirmed by the matching build:**
  - `__ptmf_scall4` (800CD788).
  - `__setjmp` in `Gecko_setjmp.c` (800CDF08).
  - The order of `labs` and `abs` (800D1E60/70).
  - `islower` (800D1FCC).
- **Named from code, not matched in a reference:** `toupper` and `tolower` (0x24 each here, 0x28 in the references, and in the opposite order: `toupper` is 800D1F84 and `tolower` 800D1FA8, as the compiled `dvdfs.c` confirms), `atoi`, `vsnprintf`.
- **Located since:**
  - `.ctors` is at 800E2460 and `.dtors` at 800E2760.
  - `__init_user`, `__init_cpp` and `_ExitProcess` are in `__ppc_eabi_init.cpp`, `.text` 800537B4–80053848, in the `os` lib.

## Sources and compilers

- **Runtime, TRK, `__start` / `__mem` and DebuggerDriver:** projectPiki/pikmin2, where all of them are marked Matching, or zeldaret/tp (`PowerPC_EABI_Support/`, `TRK_MINNOW_DOLPHIN/`, `odemuexi2/`).
- **The TRK files with the 4 differing functions** (`msghndlr`, `support`, `targimpl`): naari3/mkgp2-decomp.
- **MSL_C:** start from pikmin2. Take `FILE_POS.c` and `e_acos` / `e_asin` / `e_pow` from mkgp2, where they match.
- **Compilers:**
  - pikmin2 builds Runtime, MSL_C and TRK with **GC/2.6**, the game's own compiler, with `-use_lmw_stmw on -str reuse,readonly -common off -inline auto,deferred`.
    - TRK adds `-sdata 0 -sdata2 0`, and `serpoll` uses `-sdata 8`.
    - `NMWException` needs `-Cpp_exceptions on`.
  - OdemuExi2 uses **GC/1.2.5n**.
  - tp and mkgp2 use GC/2.7 for some of these. Try pikmin2's setup first; that this is the right choice is unconfirmed.

## Imported (matching)

All four libraries and the `.init` startup units are split, compiled from source and matching. `ninja` still reports "5 files OK", and game-code progress is unchanged.

| Library | Units | Code bytes | Functions | Data bytes |
|---|---|---|---|---|
| `Runtime.PPCEABI.H` | 11 | 3828 | 34 | 284 |
| `MSL_C` | 59 (3 data-only: `errno`, `locale`, `float`) | 56260 | 113 | 6392 |
| `OdemuExi2` (`dolphin/OdemuExi2/DebuggerDriver.c`) | 1 | 2688 | 14 | 25 |
| `TRK_MINNOW_DOLPHIN` | 30 (2 in asm: `targsupp.s`, `__exception.s`) | 31896 | 159 | 13944 |
| `os` (`__start.c`, `__ppc_eabi_init.cpp`) | 2 | 1004 | 11 | 8 |

### Layout

- **Sources:**
  - `src/Runtime.PPCEABI.H/`, `src/MSL_C/` and `src/TRK_MINNOW_DOLPHIN/`.
  - `src/dolphin/os/__start.c` and `__ppc_eabi_init.cpp`.
  - `src/dolphin/OdemuExi2/DebuggerDriver.c`.
- **Headers:**
  - `include/PowerPC_EABI_Support/{Runtime,MSL_C,MetroTRK}` hold pikmin2's headers.
  - `include/PowerPC_EABI_Support/include/` is a lib-only include root. It holds the libc headers, `types.h`, and minimal `Dolphin/*.h` stand-ins.
  - `cflags_runtime` puts this root before `include`, so the game's `types.h` and `include/libc` are untouched, and no game code sees these headers.
- **Flags:** `configure.py` has `cflags_runtime` and `RuntimeLib`, which build with GC/2.6 and pikmin2's flags.
  - TRK adds `-sdata 0 -sdata2 0`. `serpoll`, `ddh/main` and `gdev/main` use `-sdata 8`.
  - `NMWException` and `Gecko_ExceptionPPC` add `-Cpp_exceptions on`.
  - `__start.c`, `__ppc_eabi_init.cpp` and `DebuggerDriver.c` are `DolphinLib`s, built with GC/1.2.5n and the SDK flags. `DebuggerDriver.c` adds `-inline auto,deferred`, as in TTYD.

### Sources and edits

All sources are CC0, except `DebuggerDriver.c`, which is MIT.

- **Runtime:** from pikmin2, with these exceptions:
  - `Gecko_setjmp.c` comes from doldecomp/forecast. It holds `__setjmp`; `longjmp` is dead-stripped.
  - `ptmf.c` is rewritten from tp's to add `__ptmf_cmpr` and `__ptmf_scall4`, which the RELs call. pikmin2 has both as stubs.
- **`.init`:**
  - `__start.c` and `__ppc_eabi_init.cpp` come from tp, which has the same `.init` layout. Only the includes and the `__flush_cache` prototype changed.
  - `__mem.c` is in the Runtime lib.
  - `mem_TRK.c`, `__exception.s` and `dolphin_trk.c` (`__TRK_reset`) are TRK units.
- **OdemuExi2:** `DebuggerDriver.c` comes from doldecomp/ttyd's dolsdk2004 (MIT). `macros.h` is replaced by the one macro it uses.
- **TRK is version 2.0, like mkgp2's**, not pikmin2's 2.6. The differences:
  - `msghndlr.c`, `support.c` and `targimpl.c` come from naari3/mkgp2-decomp.
  - `nubinit.c` prints "v2.0".
  - `CircleBuffer` is 0x1C bytes, with no `_1C` field.
  - `mslsupp.c` has no `__close_console`; MSL_C's 8-byte stub is used.
  - `targsupp.s` is aligned to 16, not 32.
- **MSL_C:** from pikmin2, with these exceptions:
  - From tp: `signal.c`, `w_acos.c`, and the bodies of `abort`, `printf`, `fprintf`, `atoi` and `__close_console`.
  - From mkgp2: `e_acos.c`, `e_asin.c`, `e_pow.c` and an inline 4-step sqrt.
    - `e_pow` needs the `PLATFORM_GCN` `ldexp` branch. With the other branch, objdiff still reports 100% but the DOL differs.
  - From 999sian/fsa-decomp: `qsort.c`.
  - Hand edits:
    - `FILE_POS.c`: there is no newline count in text mode, and `_fseek` calls an inlined `_ftell`.
    - `float.c` adds `__float_min`.
    - `ctype.c` keeps `toupper` and `islower` out of line.

### Config changes

- **`symbols.txt`:**
  - Every data symbol in these units now has the linked ELF's name and scope.
  - The `extab` / `extabindex` symbols are renamed to the compiler's `@NNN` names.
  - `InitMetroTRK` is 0x98 bytes.
  - Named from compiled code:
    - Runtime: `__ptmf_scall4`, `__setjmp`, `__dt__26__partial_array_destructorFv`.
    - `.init`: `TRK_memset`, `TRK_memcpy`, `__TRK_reset`.
    - MSL_C: `labs` / `abs` (the guessed order is right), `islower`, scanf's `parse_format`.
  - `GCN_mem_alloc.c` calls `OSFreeToHeap`, `OSSetCurrentHeap`, `OSInitAlloc` and `OSCreateHeap`. These live in game code at 80017B54–80017CA4. `__OSCurrHeap` is at `.sdata` 804D56B8.
  - Game code reads two of the renamed data symbols: `__float_max` (804D6CDC) and `__float_epsilon` (804D6CE0).
- **`config.yml`:** relocations to `.init` 80004000 and 80005000 are blocked. They are flag constants in game `.data` (`lbl_800FFF00`), not pointers into the exception vectors.
- **`splits.txt`:** `.ctors` and `.dtors` are out of `.text` order. `__init_cpp_exceptions` owns the first `.ctors` entry and the `.dtors` entries at 800E2760–800E2768. `global_destructor_chain` owns `.dtors` 800E2768–800E276C. This matches pikmin2.

### Pitfall

objdiff can report 100% for a function that the compiled object lacks. Only the SHA check proves a match.
