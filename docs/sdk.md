# Dolphin SDK and network libraries in main.dol

This covers `.text` 0x8004B0CC–0x800AC970: the Dolphin SDK, followed by the network libraries. It was mapped on 2026-11-17 by comparing it with 12 public dtk decomps.

- **Dolphin SDK core:** 96% of functions and 97% of bytes have names.
- **Network code:** the network-settings library (NETCFG), the AVE-TCP stack and the modem driver (MDM) have no public source. The broadband-adapter driver (ETH) has a partial reference in Mario Kart: Double Dash.

## Files

- [`sdk_map.tsv`](sdk_map.tsv) maps all 1,542 functions to a name and unit. Its columns are address, size, name, unit, the references that matched, and a note.
  - Guesses are marked `GUESS` or end in `?`.
  - 59 rows have an `alt:` note where a minority of references disagreed. Most are tiny 8-byte accessors.
  - None of the 175 names already in `symbols.txt` conflict with the map.
- [`sdk_units.txt`](sdk_units.txt) lists the 82 units with their `.text` start and end addresses.

## Method

Link order differs between games, so each reference's SDK functions were first reordered into our library order. Then function sizes were aligned and each name decided by majority vote across 12 decomps. Library boundaries are pinned by the `OSRegisterVersion` call sites.

For AVE-TCP, Nintendont's function-signature table (`PSO_SOPatterns`) was re-implemented and used as the matcher.

## Which SDK

- **Release:** our EXI, SI, PAD, AI, AR, ARQ, DSP, CARD and DVD builds are dated Apr 5 2004, and AVE-TCP reports `SDKVER 20Apr2004`. That is the "4-20-2004" SDK that **doldecomp/dolsdk2004** decompiles.
- **doldecomp/ttyd** vendors that SDK as `libs/dolsdk2004`, with every SDK object marked Matching. It is the best single reference.
- **OS and GX are a Nov 10 2004 rebuild,** newer than any reference. Most of the leftovers are there:
  - an unknown 0x1B0 function in OSReset.c (80050FF8);
  - an unknown 0x90 function in OSExec (8004E444);
  - `Run`, 0x3C in every reference, is split here into 0x28 + 0x14;
  - guessed GX names: `GXLoadLightObjIndx` and `GXLoadPosMtxIndx`;
- **NETCFG, MDM and ETH are dated Aug 2 2004.** Our ETH is newer than Mario Kart: Double Dash's: `ETHInit` is 0x8E8 bytes there against 0x868.

## Libraries

| Library | Start | End | Named | Best reference |
|---|---|---|---|---|
| base | 8004B0CC | 8004B1E0 | 22/22 | TTYD 100% |
| os | 8004B1E0 | 80053848 | 166/170 | TP 156, TTYD 154 |
| exi | 80053848 | 800558F4 | 28/28 | TTYD 100% |
| si | 800558F4 | 800570EC | 24/24 | TTYD 100% |
| db | 800570EC | 800571D8 | 5/5 | TTYD 100% |
| mtx | 800571D8 | 80057CBC | 23/23 | MP6 22/23 |
| vi | 80057CBC | 80059A74 | 19/19 | TTYD 100% |
| pad | 80059A74 | 8005B3BC | 19/19 | TTYD 100% |
| ai | 8005B3BC | 8005BCA0 | 19/19 | XD / MP6 / TP 100% |
| ar + arq | 8005BCA0 | 8005DAD0 | 15/15 | TTYD / XD 13/15 |
| dsp | 8005DAD0 | 8005E564 | 13/13 | TTYD / XD 12/13 |
| card | 8005E564 | 80065584 | 93/93 | XD 88/93 |
| gx | 80065584 | 8006CBDC | 162/164 | TTYD 159/164 |
| texPalette | 8006CBDC | 8006CDC8 | 1/3, plus 2 guesses | |
| amcstubs | 8006CDC8 | 8006CDF8 | 8/8 | TTYD 100% |
| **netcfg** | 8006CDF8 | 8006D98C | 0/15 | no public source |
| odenotstub | 8006D98C | 8006D994 | 1/1 | |
| dvd | 8006D994 | 80071F20 | 89/89 | TP / MP6 86/89 |
| **AVE-TCP 1.27** | 80071F20 | 800A5970 | 39/768 | Nintendont signatures only |
| **mdm** | 800A5970 | 800A8364 | `MDMInit` (guess) at 800A6920 | no public source |
| eth | 800A8364 | 800AC970 | 14/20, plus 4 guesses | mkdd `eth.c` |

- **AVE-TCP:** the signature matches name `avetcp_init` (8009CE74, the function that references the version string), `avetcp_term`, and the `ppp_*`, `dix_*`, `dns_*`, `tcp_*`, `udp_*`, `if_*`, `DHCP_*` and `route4_add` APIs. They mark the layer boundaries but leave the internals unnamed. Two pairs come out ambiguous: `tcp_setsockopt`/`getsockopt` and `tcp_stat`/`getaddr`.
- **ETH:** 11 of our 20 functions match mkdd's by size and 4 more by position (`ETHInit`, `exiinthandler`, `recvsub1`, `readbuffer1`). Two of ours aren't in mkdd at all: 0x19E4 bytes at 800A83F0 and 0xD4 at 800ABE90. mkdd's `ethsec.c`, `md5.c` and `base64.c` were not linked into ours.
- **OdemuExi2** is not in this range: its `DebuggerDriver.c` is linked after MSL_C (see [runtime.md](runtime.md)).

The data, rodata and bss ranges and per-object compiler flags were not checked.

## Imported (matching)

