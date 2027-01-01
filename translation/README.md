# Translation data

English text for Homeland. To build the English disc, run `tools/translation/build_english.py OUT.iso`, which applies everything below. It reads a plain ISO of the English r3 disc (not the Japanese one) at `orig/GHEE91/homeland.iso`; pass `--iso` for another path. RVZ and other compressed images don't work here, though the normal build takes them. The details are in [docs/game/translation.md](../docs/game/translation.md).

- `scripts.tsv`: CNDY script text, with columns `script`, `offset`, `text`. Offsets are those in the original GHEE91 (r3) disc; the file only lists strings that differ from it.
  - Apply it with `tools/cndy.py insert translation/scripts.tsv OUT/ --iso ISO`.
  - Done so far: the starting room (script 00086) and the two global scripts (14753, 14754), the whole main story (chapters 1-10) and all town/zone/side-quest scripts: 599 scripts in all. Of 42,408 script strings, 139 still contain Japanese, mostly glyph speech and dot-only lines left as is on purpose, which hold shared NPC reactions, item pickups, system notices, Big God's speeches and the developer debug menus.
  - Earlier note on 00086: That covers the Angel's menus, every help explanation, mascot and Quester Goods creation, the name change, network connection switching, and the Demon King book.

- `code.tsv`: code-module text (`main.dol` and the RELs), with columns `text`, `translation`, `where`.
  - Apply it with `tools/translation/relstr.py insert translation/code.tsv OUT/ --iso ISO`, then pass the printed `--file` arguments to `tools/allbin.py build-iso`.
  - Locations ending in `=N` are overwritten in place, so the translation must be at most N bytes.
  - Done so far: everything around going online. That covers the network connection, Homeland search and filter, login and logout, every connection error message, memory card and disc messages, God-mode hosting, and status effects.

- `chat.tsv`: the chat word list (about 140 words and phrases players pick from) and a few leftovers. Apply it with `--add translation/chat.tsv`.
- `cities.tsv`: the world-location picker's 2,845 place names, made by `tools/translation/romaji.py cities DUMP.tsv translation/cities.tsv`.
  - Hepburn romanization with no macrons, plus a City/Town/Village/Ward suffix. Prefectures are given by name, and the overseas regions in English.
  - Apply it with `tools/translation/relstr.py insert translation/code.tsv OUT/ --add translation/cities.tsv --iso ISO`.

- `game.tsv`: gameplay text from the code modules, 2,413 strings. It covers items, accessories, creatures and NPCs, areas, techniques and spells, Miracles, and battle, menu and system messages.
  - Apply it with `--add translation/game.tsv` in the same `relstr.py insert` command.
- `GLOSSARY.md`: the established terms and formatting rules. Follow it when adding or changing translations.

- `banners.tsv`: the 137 area-name banners (entry, image, Japanese, English). Render them with `tools/banner.py batch translation/banners.tsv OUT/ --iso ISO`.
- `maplabels.tsv`: the 34 minimap tiles' place-name bubbles (entry, label, bounding box, Japanese, English; `(same as N)` rows reuse tile N's text). Render them with `tools/translation/maplabels.py apply translation/maplabels.tsv OUT/ --iso ISO`.
- `uilabels.tsv`: labels drawn on UI textures: the equipment screen tabs and buttons (Head/Face/Chest/Back, Remove, Remove All) and the HUD's EQUIP tag. Columns are entry, image, text box, English, and optional font size and colour. Render them with `tools/translation/uitext.py apply translation/uilabels.tsv OUT/ --iso ISO`.
- The speech-balloon font gets half-width English glyphs from `tools/translation/balloonfont.py OUT/ --base OUT_UI/15175.tpl --iso ISO`. Run it after uitext.py, since both edit entry 15175.
  - Put the resulting `.tpl` files in build-iso's REPLACE_DIR alongside the script `.cndy` files.

Line style: keep each line to about 40 half-width characters. Don't add lines beyond the original count. Keep `{FE:xx}` waits and the `▼ ▽ ★ ■` markers where they were. `ｻ…ｰ` are the font's quote brackets around key terms.
