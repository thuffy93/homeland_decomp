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

The data, rodata and bss ranges still have to be worked out by following references.

## Version notes

- **MSL_C mixes builds.**
  - The printf family (`float2str` 0x71C, `long2str`, `longlong2str`) matches the 2004+ builds in pikmin2, ttyd and tp.
  - `_fseek` (0x23C), `ftell` (0xA8) and `e_acos` / `e_asin` / `e_pow` match the older builds in bfbb and mkgp2.
- **TRK** is the tp/pikmin2 build, except that `TRKDoWriteMemory`, `TRKDoReadMemory`, `TRKSuppAccessFile` and `TRKTargetAccessFP` match only mkgp2's sizes.
- **Fixes needed in `symbols.txt`:**
  - `InitMetroTRK` is 0x98 bytes, not 0x94: dtk split its trailing `blr` into a gap.
  - 800E0C48 is alignment padding.
- **Guesses to check against the asm:**
  - `__ptmf_scall4` (800CD788).
  - `__setjmp` in `Gecko_setjmp.c` (800CDF08).
  - The order of `labs` and `abs` (800D1E60/70): the two bodies are byte-identical.
  - `islower` (800D1FCC).
- **Named from code, not matched in a reference:** `toupper` and `tolower` (0x24 each here, 0x28 in the references, and in the opposite order: `toupper` is 800D1F84 and `tolower` 800D1FA8, as the compiled `dvdfs.c` confirms), `atoi`, `vsnprintf`.
- **Not located yet:** `.ctors` / `.dtors`, `__init_user` and `_ExitProcess` (`__ppc_eabi_init`). They lie outside this range.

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

## Import plan

1. Rename the functions in `config/GHEE91/symbols.txt` from `runtime_map.tsv`, after checking the guesses. Fix the `InitMetroTRK` size.
2. Add splits with the unit ranges above, and work out each unit's data ranges.
3. Vendor the sources listed above. Add `Runtime`, `MSL_C`, `TRK_MINNOW_DOLPHIN` and `OdemuExi2` libs to `configure.py` with pikmin2's compilers and flags.
4. Iterate unit by unit with objdiff.
