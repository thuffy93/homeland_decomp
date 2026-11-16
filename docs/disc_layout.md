# Disc layout and asset formats

Contents of the GHEE91 (English r3) disc beyond the code modules. This was surveyed on 2026-11-16, and anything not checked is marked **unconfirmed**.

## Root files

| Path | Size | What it is |
|---|---|---|
| `all.bin` | 510 MiB | Main asset archive. See below. |
| `start.rel`, `alone.rel`, `client.rel`, `server.rel` | 0.1–2.3 MiB | Code modules. `alone` is single player; `client` and `server` are the two network sides. |
| `boot.str` | 236 B | REL name string table: four `d:\candy\releaserom\game\prog\<module>\<module>_for_release.slf` paths. |
| `netcfg.dol` | 2.0 MiB | Nintendo's stock network-settings utility ("Dolphin SDK - NETCFG_DOL release build: Jul 8 2004"). `main.dol` launches it by name. It is out of decomp scope. |
| `opening.bnr` | 6.3 KiB | BNR1 banner: "HomeLand" / "2005 CHUNSOFT". |
| `movie/` | 90.8 MiB | HVQM4 videos |
| `sound/BGM/` | 212.6 MiB | DSP-ADPCM music |

`sys/`:
- `boot.bin`: ID `GHEE91`, disc 0, version 1, audio streaming on, name "HOMELAND". The DOL is at 0x20300 and the FST at 0x19CB00.
- `bi2.bin`: region 1.
- The apploader is dated 2004/11/10.
- `main.dol` is 1,558,304 bytes.

## Developer leftovers

The disc still contains the developers' CVS metadata (`CVS/`, `movie/CVS/`, …), along with `.cvsignore` and `.dirinfo` files:

- `CVS/Root` is `:pserver:candyrom@candy:/export/CVS`. The repository is `game/dvdroot`, and entries are dated January–October 2004.
- **"Candy" is the internal codename.** It also shows up in the `d:\candy\` paths and the `CNDY` script magic.
- `.cvsignore` lists the build outputs: `*.str *.rel all.bin *.bnr *.dol`.
- `.dirinfo` files (Shift-JIS) document the input syntax of the `all.bin` packer:
  - `files:` lists the files in order.
  - A `COMP` suffix means the file is compressed.
  - `pack: MAP` bundles files into a sub-archive.

## all.bin

`all.bin` has no header, table of contents or file names. Entry 0 starts at byte 0. The index lives in `main.dol` `.rodata`:

- **Offset table:** `lbl_800E52D4` is `u32[0x3C10]` of file offsets. These are 4-byte aligned and increase monotonically. Entry `i` spans `off[i]..off[i+1]`, which gives **15,375 entries (0x3C0F)**. The final value, 0x1FDFDEBC, is the file size minus 4.
- **Group table:** `lbl_800E2EF8` is 2,295 `{u16 first, u16 count}` groups, covering 15,053 files. `PackDiscLoader` (`src/shared/PackDiscLoader.inc`) loads one group per `Update`.
- **Lookup:** `fn_800237F4` / `fn_80023908` open ids below 0x3C0F as `all.bin` at `off[id]`. Higher ids are opened by name through a pointer table that is filled at runtime. **Unconfirmed:** these are probably the loose BGM `.dsp` files.

`tools/allbin.py` lists and extracts entries straight from the ISO (`info`, `list [--csv]`, `extract OUTDIR [--raw | --split] [--ids …]`). Concatenating the raw entries reproduces `all.bin` byte for byte, apart from 4 trailing zero bytes after the last entry.

Rebuilding `all.bin` changes the offsets, so a repacker must also rewrite `lbl_800E52D4` in `main.dol`.

### Contents by magic

| Kind | Entries | Stored size |
|---|---|---|
| Unidentified raw data | 11,389 | 338.6 MiB |
| `COMP` compressed | 2,319 | 124.8 MiB (255.4 MiB unpacked) |
| GX TPL textures (magic `0x0020AF30`) | 993 | 40.2 MiB |
| `CNDY` scripts | 654 | 6.4 MiB |

- Many raw entries begin with `{id, count, 0, 0}` or `{id, 1, 0xE, 0}`. They may be model/animation data (**unconfirmed**).
- Sound effects are probably somewhere in `all.bin`, because `sound/` holds only BGM (**unconfirmed**).

### COMP compression

COMP is a custom LZSS format, decompressed in the game by `fn_80024718` / `fn_800248C8`. `tools/comp.py` decompresses it; it was checked against 300 entries.

```
0x0  "COMP"
0x4  u32 BE decompressed size
0x8  bitstream, LSB-first
     bit 0 → literal: next 8 bits
     bit 1 → length = 4 bits + 3; length 18 ends the stream
             distance = 13 bits back (8 KiB window, zero before start)