These units are compiled from source and match byte-for-byte, code and data. The sources and headers come from doldecomp/ttyd's `libs/dolsdk2004` (MIT), which vendors doldecomp/dolsdk2004. They live in `src/dolphin/<lib>/`, `include/dolphin/`, `include/dolphin.h`, `include/cmath.h` and `include/libc/`.

| Unit | Code | Functions |
|---|---|---|
| `dolphin/base/PPCArch.c` | 0x114 | 22 |
| `dolphin/exi/EXIBios.c` (`-O3,p`) | 0x1AF4 | 24 |
| `dolphin/exi/EXIUart.c` | 0x5B8 | 4 |
| `dolphin/si/SIBios.c` | 0x16F0 | 22 |
| `dolphin/si/SISamplingRate.c` | 0x108 | 2 |
| `dolphin/db/db.c` | 0xEC | 5 |
| `dolphin/mtx/mtx.c` | 0x6CC | 12 |
| `dolphin/mtx/mtxvec.c` | 0x134 | 3 |
| `dolphin/mtx/mtx44.c` | 0x168 | 2 |
| `dolphin/mtx/mtx44vec.c` | 0x78 | 1 |
| `dolphin/mtx/vec.c` | 0x104 | 5 |
| `dolphin/vi/vi.c` | 0x1DB8 | 19 |
| `dolphin/pad/Pad.c` | 0x1948 | 19 |
| `dolphin/ai/ai.c` | 0x8E4 | 19 |
| `dolphin/ar/ar.c` | 0x1A80 | 8 |
| `dolphin/ar/arq.c` | 0x3B0 | 7 |
| `dolphin/dsp/dsp.c` | 0x1C0 | 7 |
| `dolphin/dsp/dsp_debug.c` | 0x50 | 1 |
| `dolphin/dsp/dsp_task.c` | 0x884 | 5 |
| `dolphin/card/CARDBios.c` | 0x15A8 | 28 |
| `dolphin/card/CARDUnlock.c` | 0x1260 | 6 |
| `dolphin/card/CARDRdwr.c` | 0x290 | 4 |
| `dolphin/card/CARDBlock.c` | 0x404 | 6 |
| `dolphin/card/CARDDir.c` | 0x264 | 4 |
| `dolphin/card/CARDCheck.c` | 0xF3C | 7 |
| `dolphin/card/CARDMount.c` | 0xABC | 7 |
| `dolphin/card/CARDFormat.c` | 0x7E4 | 3 |
| `dolphin/card/CARDOpen.c` | 0x6F0 | 9 |
| `dolphin/card/CARDCreate.c` | 0x350 | 2 |
| `dolphin/card/CARDRead.c` | 0x42C | 3 |
| `dolphin/card/CARDWrite.c` | 0x334 | 3 |
| `dolphin/card/CARDDelete.c` | 0x1FC | 3 |
| `dolphin/card/CARDStat.c` | 0x480 | 3 |
| `dolphin/card/CARDStatEx.c` | 0x340 | 2 |
| `dolphin/card/CARDNet.c` | 0x1E8 | 3 |
| `dolphin/amcstubs/AmcExi2Stubs.c` | 0x30 | 8 |
| `dolphin/odenotstub/odenotstub.c` | 0x8 | 1 |
| `dolphin/dvd/dvdlow.c` | 0xE7C | 21 |
| `dolphin/dvd/dvdfs.c` | 0x72C | 8 |
| `dolphin/dvd/dvd.c` | 0x28EC | 49 |
| `dolphin/dvd/dvdqueue.c` | 0x1F8 | 5 |
| `dolphin/dvd/dvderror.c` | 0x198 | 2 |
| `dolphin/dvd/dvdidutils.c` | 0xF8 | 1 |
| `dolphin/dvd/dvdFatal.c` | 0x30 | 1 |
| `dolphin/dvd/fstload.c` | 0x240 | 2 |

The flags are in `cflags_dolphin` in `configure.py` and copy TTYD's SDK flags; card and dvd add `-char signed`, as TTYD does. The functions that are missing here (for example `PPCMfwpar`, `VIGetRetraceCount` and `SIProbe`) are dead-stripped by the linker. The data symbols in `symbols.txt` for these units were renamed to the names in the linked ELF.

Compiling the sources settled names that the majority vote got wrong or left open: 8005D960 is `ARQReset`, 8005DC50 is `DSPCancelTask` (not `DSPAssertInt`, which is dead-stripped here), and 80071470 and 800715A8 are `DVDCancelAll` (with `DVDCancelAllAsync` inlined) and `cbForCancelAllSync`. It also showed that MSL's `tolower` and `toupper` were swapped in `symbols.txt` (see [runtime.md](runtime.md)).

One source edit: `dvd.c` declares `BB2` and `CurrDiskID` with `ATTRIBUTE_ALIGN(32)`, as Pokémon XD's copy does. Without it `dvd.c`'s `.bss` starts 0x10 too early.

## Import plan

1. Vendor doldecomp/dolsdk2004; the TTYD copy is proven to match. Add DolphinLib-style libs to `configure.py` with these settings:
   - `mw_version "GC/1.2.5n"`;
   - TTYD's `cflags_base`: `-O4,p -inline auto -enum int -fp hardware -char unsigned -Cpp_exceptions off -pragma "cats off"`;
   - `-DDOLPHIN_SDK -DSDK_REVISION=1`.
2. Apply names from `sdk_map.tsv` and split the units from `sdk_units.txt`. Done for every Dolphin SDK library except OS, GX and texPalette.
3. For OS and GX, diff against zeldaret/tp's newer sources to cover the Nov 2004 changes.
4. Port ETH from doldecomp/mkdd `libs/dolphin/eth/eth.c` and adapt it to the Aug 2004 version.
5. Leave AVE-TCP, MDM and NETCFG as asm. Use the Nintendont names only as anchors.
