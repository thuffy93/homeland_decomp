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
- **Group table:** `gZoneFileRanges` is 2,295 `{u16 first, u16 count}` groups, covering 15,053 files. `PackDiscLoader` (`src/shared/system/PackDiscLoader.inc`) loads one group per `Update`.
- **Lookup:** `StartDiscFileRead` / `StartDiscPartRead` open ids below 0x3C0F as `all.bin` at `off[id]`. Higher ids are opened by name through a pointer table that is filled at runtime. **Unconfirmed:** these are probably the loose BGM `.dsp` files.

`tools/allbin.py` lists and extracts entries straight from the ISO (`info`, `list [--csv]`, `extract OUTDIR [--raw | --split] [--ids …]`). Concatenating the raw entries reproduces `all.bin` byte for byte, apart from 4 trailing zero bytes after the last entry.

Rebuilding `all.bin` changes the offsets, so the offset table `lbl_800E52D4` in `main.dol` must be rewritten too. `tools/allbin.py` does both:

- **`repack REPLACE_DIR OUT_ALLBIN OUT_DOL`** writes loose files.
- **`build-iso REPLACE_DIR OUT_ISO`** copies the disc and writes the new `all.bin` in place if it fits. Otherwise it goes into the free space, about 597 MB, between the FST and the first file at 0x23B8F974. It also updates the FST entry and patches the table in `main.dol`.
- **Replacements** are files named `<id>.<ext>` holding the entry as stored. A COMP entry needs COMP data.

**Checks so far:**
- With no replacements, the output ISO is byte-identical to the original.
- With replacements, a script check confirmed every entry and found no other byte changes, both in place and moved.
- **Tested in Dolphin (2026-11-16)** with `all.bin` moved to 0x1A0000: 31,155 dialogue strings across 434 scripts were rewritten, and the edited text displayed in game.

Translation pipeline:

```
tools/cndy.py dump work/ --iso ISO                # edit work/strings.tsv
tools/cndy.py insert work/strings.tsv repl/ --iso ISO
tools/allbin.py --iso ISO build-iso repl/ out.iso
```

### Contents by magic

| Kind | Entries | Stored size |
|---|---|---|
| Raw data: 7,662 are TFH modules (below), the rest unidentified | 11,389 | 338.6 MiB |
| `COMP` compressed | 2,319 | 124.8 MiB (255.4 MiB unpacked) |
| GX TPL textures (magic `0x0020AF30`) | 993 | 40.2 MiB |
| `CNDY` scripts | 654 | 6.4 MiB |

