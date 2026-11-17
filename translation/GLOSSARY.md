# Homeland translation: shared glossary and rules

Homeland (Chunsoft, GameCube, 2005) is a Japanese online action RPG. The player is a Quester adventuring in the world of Endeparna, in Homelands hosted by players acting as God. The tone is light, kid-friendly fantasy. Most Japanese text is in kana (written for children), so names are often puns or plain words written in hiragana.

## Established terms (use exactly)

| Japanese | English |
|---|---|
| クエスター | Quester |
| ホームランド | Homeland |
| エンデパルナ | Endeparna |
| かみさま / ビッグかみさま | God / Big God |
| かみわざ | Miracle(s) |
| かみさまパウ / パウ | God POW / POW |
| クリアポイント | Clear Points |
| マスコット | mascot |
| アクセサリ | accessory |
| クエスターグッズ | Quester Goods |
| てつなぎちょう | Friend book |
| きずな | bond |
| るすばん | house-sitter |
| ボル | Bol (currency) |
| ライフ | Life |
| けいけんち / けいけん | Exp |
| じけん | incident |
| まもの | monster |
| つうしんむし / 通信虫 | Comm Bug |
| はこぶね | Ark |
| おババ | Granny |
| ドラクロ | Dracro |
| まおう / ゆうしゃ | Demon King / Hero |
| クエスターパーク | Quester Park |
| ちから / すばやさ / かしこさ | Power / Speed / Wisdom |
| status: どく / もうどく / こんらん / どんそく / かなしばり / すいみん / とうめい / もうもく / なんちょう / くちふうじ | Psn / Bad poison / Confused / Slowed / Paralyzed / Asleep / Unseen / Blind / Deaf / Silenced |

## Existing r3 English (match this style)

Items: Oak Stick, Bamboo Rod, Wood Shield, Scrap Shield, Rock Shield, Steel Shield, Antidote Herb. Descriptions: "Cheap and Simple Weapon", "Restores 70 Life". Menus: Sort Items, Team Up, Join Team, Leave Team, Buy In Bulk, Bulk Sell.

## Rules

1. **Keep every placeholder and code exactly**, in the same order: `%s %d %D %3d %02d` etc., `{FE:xx}` `{FD:xx}` `{xx}` tags, `\n` (newline), and the markers `▼ ▽ ★ ■`. Keep the same number of `\n` (lines) or fewer. Never add lines.
2. Lines should be at most about 40 characters.
3. `ｻ...ｰ` are the font's quote brackets around a key term. Keep them around the English term.
4. **max_bytes:** if this column has a number, the string is overwritten in place and the encoded English must be at most that many bytes. ASCII counts 1 byte, full-width characters count 2. Use abbreviations if needed. Blank means any length.
5. Names (items, creatures, techniques) should be short: aim for 16 characters or fewer, because they appear in menus. Descriptions can be longer but keep their line structure.
6. Use plain ASCII. Don't use curly quotes, accented letters, macrons or em dashes. Use `-` and `'` and `"`.
7. Some strings start with garbage, e.g. `ﾜほうのきのえだ`. That's r3 damage: r3's English overwrote the first byte. Translate the intended text (here まほうのきのえだ, "Magic Branch").
8. Internal/dev strings (テスト用…, ダミー, 内部処理, kanji-only debug labels) still get a plain translation, e.g. "Test Knife".
9. Pure symbols, numbers or binary-looking garbage: leave them out of the output.
10. Kana puns and onomatopoeia: pick a natural English name. Don't romanize unless it's clearly a proper name.
11. If the same Japanese appears in several rows, translate it identically.