```

Every unpacked COMP payload (2,319 of 2,319) is a sub-archive, presumably the `pack: MAP` form:

```
u32 count
u32 offsets[count + 1]   // offsets[0] = header size, offsets[count] = payload size
```

`tools/allbin.py extract --split` writes the members as `<id>/NNN.<ext>`. The members have no common magic; their first word looks like an id.

### CNDY scripts

The 654 CNDY entries are compiled event scripts, and **their string tables hold the game's NPC and event dialogue**: 42,373 strings, mostly Japanese, including about 200 lines that r3 translated. No CNDY data appears inside COMP sub-archives. The loader is alone `fn_2_119C28` (`unk_119C1C`); the layout below parses all 654 files exactly to their end.

```
"CNDY"
u32 sym_count, u32 sym_size, char syms[sym_size]   // NUL-terminated names
u8  sym_flags[sym_count] (padded to 4), u32 sym_values[sym_count]
u32 str_count, u32 str_size, char strs[str_size]   // Shift-JIS, NUL-terminated
u32 chunk_count (<= 0xC0), u32 chunk_sizes[chunk_count] (low 16 bits)
u8  chunks[]                                        // bytecode
```

- Symbols are event, function and flag names such as `event_opening_03`, `menuSoloPlay` and `@bDidGreet`.
- **`str_count`:** this is not the number of NUL-terminated strings. Its meaning is unconfirmed.
- **Bytecode:** not decoded yet, and it is unconfirmed how it refers to strings. `tools/cndy.py` therefore keys each string by its byte offset in `strs`.
- **Repacking:** reinserting text of a different length will need the bytecode's string references worked out first.

Text uses two control codes outside Shift-JIS, each followed by one argument byte. `tools/cndy.py` writes them as `{FE:xx}` / `{FD:xx}`:

- `FE xx`: the common arguments are 05, 0A, 14, 1E, 28 and 32, which look like waits in frames.
- `FD xx`: meaning unknown.

`▼`, `▽`, `★` and `■` are ordinary Shift-JIS characters, probably page and end markers.

## Media

**movie/:** six HVQM4 1.5 files at 640×448. Playback is in `start.rel` (`HVQM4PlayerEx.c`).

| File | Frames | Audio |
|---|---|---|
| caution | 390 | no |
| op | 1905 | yes |
| staff | 2700 | yes |
| te | 1380 | no |
| title | 300 | no |
| top | 735 | yes |

No public HVQM4 encoder exists, so re-subtitling the movies is hard.

**sound/BGM/:** 242 standard DSP-ADPCM files, stored as 121 `_L` / `_R` mono pairs. Sample rates are 32, 44.1 and 48 kHz, and some files loop. vgmstream and DSPADPCM handle them.

## Tooling status

| Need | Status |
|---|---|
| COMP decompressor | `tools/comp.py` |
| COMP compressor | Not written. Output that uses only literals should be accepted. |
| all.bin extractor | `tools/allbin.py` |
| all.bin repacker (with main.dol offset rewrite) | Not written |
| COMP sub-archive splitter | `tools/allbin.py extract --split` |
| CNDY text dumper | `tools/cndy.py dump OUTDIR` (per-script `.txt` plus `strings.tsv`) |
| CNDY bytecode / text reinsertion | Not written. Needs the bytecode's string references. |
| TPL, DSP-ADPCM, HVQM4 decode | Existing third-party tools |