- The raw entries that begin with `{id, count, 0, 0}` or `{id, 1, 0xE, 0}` are models and animations: see [TFH modules](#tfh-modules).
- Sound effects are probably somewhere in `all.bin`, because `sound/` holds only BGM (**unconfirmed**).

### COMP compression

COMP is a custom LZSS format, decompressed in the game by `Decode` / `DecompressComp` (src/game/comp_decompress.cpp). `tools/comp.py` decompresses it; it was checked against 300 entries.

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

`tools/allbin.py extract --split` writes the members as `<id>/NNN.<ext>`. The members have no common magic; their first word is an id. All 19,040 members are TFH modules.

### TFH modules

Models, their textures and their animations are "TFH" modules, which `TFHModule::Load` (src/game/TFHModule.cpp) reads: 26,702 of them, 7,662 raw entries and every member of every COMP sub-archive. Everything is big-endian and unaligned.

```
u32 id, u32 node_count
node: u32 type, then the fields that type's Load reads
```

| Type | Node | Source (src/game) |
|---|---|---|
| 0, 1 | transform, joint | `TFHNodeTransform.cpp`, `TFHNodeTransformJoint.cpp` |
| 2-6 | aim, orient, point, scale and child constraints | `TFHNodeConstraint*.cpp` |
| 7-9 | camera, ambient light, point light | `TFHNodeObject*.cpp` |
| 10 | polygon mesh: vertex arrays, skinning groups, GX display lists | `TFHNodeObjectPolygon.cpp`, `TFHPrimitive.cpp` |
| 11, 12 | standard and extended material | `TFHNodeMaterialStandard.cpp`, `TFHNodeMaterialEx.cpp` |
| 13 | texture: images and palettes in GX formats | `TFHNodeTexture.cpp` |
| 14 | animation curves | `TFHNodeAnimation.cpp`, `TFHFCurve*.cpp` |

`tools/tfh.py` reads and writes them. `tools/tfh.py check` rewrites all 26,702 byte for byte.

**Creature packs:** member 0 of a creature's sub-archive is its model and the others are its animations. `LoadModelPack` loads the model into a heap and the animations into ARAM. A model is stored again in the pack of each zone that uses it, up to 48 times, so a replacement has to go into every copy (`tools/tfh.py find ID`).

**Replacing a model** was confirmed in Dolphin on 2026-12-29, by play-testing a disc with a new mesh and textures in the slime (module 0x58). What to watch for:

- Keep the nodes and their order. Animations and some game code address nodes by index.
- The game hangs when a limit is passed. The creature heaps are 0x1A4000 bytes for up to 16 models and 0x13B000 for up to 12, and an instance gets 0x7000 bytes. Staying within the original's loaded size (`tfh_mesh.memory`) is safe.
- A primitive can use at most 10 matrices.
- Give all of a mesh's primitives the same vertex attributes. `TFHNodeObjectPolygon::Load` sets a primitive's descriptor index only when its descriptor is new.

`tools/tfh_mesh.py` builds the vertex arrays, skinning groups, display lists and palettized textures (4-bit ones for up to 16 colors). `tools/tfh_gltf.py` and `tools/mods.py` do the rest:

1. `tools/tfh_gltf.py export 0xbec cake.glb` writes a creature with its skeleton, textures and animations. Open it in Blender.
2. Replace the mesh, keeping the names `joint_N` and `material_K`, and export as glTF Binary. A mesh follows its skin weights, or the `joint_N` it is a child of, or else the original's nearest vertices.
3. Put the file in `mods/NAME/` with a `mod.json` such as `{"replaces": "0xbec", "model": "new.glb"}`. For a face with several expressions, edit the sheet that `tools/tfh_gltf.py pictures 0xbec 3 eyes.png` writes and add `"pictures": {"3": "eyes.png"}`.
4. `tools/mods.py preview NAME out.png` draws the original and the mod in every animation, and stops if the mod is larger than the original.
5. `tools/mods.py --iso BASE.iso build OUT.iso` puts every mod in `mods/` on a disc.

Export and import cover all 208 skinned creature models; `tools/mods.py selftest` puts each through both and compares pictures. Blender 4.0 may show a creature turned or moved, because it loads the first animation's pose; the import undoes that. New meshes can have transparency (glTF alpha modes Mask and Blend), up to 8 joints a vertex and, where the original shows them, vertex colors.

`tools/mods.py build OUT.iso NAME@0x58` puts a mod in another creature's place, body and animations together. `gCreatureAnims` says which animation serves which use. The marker nodes 2 to 6 are the same in every creature, but head height, name and stats stay those of the creature replaced. This was confirmed in Dolphin with the slime.

**Pictures are upside down in the modules.** The game turns them over when it draws (`gFlipTexMtx`), so v = 0 is a picture's lower edge there and its upper edge in glTF. The tools convert between the two; before 2026-12-30 they didn't, and models made with them had their pictures the wrong way up.

**Player characters** can be replaced in the same way, and `tools/playtest.py` takes such a `mod.json` too. This was confirmed in Dolphin with Hal (module 0x1123, the boy in the bedroom) and Gant (0x164).

- `CStaticDiscLoader` keeps their packs loaded all the time: file group 2287 for the solo story, 2288 for the other modes (entries 14840 to 14853), 2289 for both. Unlike the areas' packs they aren't compressed. Either set fills all 16 places of its heap, so a new character has to replace one.
- Townspeople of the same kind have the same model, in the areas' packs, and change with it.
- Weapons and shields are placed relative to the hands (`gItemPoses`), so a new model's hands have to be where the original's are.
- A skeleton can be made from nothing, with `tools/rig.py`: only the first twelve nodes have fixed roles (listed there), and a body made that way walks, fights, holds weapons and wears things like an original one.
- A model with a skeleton and animations of its own can be brought in with `tools/rigimport.py`: a `.glb`, or a `.dae` whose joints have matrices. `show` lists its joints and clips, `sheet` draws the clips, and `make` writes the pack for `tools/newcreature.py`. A townsperson and a monster from a model of another game, with 24 joints and 75 clips, walked, talked, fought and fell online. An original creature that went through Blender and back came out within 2% of its height of the game's own poses.
- In the three original monsters looked at, guard, hit, faint and cast are poses with one key, and the game goes from one movement to another by itself. Their strike takes 34 frames.
- What a monster cries in a fight isn't in its model or body: one made from the slime says "Pip!" whatever it looks like.
- The basic attack has two animations. Slot 9 is for bare hands, claws and boxing gloves (weapon kinds 5 and 16), slot 3 for every other weapon (`CCreature::UseAltSwing`). Both have to be led by the right hand, or an equipped weapon hangs beside the attack. The frame of the hit is in `gMotionDefs`, by body, for actions 0 and 1.
- The camera looks down from behind: the back and the top of the head are what one sees most.
- `"shadow": "d2bcb8"` in the `mod.json` sets the light on the side away from the sun. The original's can be too dark for new colors.

Not covered: unskinned meshes, second texture layers and recolored palettes. `mods/` is git-ignored.

### CNDY scripts

The 654 CNDY entries are compiled event scripts, and **their string tables hold the game's NPC and event dialogue**: 42,408 referenced strings, mostly Japanese, including about 200 lines that r3 translated. No CNDY data appears inside COMP sub-archives.

All of this was established from the alone code and checked against all 654 files:

- the loader `fn_2_119C28` (`ScriptImage119C1C`);
- the chunk parser `fn_2_11E11C`;
- the interpreter dispatch `fn_2_11AD5C`, whose operand formats are in `.rodata` 0x2CF04;
- value decoding `fn_2_1206C4` → `fn_2_11A280`.

Every chunk's bytecode walks exactly to its end.

```
"CNDY"
u32 sym_count, u32 sym_size, char syms[sym_size]   // NUL-terminated names
u8  sym_hash[sym_count] (padded to 4)              // sorted ascending; binary-searched
u32 sym_offset[sym_count]                          // offset of each name in syms
u32 str_count                                      // number of distinct referenced strings
u32 str_size, char strs[str_size]                  // Shift-JIS, NUL-terminated, padded to 4
u32 chunk_count (<= 0xC0), u32 chunk_sizes[chunk_count] (low 16 bits)
chunk: u32 name, parent, f0c; nA, u32[nA]; nB, {sym, argc, code_off}[nB];
       mbase; nM, {sym, argc, code_off}[nM]; code_size, u8 code[]
```

**Symbols** are event, function and flag names such as `event_opening_03`, `menuSoloPlay` and `@bDidGreet`. Each one has an 8-bit hash: per byte, `h = h*0x53 + c; h ^= h>>8; h &= 0xFF`.

**Bytecode format:**
- Each instruction is a 1-byte opcode (< 0x3F) followed by its operands. Operand sizes per opcode are in the `FMT` table in `tools/cndy.py`.
- Ops 0x13–0x15 are also followed by a u8 count and that many u32 values.
- 0x25–0x27 are relative jumps.
- 0x28–0x2D take a symbol id.

**Values** are tagged u32s:
- `0xFFFFFFFF` is nil.
- A string is `((base + strs_offset) << 2) | 3`. Strings appear only as op 0x01 operands and in the 0x13–0x15 arrays.
- Ids at or above 1000000 refer to the current script. Lower ids refer to the global script, which is loaded into a fixed slot and uses base 0 (entries 14753 and 14754).

**Repacking text** therefore needs no code changes. Rebuild `strs`, rewrite each string value with its new offset, and update `str_count` and `str_size`. Chunk sizes, jumps and method offsets stay valid. `tools/cndy.py insert` does this. It was tested by rewriting every string in all 654 scripts (longer, shorter, with tags and newlines), then re-parsing and re-dumping. It has been confirmed in Dolphin: edited dialogue displays in game.

Text uses two control codes outside Shift-JIS, each followed by one argument byte. `tools/cndy.py` writes them as `{FE:xx}` / `{FD:xx}`:

- `FE xx`: the common arguments are 05, 0A, 14, 1E, 28 and 32, which look like waits in frames.
- `FD xx`: meaning unknown.

`▼`, `▽`, `★` and `■` are ordinary Shift-JIS characters, probably page and end markers.

### Adding a creature

`tools/newcreature.py` puts a new creature beside the original ones. It was tried in the game with a monster in Clotz Plains and a talking townsperson in Clotz Village, in a mode other than the solo story.

**How areas place monsters.** The zone's script fills up to 16 spawn lists (`ZoneEvent`, `src/shared/zone/Host10DBD4.cpp`), each with at most five kinds of creature:

- `setSpawn(event, seconds, most)`
- `addSpawn(event, script class, creature id, weight)`
- `spawn_noMaxCheck(event, count)`

**A zone can have two scripts.** One is for the solo story and one for the other modes. They belong to different global scripts (entries 14753 and 14754), and name the same function by different numbers: `addSpawn` is 0x5522 in the first and 0x524B in the second. A change has to be made in both.

**What a new creature takes:**

| Need | Where it comes from |
|---|---|
| Creature id | One that no script places. The slime's body has four: 0x27, 0x28, 0x35 and 0x36. Only ids written directly in the scripts were searched |
| Stats and name | The id's rows of `gMonsterStats`, `gModelInfo` and `gCitizenNames`, in all three modules |
| Body row | All 229 rows are in use, so one is added. The tables `gCreatureAnims` and `gCreatureKindInfo` are copied to the end of `.data` in alone and client with a row more, and the relocations that name them are pointed there. The timing tables `gMotionDefs` and `gVariants` get their row just before the table (number -1, which the code's signed checks allow), where `gMotionDefRanges` and `gVariantLists` ended; those two move to the end as well. alone.rel grows by 0x10600 bytes |
| Model and animations | Module ids from 0x2300, which no file uses. Animations name their model, so they are copied |
| File slots | The number of files is fixed. Zones 12 and 221 have the same 12 creature packs, so one list can serve both and the other's slots are free |

An area holds at most 12 creature models (`LoadIntoHeap`), and Clotz Plains has 10. Online, everyone would need the same tables.

**Townspeople** are script classes whose parent is `Citizen`. Each has:

- `arrange(zone)`, which creates the person with `createCitizen(class, creature id, facing, point)` or `createCitizenXZ(class, creature id, facing, x, z)`. The zone class calls it for each person at the end of `onInitPlaceCreatures`. Facing 0 is towards +z.
- `onInitialize`, which calls `setName`.
- `onAsk(player)`, which answers when talked to: `say`, then `say_continue` for further pages.

The tool writes such a class after the script's last one, so the others keep their numbers. People have no rows in the timing and stats tables. Creature ids 0x199 and 0x19A are test entries that no script places; only the lists of all townspeople in zone 306 name them. Four pairs of zones have equal lists of 12 creature packs (`SPARES`), so four different lists can be added.

**Conversations.** A mod's `says` can ask, heal, take or give money and give an item; `tools/newcreature.py` lists the steps. They are written the way the original's scripts do it: a question's page ends in `{FE:07}★` and is followed by `player.menuCommonYesNoBool(1)`, a balloon is closed with a `■` page before anything else happens, and healing is the inns' `recoverByYadoya(1)`.

**Script mistakes** mostly end in an endless loop with no message, so `tools/script.py` checks what it assembles: stack heights, code that runs out, missing methods, arguments and locals, and texts over 255 bytes. All 654 scripts come back byte for byte. On them the checker only remarks on calls to methods that don't exist, which the game would stop at if it got there. A method called through a class number (`calllocal`) isn't checked. Nor is `jumpt` or `jumpf` on `nil`, which also stops the game: a slot is `nil` until it is set, and has to be compared with it.

**Before playing,** `tools/precheck.py` draws a new creature beside those of its area at their in-game sizes, with a map of where people stand, and remarks on size, colors, place and missing scripts. A person's place is `createCitizen`'s last argument, an index into the points at the start of the area's route data (the seventh file of its first group: twelve `u16` counts, then the points as `f32` x, z).

**Placing people.** `tools/place.py` reads the player's spot from the running game: `gLocalPlayer`'s position (0x28, x and z) and facing (0x50, radians, 0 towards +z and growing towards +x), and the area's number in `gCamera`. It finds the loaded .rel through the module list at 0x800030C8. Scripts place people in 16 directions. Only tried in `alone.rel`. A person can be added to 646 of the 652 zone scripts; the other six have no `onInitPlaceCreatures`.

**Items, monsters and shops.** `tools/gamedata.py list` writes them to three tables that a spreadsheet can open, and a mod without a `pack` changes them; the top of the tool shows how. A monster's money and drops and a shop's new item were tried in the game, in a mode other than the solo story; so was paying in a conversation.

- Items (`gItemKind`, `gItemTable`) and monsters (`gMonsterStats`) are in all three game modules, and all three are changed.
- Drops are rows of `gMonsterDropTable` (`alone.rel` and `server.rel`), which many monsters and the chests share. The last four bytes of a monster's stats are a row and a chance in percent, first for the solo story and then for the other modes. A mod's drops go in a new row, so nothing else changes with them.
- What shops sell is in the scripts: `CitizenShop.createSellArray` has every list, each for the solo story and for the other modes, and 40 scripts have the same copy of it. A shop picks a list with `getAssortmentID`. A list has 15 goods at most (`MenuShopBuy`).
- What an item does when used is in the code (`SToolItem::MakePhenomenon`), not in a table. The amounts in `gItemBonusTable` are for the technique of eating items.

**New code.** `tools/modcode.py` compiles C++ with the flags of a module's own sources and adds it to the .rel as a section of its own, in an unused slot of the section table and behind `.data`, with relocations for OSLink. Nothing of the original moves. The code is reached by pointing vtable entries (`redirect`) or single calls (`recall`) at it; a call within the module has no relocation, so it gets one. Used in all three of `alone.rel`, `client.rel` and `server.rel`.

**A new mascot.** `tools/mascot.py` puts one on the bedroom's shelf. Every creature kind is used by the original, so it takes the rows of a story companion (kind 29, body 20) while the story isn't played; `tools/modcode/mascot.cpp` exchanges them when the models load that stay in memory. That store (`LoadIntoHeap`) stops the game at a 17th model; the original has exactly 16, but its array has 22 places, so the limit is raised. Its adventure is saved like any other, with figure 15 and kind 29: such a save needs the mod. It can have its own growth (`levels`) and skills by level (`learns`). A player learns skills when it is made, before those models load, so the rows are exchanged there too, both for a new adventure and in `ReadAccountPlayer` for a saved one. The save keeps the stats of its level; they are worked out again after loading, so a change of the mod reaches old saves. Skills already learned stay.

**A skill of our own** (`spell` in spell.py) takes number 1, which the original keeps for a skill that can't be used. Its rows in `gTechniqueInfo`, `gTechniqueMasks`, `gTechniqueDescriptions` and `sFactories` are replaced, and `tools/modcode/root.cpp` has the code. It is built on Meditate: the world's half sets `mMeditating` and sends 0x1C2, which starts a motion and input state 13, and a hit, B or `EndActing` ends it with 0x1C3. Three things to know: while the player's input state is 13 nobody else and no scenery is drawn (`IsCreatureDrawnNow`), so ours says 15; 0x1C2 doesn't carry the POW, so a skill that costs some has to send it with `SetPowerTo`; and of a creature's pack only the first model is loaded for good, so the models of an effect have to be loaded one by one (`LoadModules` in mascot.cpp). It is only in `alone.rel`: online the mascot doesn't have it.

Online there is no story, so `client.rel` and `server.rel` simply have the companion's rows overwritten. `tools/modcode/mascot_online.cpp` does the rest: the player's game loads the mascot's models, joins with kind 29 and remembers figure 15 as the one that is away, and the host works the stats of a saved player out again. The original's join code only knows the first 15 figures, so it runs with the figure that the mascot is like, and the message and the save get the real one.

**Accessories.** There are two kinds, and `tools/accessories.py` handles both, in `alone.rel` and `client.rel`. The numbers of what a player wears were always sent, so the host needs nothing:

- *Equipped for their effect* (items 0x56 to 0x75, the third slot). The original has no model for any of them: `gItemModels` holds -1. `tools/modcode/accessories.cpp` draws one.
- *Worn for looks*, chosen at the dresser in the bedroom (`CModeGameAccessory`). There are 60, 15 each for head, face, chest and back, worn by the 14 mascots. `gWornAccessories` in the save has the number on each part, 0xFF for none. They are drawn by `AppearanceCPlayer::SetMotionModel`: what the source calls player motions are these accessories. Twelve modules (17 to 28) have five each, as pictures of one mesh, and `gPlayerMotionPoses` places every one on every mascot.

`tools/modcode/dresser.cpp` adds pages to the dresser: number 60 * page + 15 * part + place, up to 239, which fits the byte that the save's numbers are sent in. Tried in the game with four accessories on Pinock. The original stops at a number it doesn't know, or reads past its tables, so they have to be taken off before playing without the mod.

Drawing on a 2D screen: text sets the font's vertex format, and windows (`DrawWindowBack`) are drawn with whichever is set. A window after text needs `Setup2DTexturedWhite` or `Setup2DTexturedTinted` first, or the graphics chip loses its place.

**Testing without a disc.** `tools/playtest.py` has Dolphin lay the changed files over the base disc as Riivolution patches. `main.dol` has to be named without a slash there; as `/main.dol` it is silently left out. An entry's size on the disc is the distance to the next one, so the changed entries get some zeros behind them to grow into.

**Mods in online play.** The host runs the scripts, monsters, shops and flags (`server.rel`), and a player's game draws them from its own disc (`client.rel`). The network carries only numbers, so everybody in a world needs the same mods. `tools/packcheck.py`, which runs in every build, sees to that: the first byte of the messages that join a world (0x103) or return to it (0x105) is 0 or 1 in the original, and a build puts a number of its own, 1 to 127, in the other seven bits. The original's check of that byte refuses the rest with error 1009, shown as 21009, so it also works when one side has the original game. Seven bits are too few to tell all builds apart (two real ones both got 101), so a 32-bit fingerprint of the build follows at the end of both messages, where the original's reader ignores it, and a modded host compares that too. A build that only replaces models gets neither, as it can play with everybody.

Tried on one PC with two copies of Dolphin and a direct connection (2026-12-31): the harbor of area 320, its shop, Doctor Quill and a Gloop work online, and so do logging out and back in. The four cases of the check work too: the same build gets in, another one doesn't, and neither do the original's players with a modded host or the reverse. With the fingerprint they were tried again on 2027-01-01, now also with two builds of the same number. Not tried: two PCs.

The mascot and the accessories were tried on 2027-01-01 with a host and two players. Both players see Bean with the right accessories, walking and healing, and one of the original mascots with a new accessory. Bean has his own stats and skills, stays behind as a house-sitter after logging out, is marked as away on the shelf, and comes back, also after the host has saved and restarted. The model of an equipped Green Feather was only tried by writing the item into both players' memory, not by buying and equipping one. Fights work too (see below); levels were not tried.

**Giving mods to others.** A test folder or a disc with mods is mostly the game's data, so neither can be handed out. `tools/modpatch.py make` writes one `.pyz` file instead. It has only the bytes that aren't on the disc; for the rest it names pieces of the disc, also inside packed (`COMP`) entries, which the installer unpacks, changes and packs again. The last step of `make` searches the whole disc, apart from music and films, packed and unpacked, for anything in the patch that is the same over 32 bytes, and refuses to leave a file if there is any. It can't recognize something of the game's that was changed all over. The full modpack of 2027-01-01 changes 87 files, 11.6 MB, of which 1.6 MB are new, and is 0.6 MB as a file.

The `.pyz` is also the installer (`tools/modinstall.py`): it compares the SHA-1s of `main.dol`, the `.rel` files and `all.bin` with those of the disc it was made from, writes the same folder as `playtest.py`, and checks the SHA-1 of every changed file. So all players have the same build and the same number, which wouldn't be sure if everybody built the mods for themselves. With Python's embeddable package it makes a `.zip` for Windows as well, as Windows comes without Python. Tried on Windows: the folder it made was the same as the test build in every file, and Dolphin loaded the mods from it. The paths in `homeland.json` need forward slashes: with backslashes Dolphin starts the game without the mods and says nothing.

**What the god sees.** The host's maps are tables in `server.rel` (`src/server/GodStateHandler.cpp`): `gMapAreaTile` gives each area's mark (0x4D for none), `gGodAreas` the 76 marks with place, name and links, `gGodMapViews` each area's picture and the ground it covers, and `sGodIcons` each creature kind's icon. An area without a mark is not on the map of the world, and as the god goes down through that, its players are out of reach. `tools/godview.py` adds a 77th mark (there are 80 bits for them, also in the save), a map drawn from the area's model, and icons drawn from the models of new creatures; all texture slots are in use, so `tools/modcode/godview.cpp` draws those icons itself. There is room for one mark only. The lists that draw the marks hold 76 (and 75 lines), which would matter if all the marks of the original were shown together with ours.

Tried on 2027-01-01 with a host and a player as Bean: the harbor's mark, name, line and count of players; its map with everyone in the right place; names and icons of Bean, Gloop, Doctor Quill and Old Knell. Of the miracles, Lightning, Royal Lightning, Power Shout, Summon Monster, Earth Avatar, Recovery Chest, Healing Light and Revival Thread work in the harbor and on Bean, who also fought, fainted and was revived. Monsters can't be placed on the closed-off ground in the west. Royal Lightning beats Old Knell in one strike, and that counts for all players in the area as if they had beaten him. The other miracles were not tried.

**What one player has done.** A script's variables and flags (`var`) belong to the world, so online they are the same for everybody. A player has marks of their own, `participate(N)` and `isParticipate(N)`, saved with the player's state in that world (`SAccountPlayer::mActiveFlags`). The story uses 0 to 4 and the original stops at others; `tools/marks.py` adds 5 to 31. An area's boss gives its `mark` to all players in the area when it falls, and comes whenever somebody arrives without it. In conversations, `marked` and `mark` are to one player what `if` and `set` are to the world. Companions (`SubPlayer`) are in the lists of players but don't have these methods, so scripts have to ask `isPlayer` first.

A zone's script hears of everybody who arrives in `onPlacePlayers`. `onEnterPlayers` is only called when a scene of the story waits for them, and `onEnterPlayer` never.

A creature is drawn at its id's `gModelInfo` scale (`mScale`); a new one gets its model's unless the mod sets `scale`. Materials keep the shadow color (`ambient`) of the model they came from, which can tint new textures.

### Areas

The game has 326 areas (zones), numbered as in `src/client/MenuDebugZoneWarp.cpp`. Each has seven groups of files in `gZoneFileRanges`, and `tools/area.py` reads and writes the four that make up the place. Its description has their formats; `tools/area.py test` writes all of them again byte for byte.

**What is seen and what is solid are separate.** The layout lists scenery models with their places. The ground is a mesh of its own: one can only walk on it, and its edge stops everybody. Walls are triangles that belong to a piece of scenery. A placement replaces the position, turn and size of the model's own root. The host and the client each have a copy of these files, and both must be changed.

**Exits** are links in the route data, from one of its nodes to a node of another area. Nodes are numbered in the order points, gates (lines), regions and spots (circles), and scripts use these numbers. To add an exit to an original area without renumbering, add a spot, which comes last. Who arrives at a gate stands 4 units inside its middle.

**What the ground is made of.** Each triangle of the ground has a kind, and the skills that use what is underfoot depend on it (`gGroundRecoverRate` and its neighbors in `src/shared/technique/CAbio.cpp`). Going by the areas that use them, 0 is grass, 2 bare earth, 3 sand, 4 a floor and 6 shallow water. In an area of ours the name of a `walk` mesh says which (area.py).

**Room to walk.** The game tests a circle around a character: 3 units for the largest playable ones and about 2 for the others (`GetModelSize`). A path narrower than that lets nobody through, though one can still be put on it by arriving there.

**An area of our own** takes the place of one of the developers' test areas 300 to 322, which no exit and no other area's script leads to. (Not all of those from 270 on are free: area 156's script leads to 296.) A mod.json with `"area"` gives it a model, ground, walls, music and exits both ways. Confirmed in the game with area 320 and Clotz Plains, in solo play. A game saved there needs the mod to be loaded again.

**Shadows** only fall on scenery whose flag 2 is set, so an area's ground is a model of its own (meshes named `ground...` for `tools/area.py`).

**Monsters and a shop in an area of our own.** An area's script has to bring everything that isn't in the global script, so `tools/area.py` copies classes from original areas into it, for the solo story and the other modes each from the script of that kind:

- Monsters: `MonsterAmeba` and `Ameba` from area 16, for slimes and creatures like them. `setSpawn`'s first number is the node of a region (points, gates, regions and spots are numbered in that order). The area's class also needs `checkSpawn(event)`, which is asked before each one appears; without it the game stops while loading, in `ScriptCreate` called from `EventCheckSpawn`.
- A shop: `CitizenShop` from area 41 with only our goods, and a shopkeeper's class. In the solo story `CitizenShop` has 6 slots and its first own method is 663; in the other modes 7 and 664.
- The creatures' packs, of which a test area has none.

Monsters follow the player well out of their region: one came some 15 units off a beach into a village.

**A boss of our own** (`boss` in area.py) is a class made like `BigAmeba` of area 24, a child of the global `MonsterBoss`. It isn't in a spawn list: the area's class places it once with `createMonsterXZ`. `onInitialize` calls `setNotLiedownHPZero` and `setOnRetire`, and then `onRetire` runs when it is beaten; it must end with `performRetire`, or the creature stays. `techs` are technique numbers (245 is the plain attack).

**Remembering something.** Scripts read and write saved variables with `var KIND N` and `setvar KIND N`: kind 0 is 170 bytes, kind 1 is 440 flags, kind 2 is 80 words (`Host147250`). The original's scripts use flags 0 to 330 only, so ours start at the other end: the harbor's boss has 431. People's `says` can test one with `if` and set one with `set`; Doctor Quill gives the reward and remembers it with 432. A reward for a boss shouldn't be a drop: the chest disappears after a while, even during another fight.

**Open question: the wrong arrival.** Twice in about 30 crossings, both after a long stay and a fight, leaving the harbor put the player in Clotz Plains at the harbor's coordinates (about -77, 3) and not at the link's point (-42, -51). 18 short crossings in a row were right. `AddToList` in `ZoneManager1088DC.cpp` places a player at their own position when `CanStartList` refuses a move, but a refused move also stays in the old area, so that alone doesn't explain it. `mEntryPos` (+0x4F0) held about (-42.1, -50.5) at the time; it may be from an earlier arrival.

**Finding where the game stopped.** The interrupted code's registers are saved in the context that 0x800000D4 points to: pc at +0x198, lr at +0x84, and r1 at +4 leads through the callers.

**The name banner** is the area's file in group 6 (texture 15: 24 high, 4 bits of gray and 4 of opacity). The test areas have none, and the disc's number of files is fixed, so an area of our own gets the place of another test area's animation, by changing `gZoneFileRanges`.

**The map** is the 320 by 200 picture in group 5 (twice: for the solo story and for the other modes). It is shown when the area's script calls `keyWaitBoardMap` with the marker's place on the screen, whose map starts at (165, 136). A sign is a point of the route: the script makes it searchable with `addTargetablePointDist(point, distance, 4)`, and gets `onSearch(player, point)`.

**Soft edges:** palettes with colors have only 8 degrees of opacity, which shows as rings in a shadow. Gray ones (IA8) have 256; the color can come from the corners.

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

**sound/BGM/:** 242 standard DSP-ADPCM files, stored as 121 `_L` / `_R` mono pairs. Sample rates are 32, 44.1 and 48 kHz, and some files loop. vgmstream and DSPADPCM handle them, and `tools/dsp.py` turns them into .wav files and back.

- **A tune is a number** from 0 to 119. `sBgmNames` in `src/game/sound.cpp` has each one's file name and `sBgmVolumes` its loudness in percent; the files are opened by that name.
- **An area's tune** is set by its script: a method of `BgmManager` calls `Sound.setFieldBgm(number, volume, fade)`. In `tools/area.py`, `"music"` can also be a .wav of one's own, which takes the files of tune 99, `j01_quest`. No script and none of the code plays that one.
- **Loop points** must lie on multiples of 32 bytes (56 samples). The game counts them from the start of the file, not of the sound (`BgmStreamRefillLooping`), so the original tunes loop 168 samples early at both ends, which isn't heard. A loop from the very start would play the header as sound; `tools/dsp.py` adds the 0x60 bytes.

## Tooling status

| Need | Status |
|---|---|
| COMP decompressor | `tools/comp.py` |
| COMP compressor | `tools/comp.py -c` |
| Models, textures and animations (TFH) | `tools/tfh.py`, `tools/tfh_mesh.py`, `tools/tfh_gltf.py` |
| Discs with custom models | `tools/mods.py` |
| Discs with an added creature | `tools/newcreature.py` |
| all.bin extractor | `tools/allbin.py` |
| all.bin repacker (with main.dol offset rewrite) | `tools/allbin.py repack` / `build-iso` |
| COMP sub-archive splitter | `tools/allbin.py extract --split` |
| CNDY text dumper | `tools/cndy.py dump OUTDIR` (per-script `.txt` plus `strings.tsv`) |
| CNDY text reinsertion (any length) | `tools/cndy.py insert TSV OUTDIR` |
| CNDY disassembler | `tools/cndy.py dis FILE` |
| Scripts to text, back, and a checker | `tools/script.py dis ENTRY`, `asm IN.txt OUT.cndy`, `check`, `test` |
| A person placed where the player stands | `tools/place.py MOD.json` |
| Lists of items, monsters and shops, and what a mod changes in them | `tools/gamedata.py list`, `tools/gamedata.py show MOD.json` |
| Models for accessories, and more of them in the dresser | `tools/accessories.py preview MOD.json OUT.png` |
| Areas: what is in them, pictures of them, and new ones | `tools/area.py show ZONE`, `picture ZONE OUT.png` |
| What the host sees of an area and of new creatures | `tools/godview.py` (its description has the mod.json) |
| C++ added to a .rel | `tools/modcode.py` (used by the other tools) |
| A mascot beside the original 14 | `tools/mascot.py` (its description has the mod.json) |
| New creatures beside an area's own, as a picture | `tools/precheck.py MOD.json...` |
| One file to give mods to others, without the game's data | `tools/modpatch.py make --name NAME --for DISC OUT.pyz MOD.json...` |
| Only players with the same mods can join online | `tools/packcheck.py` (used by the builds) |
| Mods in Dolphin without a new disc | `tools/playtest.py MOD.json...` |
| TPL, DSP-ADPCM, HVQM4 decode | Existing third-party tools |
