# main.dol game code: status and open problems

This page covers main.dol's game code (0x800056A0–0x8004B0CC): which units don't match yet, and why. The units below are as of 2026-12-24. The AVE-TCP network stack is covered in [avetcp.md](avetcp.md), and the off-the-shelf libraries are imported and nearly all matching; see [sdk.md](sdk.md), [musyx.md](musyx.md), [runtime.md](runtime.md) and [code_scope.md](code_scope.md). Each unit's `NONMATCHING` comment has the latest notes on what was tried; where it and this page differ, trust the comment.

## Units still NonMatching (2026-12-24)

### Can never match on this disc
- `MenuRingYesNo.cpp` (MenuRingYesNo) and `ktie_editor_digits.cpp`: the r3 translation patch overwrote bytes inside their compiler-generated RTTI. MenuRingYesNo is already 100% in code and data. Both would match against a retail GHEJ91 disc.

### Data only
- `unk_800210A4`: it holds only orphan `.sdata2` constants.

### Being polished
- `unk_80036870`: the 14 KB TFH renderer, 54/59. Its globals (gTFHCamera, gTFHViewMtx, gTFHMaterial and others) and its helper signatures are known. Still open: QueueNodeUpdate, QueueVisibleNodeUpdate and SetRenderFog (about 98%, registers), PrepareFrameDraw and fn_80037E6C (99.8%).
- `MenuFrameRing.cpp` (MenuFrameRing): 14/15. DrawRingItem (99.9%): the inner rectangle's offset and width swap f1 and f3.

### Near-misses
These differ only in register allocation or scheduling unless noted.

