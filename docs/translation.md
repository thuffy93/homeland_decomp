# Translation map

This page lists where Homeland's player-facing Japanese text lives, how much there is, and what is needed to change each kind. It is based on surveys of the GHEE91 (r3) disc made on 2026-11-16. Disc formats are described in [disc_layout.md](disc_layout.md).

## Summary

| Where | Amount (unique) | r3 coverage | Status |
|---|---|---|---|
| CNDY event scripts in `all.bin` (NPC/event dialogue) | 42,408 strings | ~200 lines | **Editable at any length.** Confirmed in Dolphin. |
| Code module data, RELs: names, descriptions, menus, messages | 5,380 strings | ~157 strings (3%) | **Editable at any length** (`tools/relstr.py`). Confirmed in Dolphin. |
| Code module data, `main.dol`: chat words, system/connect messages | ~335 strings / 6 KB | ~42 | Needs a DOL string tool |
| Textures with drawn-in Japanese | ~178 images (~135 unique) | none | Needs a TPL encoder |
| Movies (`movie/*.h4m`) | unknown | none | No decoder here; no public encoder |
| `netcfg.dol` (Nintendo network setup app) | ~174 strings | none | Out of scope unless wanted |
| Rest of `all.bin` (11,409 raw entries + 2,319 COMP archives) | **none** | | Nothing to do |

Every raw entry and every COMP archive member was scanned for Shift-JIS text, and none was found. Apart from the scripts, `all.bin` holds no text. `opening.bnr` is already in English.

## Code modules

The full per-string listing came from a survey run with these columns: module, address, unit, storage, category and r3 status. Counts below are unique strings, because alone, client and server share most of them.

| Category | Strings | KB | Storage |
|---|---|---|---|
| Real-world city list for picking a world's location (`unk_01C748` / `unk_084644` / `unk_0E0210`, identical in the 3 RELs) | 2,845 | 36.7 | `char*` table |
| Creature/NPC names | 534 | 7.8 | struct pointer field |
| Battle/action messages | 416 | 11.0 | `char*` table |
| Technique names + descriptions | 412 | 7.4 | struct pointer |
| Item names | 325 | 4.7 | `char*` table |
| Item descriptions | 323 | 11.5 | struct pointer |
| Area/zone names | 302 | 5.4 | mixed; 154 in fixed `char[0x30]` (server `GodStateHandler`) |
| Chat word list (main `unk_8001BC04`) | 160 | 1.6 | `char*` table |
| God-mode/hosting UI | 148 | 4.3 | mixed |
| Accessory/costume names | 120 | 3.5 | struct pointer |
| Network error messages | 88 | 5.5 | fixed `char[0x104]` (~60 bytes used) |
| System messages (memory card, disc) | 64 | 4.0 | `char*` table |

**97% of these strings are reached through a pointer**: 15,319 of 15,765 references. In the RELs every such pointer has a REL relocation entry, and in `main.dol` the pointers are plain addresses. A tool can therefore put longer English strings in new space and repoint the references, with no code changes and no decompilation needed. Only the 446 fixed-array strings have hard length limits. The network messages already have room to spare, so the 48-byte zone-name slots are the real limit.

### Damage left by r3

r3 overwrote strings in place. About 14 of its English strings ran past their slot and clobbered the start of the next string, so the following string now displays as garbage. One example is client `0x11AFA` `"　Ｄａｍａｇｅ"` running into 「たしかな てごたえ！」. Others are in `SerLoader_2` and `unk_001F0C`. The Japanese originals of r3's ~255 strings are gone from this disc. Recovering them needs retail GHEJ91 Rev 1, see [code_scope.md](code_scope.md).

### Text input

Name entry and chat use kana soft-keyboard layouts from main (`unk_80020638` / `unk_800207C4` / `unk_80020950`). There is also a full-width ↔ ASCII table in main `unk_8001BC04`. Letting players type English needs new layouts, which is a code and data change, not a string swap.

## Textures

All 993 TPL files (1,005 images) were decoded and classified. About 178 contain Japanese:

- **Area-name banners:** 137 images (113 unique), IA4, height 24. Examples: entries 00956, 03388, 07280, 12253.
- **Minimap tiles with place labels:** 34 images (13 unique), CMPR 320×200. Examples: 00954, 01033, 05409.
- **UI atlases:**
  - equipment screen: 14789, 14791, 15184, 15186
  - HUD (`そうび`): 15175 image 3
  - name-entry keyboard: 15175 image 4

No TPL appears inside COMP archives, so edited textures can be stored raw at the same size. The tools needed are a TPL encoder (IA4 and CMPR) and `allbin.py build-iso`.

## Fonts

- **IPL ROM font:** main `Font.cpp` (`fn_8002D31C`) loads the Shift-JIS ROM font through `OSInitFont` into a 0x120F00-byte buffer. That font includes half-width ASCII, and r3's ASCII strings display, so Latin text works here.
- **Custom bitmap atlas:** entry 15175 image 12, IA4 512×281, about 24 px cells. It has symbols, digits, A–Z, a–z, hiragana and katakana in Shift-JIS order, with no kanji. The glyphs look fixed-width.
  - **Unconfirmed:** it probably draws chat/balloon text.
  - English there would read better with a width table (VWF) or narrower Latin glyphs. That means finding the code that maps characters to cells.
- **Icon strip:** entry 15175 image 11 holds inline icon glyphs.

## Plan

Work is listed in order of value per effort.

1. **Script dialogue: ready now.** Use `tools/cndy.py dump` → edit `strings.tsv` → `insert` → `tools/allbin.py build-iso`.
2. **REL strings: ready now.** `tools/relstr.py dump strings.tsv --iso ISO` lists 5,380 distinct strings, one row each (alone/client/server copies share a row). Fill in the `translation` column, then run `tools/relstr.py insert strings.tsv rels/ --iso ISO`. Pass the printed `--file` arguments to `tools/allbin.py build-iso`.
   - **How it works:** translations are appended to each module's `.data` and the string relocations are retargeted, so any length works.
   - **What it skips:** fixed-size slots and data that only looks like text.
   - **Tests:** all 5,380 strings were rewritten and played in Dolphin. The worst-case growth, every string made longer, is +282 KB for alone; the game ran fine with +512 KB.
   - **Priorities:** start with items, creatures, techniques and battle messages. Rewriting r3's clobbered strings also fixes them.
   - **Still to do:** `main.dol`'s ~335 strings need a DOL variant. It has no relocations, so it would put strings in a free DOL section and rewrite pointer words and `lis`/`addi` pairs.
3. **City list:** 2,845 entries, best handled by romanizing them with a script and feeding the result through `relstr.py`.
4. **Texture tool:** a TPL encoder plus a PNG → entry workflow, for 113 banners, 13 tiles and about 6 UI atlases.
5. **Fonts and input:** test the 15175 atlas with English and decide whether it needs a VWF. Add Latin keyboard layouts for name entry and chat.
6. **Movies:** check them for burned-in text with an HVQM4 decoder. With no encoder, any movie text likely stays as it is.

Decompiling a unit makes its strings ordinary source. That is the long-term route, but the translation does not have to wait for it.
