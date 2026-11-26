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

- **`avetcp/unk_8009A4D0.c`:** handing received TCP data to the user (copies from the receive ring into the user's buffer in up to two pieces, then calls back; a closing connection reports -7 or -11). 2 of 2, **Matching**. It owns the two jump tables at .data 0x80176478-0x801764D8 (added to splits.txt).
- **`avetcp/unk_800A16D8.c`:** the buffer allocator, a Fibonacci buddy system (block header 0x20 bytes, six free lists `lbl_804A39C8`, level sizes `lbl_804D6AF8`). 5 of 9, 77%. Free/alloc/init/split are 64-87%: the original hoists the list base and size table differently; macros, list-pointer locals and auto-inlined helpers were tried (index-local macros are best so far; static helpers get emitted as extra functions).
- **`avetcp/unk_80081418.c`:** buffer cursors (`BufCursor`: an address plus a kind; kind 2 is a packet-buffer handle resolved through `lbl_804A2320`), the Internet checksum over an `IoList` of pieces (`fn_8008150C`, 92%; one address computation's load order) and a table of 0x9C-byte work slots. 9 of 12, .text 90.5% (`fn_8008190C` 83%, `fn_80081840` 89%).
- **`avetcp/unk_800A3F0C.c`:** PPPoE sessions (one, 0xE18 bytes, `lbl_804A82F0`): find by discovery cookie or session ID, the receive dispatch (`fn_800A4114`, 99.2%: the original gives each address-taken u16 a 4-byte slot), session open (`fn_800A45AC`, 95.4%), the session header for outgoing frames (ethertype 0x8864), close, module start/stop. 6 of 12, .text 96.7%.
- **`avetcp/unk_8007EA24.c`:** Van Jacobson TCP/IP header decompression (RFC 1144, the BSD `sl_uncompress_tcp` design), with `GETBYTE`/`DECODE` macros for the inlined byte reader. 96.5%: the two parameters get r27/r28 where the original has r30/r31.
- **`avetcp/unk_80072EFC.c`:** the stack's memory layout (`AveConfig`, the size it needs, carving the caller's block) and each module's default-settings fill function. 28 of 33, .text 99.1%; the fills were generated from the asm (`tools/avetcp/fillgen.py`: each store in order with its width), the rest differ only in temporary registers.
- **`avetcp/unk_80084800.c`:** the network interfaces (`IfEntry`, 0x34 bytes: flags, MTU, the driver's `IfOps`): add, remove, the checked calls into the operations, the flag tests and the MTU. 18 of 24, .text 98.5%.
- **`avetcp/api.c`:** the socket API, all 34 functions written: routes, raw IP and UDP sockets (`udp_open`, `udp_send` and the receive callbacks), TCP (`tcp_create/bind/listen/connect/accept/send/receive/cancel/abort/delete` and their completion callbacks), and `if_up/down/config`. 12 of 34, .text 95.2%. The blocking calls share one pattern: a `TcbWait` (busy, sleeping, done, called back synchronously) in the connection, a timeout in 100 ms ticks, then sleep on the wait's thread queue. Misses: frame size where a named result costs a stack slot (`fn_8009E4F0`/`E58C`, 99.5%), one register the original reuses (`fn_8009D594`, `fn_8009DB58`), and the completion callbacks (`fn_8009DCDC`, `fn_8009EB78`) whose parameter types aren't settled.
- **`avetcp/dns.c`:** part of the resolver (7 of 33 written): its state (`DnsState`, 0x40 bytes, `lbl_804A2238`) with the server, buffer, socket, name, request and query tables, `dns_init/term/close`, the tick, the next-server pick and the label encoder. 1 of 33, the written ones at 68-100%.
- **Shared header additions (batch 4):** `IoVec`/`IoList` (moved from unk_80081418.c), `TcbWait`, and `Tcb` fields for the waits (0x2A4-0x2C8), `m1FC`, and the timeouts and their tick counts (0x544-0x558).
- **Shared header:** `include/avetcp/avetcp.h` has `BufCursor`, `PktBuf`/`PktTable` (`gPktTable`), `Tcb` (a TCP connection, 0x55C bytes, `gTcbTable`) and the copy/cursor helpers.

### Patterns learned (batch 2)

- **m2c needs labels for main.dol's jump tables:** dtk writes them as `fn+0xNN` with no label in the text. `tools/avetcp/prep.py` adds `.L_<addr>` labels at the targets and rewrites the tables; `tools/avetcp/m2cunit.sh <unit>` then drafts every function of a unit into `build/avetcp_m2c/`.
- **Small data vs .bss:** an `extern T* x;` of 4 bytes gets `sda21` addressing; when the original uses `@ha/@l` (the object is in .bss), declare it unsized (`extern T* x[];`) and use `x[0]`. Arrays with a known small size in .sdata need their size (`extern u8 t[8];`) to get `sda21`.
- **Switch trees:** list the do-nothing cases explicitly (`case 1: break;`, `case 4: break;`); the comparison tree follows the full case set.
- **Duplicated case bodies:** where the original repeats a body per case (no shared block), write the cases separately.
- **Loops:** the order of the `for` step matters (`s++, i++` vs `i++, s++`), and so does the declaration order of the loop variables (it decides the registers).
- **One variable per value:** with this compiler a named local keeps its own register; reuse a variable where the original does (`p += n` rather than a second pointer), and use a separate local where it copies a value (`n = count > len ? len : count` into a signed `n`).
- **Busy-wait loops** written as "call; while (flag) { call; }" match where `do/while` doesn't.

### Patterns learned (batch 3)

- **A `beq` to the code followed by a `b` past it is a one-case `switch`** (`switch (flags) { case 1: ...; default: ... }`); `if`/`else` in either order gives `bne`.
- **Named locals and the frame:** an address-taken local gets a stack slot, and so does each inline function's local; plain locals in registers don't. When the frame is too big, look for a local only used to hold a value (fn_8008150C's `PktBuf* e`); when too small, the original has another address-taken local or a 4-byte slot per u16.
- **A value held in a local becomes `lwz r0` + `mr r12`:** call a function-pointer field directly (`e->mOps.op(...)`) rather than through `IfOp f = e->mOps.op`.
- **Pass-through arguments:** when a wrapper's temporaries avoid r3-r6, the call forwards the wrapper's own arguments (`fn_80085090(n, a, b, c)` calls `op(n, a, b, c)`).
- **Struct copies:** a run of `lwz`/`lwz`/`stw`/`stw` pairs is a struct assignment (`*(Words40*)dst = *(Words40*)src`).
- **Sign of a halfword load follows the destination:** to get `lha` from a `u16` global, store it into an `s16` field (`*(s16*)(p + 4) = (s16)g`).
- **Pool addresses past 64 KB:** one `u8* hi = pool + 0x10000` and offsets from it reproduce the single `addis`.

## How to continue

1. Pick the next unit by size or by API interest. Small ones: unk_8009A4D0 (a TCP receive path, 0x478), unk_800A16D8, unk_8007EA24, unk_80081418 and unk_800A3F0C.
2. Draft with m2c from `build/GHEE91/asm/avetcp/<unit>.s`, as C. Then fix types against the original's register use and `extsh`/`extsb` patterns.
3. Shared structures will emerge: the socket table, the pool area at `lbl_80488848`, and the lock/thread wrappers fn_800741A8 (lock), fn_80074188 (unlock), fn_80074528 and fn_800745A8 (thread resume/start). Put them in an `include/avetcp/` header as they become clear.
4. **Name functions** where the API name is known. The 53 already-named APIs keep their names; game code calls them.
5. **Flag a unit Matching** only after `rm -f build/GHEE91/ok` and a clean "5 files OK". Then give the unit its data ranges in splits.txt if it has statics.

### Patterns learned (batch 4)

- **The handle mask:** the API wrappers mask the handle in place (`h &= ~0xC00;`), not into a new local; the masked handle then gets the lowest saved register. Where the masked value is computed before a second argument check, put it right after the first check.
- **No separate result local** where the original keeps the result in the register it frees (`h = fn(h, ...); UNLOCK(); return h;`); a named local costs a stack slot with this compiler even when it lives in a register.
- **int numbers compared as s16:** a number returned from an allocator and passed on without `extsh` but compared with `extsh.` is an `s32` variable compared as `(s16)n < 0`, from an `s32`-returning function.
- **Callback types:** a callback that receives a connection number and a result without extra `extsh` takes `s32` parameters.
- **m2c misreads leftover argument registers:** check calls whose argument came straight from an incoming parameter register (fn_8009DAB0's first copy is from its second parameter, not a constant).
