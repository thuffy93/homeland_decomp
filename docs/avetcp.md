# AVE-TCP 1.27 in main.dol

ACCESS's AVE-TCP/IP stack from Nintendo's GameCube Network SDK
(`"<< Network SDK - avetcp.a  Ver.1.27 build:May 18 2004 15:21:00>>"`),
0x80071F20–0x800A5970 (211 KB, 768 functions). It has TCP/UDP, PPP, DNS,
DHCP, a dial-script interpreter ("dix") and IPv6. There is no public
source. The MDM and ETH code that follows it (0x800A5970–0x800AC970) is not
covered here and stays in its auto block.

## Compiler and flags

**GC/1.2.5 with the SDK's flags** (`cflags_avetcp = cflags_dolphin`, C).

These functions were written in C and compared instruction by instruction,
operands included, against the original:

- fn_80071F20, fn_80071F24, fn_80071F2C, fn_80071F98
- fn_80071F9C, fn_80072044, fn_80072090, fn_80072098
- fn_80072544, fn_8007261C

| Compiler | Result |
|---|---|
| GC/1.2.5 | all exact |
| GC/1.0, GC/1.1 | also exact on every function tried; the earliest versions, so 1.2.5 is the likelier toolchain for a 2004 SDK |
| GC/1.2.5n (the Dolphin SDK's) | fails `fn_80071F2C`: it schedules the epilogue's `addi r1` before `mtlr`, the original after |
| GC/1.3, GC/1.3.2, GC/2.x | fail several functions badly (different code size) |

- **Optimisation:** `-O4,p` and `-O4,s` both fit. `-O3`, `-O2` and `-schedule off` don't.
- **Older-compiler traits to expect:**
  - The prologue saves LR before `stwu`.
  - `addi rX, rY, 0` is used for register moves.
  - Many functions use `stmw`/`lmw`.
  - **Every named local gets its own stack slot:** `fn_8007261C` needed two extra named locals (`free`, `end`) to reach the original's 0x30-byte frame.
- **Tool:** `build/scratch/` has no checked-in comparator for this. The one used here compiled a C file and diffed its normalised `objdump -dr` against the dtk asm, function by function. That loop is quicker than a full build for a first fit, but the build's report.json is the reference.

## Unit split

There's no map, no padding between functions, and few strings. The units come
from data use instead:

1. Collect, for every function, the `.bss`/`.sbss`/`.data`/`.sdata`/`.rodata`/`.sdata2` symbols it references.
2. Take each symbol's range of referencing functions. Drop symbols referenced over more than 0x4000 bytes of code; those are treated as globals.
3. Merge the overlapping ranges. A file-local static can't be referenced from another object, so a range can't contain a unit boundary.
4. Start a unit at each merged range's start. Ranges under 0x300 bytes join the previous unit, to keep the split coarse.
5. Add one boundary by hand at `route4_add` (0x8009D1D0), where the socket API functions start.

That gives 33 `.text`-only units, `avetcp/*.c` in `config/GHEE91/splits.txt`.
They're named after the API they contain (`ppp`, `dix`, `dns`, `avetcp_init`,
`api`, `dhcp`, `ether`) or `unk_<address>`. Their data stays in the auto data
blocks; give a unit its data ranges once its statics are known.

The split is approximate:
- **Too coarse:** a unit may hold several original files.
- **Wrong boundary:** if a function's statics turn out to live with its neighbour, move the boundary.

Splitting a unit further, or moving a boundary, costs nothing while the unit is asm. Once a unit is Matching, its boundaries are confirmed.

| Unit | Bytes | Unit | Bytes |
|---|---|---|---|
| unk_80071F20 | 0x7C | unk_80084800 | 0xC1C |
| unk_80071F9C | 0x468 | dns | 0x28EC |
| unk_80072404 | 0xAF8 | unk_80087D08 | 0x1224 |
| unk_80072EFC | 0x7C4 | unk_80088F2C | 0x1328 |
| unk_800736C0 | 0x16B4 | unk_8008A254 | 0x1168 |
| unk_80074D74 | 0xC88 | unk_8008B3BC | 0x562C |
| ppp | 0x4670 | unk_800909E8 | 0x2F90 |
| unk_8007A06C | 0x16FC | unk_80093978 | 0x6B58 |
| unk_8007B768 | 0x1EAC | unk_8009A4D0 | 0x478 |
| unk_8007D614 | 0x1410 | unk_8009A948 | 0x1A58 |
| unk_8007EA24 | 0x808 | avetcp_init | 0xE30 |
| unk_8007F22C | 0xE08 | api | 0x22B0 |
| unk_80080034 | 0x13E4 | dhcp | 0x2258 |
| unk_80081418 | 0x874 | unk_800A16D8 | 0x794 |
| unk_80081C8C | 0x1A98 | ether | 0x20A0 |
| dix | 0x10DC | unk_800A3F0C | 0x894 |
| | | unk_800A47A0 | 0x11D0 |

## Done so far

- **`avetcp/unk_80071F20.c`:** a name-to-value table lookup and three stubs. 4 of 4, **Matching**.
- **`avetcp/unk_80071F9C.c`:** the default configuration tables (buffer pools carved out of one static area, `lbl_80488848`), small accessors and the timer task start/stop. 16 of 17, 95.9%.
  - **The miss:** `fn_800720D4` (89%) is register allocation. The original keeps the pool base in r10 and the eight name strings in r26–r31; ours gives the base r26.
  - **The strings:** they're short literals in `.sdata2`, declared here as small `extern const char[]` arrays so they get `sda21` addressing.
  - **Branch shape:** `fn_800723A0` needed `if (a < 0 || b < 0) return;`. Nested ifs, `goto`, `break` and empty-else forms all compile to a different branch shape.

## How to continue

1. Pick the next unit by size or by API interest. Small ones: unk_8009A4D0 (a TCP receive path, 0x478), unk_800A16D8, unk_8007EA24, unk_80081418 and unk_800A3F0C.
2. Draft with m2c from `build/GHEE91/asm/avetcp/<unit>.s`, as C. Then fix types against the original's register use and `extsh`/`extsb` patterns.
3. Shared structures will emerge: the socket table, the pool area at `lbl_80488848`, and the lock/thread wrappers fn_800741A8 (lock), fn_80074188 (unlock), fn_80074528 and fn_800745A8 (thread resume/start). Put them in an `include/avetcp/` header as they become clear.
4. **Name functions** where the API name is known. The 53 already-named APIs keep their names; game code calls them.
5. **Flag a unit Matching** only after `rm -f build/GHEE91/ok` and a clean "5 files OK". Then give the unit its data ranges in splits.txt if it has statics.