| Unit | What it is | State |
|---|---|---|
| `draw_2d.cpp` | 2D drawing on the GX FIFO | 34/35; DrawFilledRectFadeBorder differs only in temporary registers |
| `FrameSystemMessage.cpp` | FrameSystemMessage | 12/14; AddLine epilogue scheduling (`addi r11,r1,32` placed earlier in ours) |
| `menu_stack.cpp` | MenuStack | 18/19; prologue order in MenuAtOffset |
| `MenuFrameScroll.cpp` | MenuFrameScroll | Input: `row` is CSE'd, so `mLines - 1` gets r3 first |
| `MenuFrame.cpp` | MenuFrame | `__sinit` (96.2%): the original loads `sFocusedColor` one slot later |
| `TFHFCurveMaterialTexture{Offset,Tiling}{U,V}` | TFH curves | 99.4%: the second virtual call loads `mIndex` after the vtable in ours (a local target pointer, a named Evaluate temporary, `(const u32)mIndex`, autowrap and a 15-minute permuter run didn't help). BlendWeight matched in batch 60 with `(const u8)mIndex` |
| `comp_decompress.cpp` | COMP decompressor | one `li`/`lwz` pair scheduled differently |
| `Font.cpp` | Font.cpp | 19/22; PutFontText (99.7%), DrawFullWidthNumber (99.5%), NextGameFontGlyph (94.8%) |
| `catmull_rom.cpp` | spline point | fn_800091C0 (86%): float register and scheduling differences (sound_3d.cpp matched in batch 60: `dx -= c` in place keeps the offset's FPR) |

## Lessons

The details are in the commit messages (`git log -- src/game include/game/main`).

### How mwcc allocates registers
Found with `tools/mwcc_debug.sh`:
- **Coloring order:** named variables first, then temporaries from the highest virtual register down. Values the front end's CSE reused are colored last.
- **CSE'd values:** a swap involving a CSE'd value needs a source change that stops the CSE. Reordering declarations won't fix it.
- **Leaf functions:** the first-declared local gets the lowest volatile register.
- **Declaration-order search (2026-11-27):** `tools/codegen/declfit.py <unit> <symbol> [--perm N] [--dry]` reorders a function's leading plain declarations (swap hill-climb, or every order of the last N) and keeps the best odiff score. It works for any module's unit and follows wrappers and `source=` to the shared file; it skips declarations whose initializer calls a function. Run on 163 near-misses (90–99.99%) in main.dol, the server god units and the shared SerLoader/FieldDiscLoader/Host115628 sources: only 21 had two or more reorderable declarations. TFH renderer `LoadMaskSpecularLights` (98.75 -> 100%) and `SortByLayer` (98.33 -> 100%) became exact; KtieEditor `fn_8001D22C` and `fn_8001E3A0` rose slightly. The other 17 (FrameSystemMessage::Draw, CreateSaveFile, fn_80029A78, GodAreaTile::Draw, CastSummon/CastBox, OnHeader, ...) are not declaration-order misses.

### Lessons from round 26 (2026-12-24)
- **All exact but not Matching:** compare the REL's relocation tables as well as its sections. CControllablePlayer passed 0 where the original passes a cancel handler; every score was 100 and only the relocations showed it.
- **Emission order:** an `extern "C"` on each definition also delays the weak inline functions those definitions use. One shared block fixes the order.
- **A repeated bounds check** can be a separate count check (`if (mCount <= 0) HANG();`) before the first element is read.
- **`IsEnabled` on ring items** returns `int` but its result is tested as a byte: write `(u8)` at the call.

### Lessons from round 27 (2026-12-24)
- **Test every optimizer pragma again after a structural fix.** Four in unk_80036870 were hiding wrong source: once the source was right, the functions were exact without them.
- **A `const` pointer** (parameter or local) lets field loads move ahead of other code, into the prologue.
- **Parameters in r30/r31 in the original but in low saved registers here** mean the original keeps more values in locals and passes them to calls. Look for those before trying declaration orders.

### Codegen patterns from round 25 (2026-12-23)
- `bool b = x == k ? true : false;` can colour differently from `bool b = x == k;` (sound.cpp's fn_80029A78, 99.65 -> 100%).
- Write `y - 12 + mFrame` and `y + 12 + mFrame` in the call instead of naming `y + mFrame` first (both DrawWindows).
- Two `s16` results that travel together are a small struct local, not two locals (loading_screen's `IconSize`, message_log's `LogPos`). Set its members one by one: copying the struct moves the function to the end of the unit.
- Index the array each time (`sChannels[i].mId`) instead of keeping an element pointer when the original has one induction variable too few.
- A constant the original loads instead of folding was passed by `const` reference to an inline (KtieEditor's `SetCursor`).
- Locals numbered after the caller's own belong to an inlined helper (message_log's `AddLine`).

### Codegen patterns from batch 45 (2026-11-28)
- `c == 0x814A || c == 0x814B` is merged into a range check by our compiler but not in the original: compare `(u32)c`.
- An int times float constant with the conversion first (`fmuls conv, k`): write `t / 4.0f` instead of `t * 0.25f`.
- A field loaded before an earlier store (MenuFrameRing::Init's layout radius) means a `const` pointer parameter.
- A global `Color` initialized from a constructed temporary with one `lwz/stw` from the stack slot: a non-POD word type whose constructor takes `const Color&` and copies the word (KtieEditor's `KColorWord`).
- `x = y = v` stores in the other order from `y = x = v`; try both.
- An unreferenced `static Color` in a unit's `.sbss` right after the common colours shows up only as an extra constructor call in the `__sinit`.

### Functions emitted at the end of the TU
Each of these moves a function to the end of the translation unit:
- an implicit `operator=`;
- an implicit copy constructor, including copying a Color or a MsgWriter;
- an inline member of a class template that hasn't been instantiated yet.

Use user-declared special members or macro-generated plain classes instead.

### Pooled-list Find/Erase
- The iterator must be trivially copyable.
- `Erase` takes it by value.
- Removal goes through an inline `bool Remove(const T& v) { return Erase(Find(v)); }`.

See `include/game/main/MenuList.h` and `PoolList.inc`.

### Splits
- A unit's `.data` runs from the end of the previous unit's vtable to the end of its own.
- A constructor that a `__sinit` calls out of line, sitting right after that `__sinit`, is the first function of the NEXT unit, not an inline copy (GameSettings, StatLog, DiscQueue). Define it non-inline there; MWCC always inlines a same-TU inline ctor into the `__sinit`. disc_system.cpp matched this way (2026-11-28), with its unreferenced image block `lbl_800FFF00` in `force_active:`.
- `__sinit`-only units go in FORCEFILES (`config/GHEE91/ldscript.lcf`).
- Unreferenced functions that must survive go in `force_active:` in `config.yml`, because dtk strips the flag from `symbols.txt`.

### Don't trust objdiff alone
objdiff can show 100% for a function while the DOL still differs, because of weak inline placement. Only the SHA check proves a match.

## Coordination with the REL work

REL code calls many main.dol functions by their `fn_`/`lbl_` names. Before renaming a main.dol symbol, grep `src/` and `include/`. A name shared with the RELs is changed in one commit that renames the symbol and updates the REL sources together (as with `__nw__FUli`, the MenuRing constructor and MemReader).
