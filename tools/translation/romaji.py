#!/usr/bin/env python3
"""Romanize Homeland's place-name list (the world-location picker).

The list is a table of ~2,850 hiragana names of Japanese municipalities,
prefectures and world regions, identical in alone/client/server.rel. This
fills in English for it: Hepburn romanization without macrons (the font has
no long-vowel letters, and English place names usually drop them:
Tōkyō -> Tokyo), plus an English suffix.

    あさひかわし            -> Asahikawa City     (し  city)
    ちゅうおうく            -> Chuo Ward          (く  ward)
    あいべつちょう / まち    -> Aibetsu Town       (ちょう/まち town)
    あかいがわむら / そん    -> Akaigawa Village   (むら/そん village)
    あおもりけん            -> Aomori             (prefectures by name)
    いちのみやちょう(つなぐん) -> Ichinomiya (Tsuna)  (district disambiguation)

Usage:
  tools/translation/romaji.py cities DUMP.tsv OUT.tsv
      DUMP.tsv is tools/translation/relstr.py dump output. OUT.tsv gets the place-name
      rows with their translation filled in, ready for relstr.py insert.
  tools/translation/romaji.py romanize かな ...
"""

import csv
import re
import sys

# Where the table lives (section 4 = .rodata), per module, on GHEE91.
CITY_RANGES = {
    "alone": (4, 0x23CE0, 0x2EA48),
    "client": (4, 0x3C800, 0x47568),
    "server": (4, 0x2EA90, 0x397F8),
}

BASE = {
    "あ": "a", "い": "i", "う": "u", "え": "e", "お": "o",
    "か": "ka", "き": "ki", "く": "ku", "け": "ke", "こ": "ko",
    "が": "ga", "ぎ": "gi", "ぐ": "gu", "げ": "ge", "ご": "go",
    "さ": "sa", "し": "shi", "す": "su", "せ": "se", "そ": "so",
    "ざ": "za", "じ": "ji", "ず": "zu", "ぜ": "ze", "ぞ": "zo",
    "た": "ta", "ち": "chi", "つ": "tsu", "て": "te", "と": "to",
    "だ": "da", "ぢ": "ji", "づ": "zu", "で": "de", "ど": "do",
    "な": "na", "に": "ni", "ぬ": "nu", "ね": "ne", "の": "no",
    "は": "ha", "ひ": "hi", "ふ": "fu", "へ": "he", "ほ": "ho",
    "ば": "ba", "び": "bi", "ぶ": "bu", "べ": "be", "ぼ": "bo",
    "ぱ": "pa", "ぴ": "pi", "ぷ": "pu", "ぺ": "pe", "ぽ": "po",
    "ま": "ma", "み": "mi", "む": "mu", "め": "me", "も": "mo",
    "や": "ya", "ゆ": "yu", "よ": "yo",
    "ら": "ra", "り": "ri", "る": "ru", "れ": "re", "ろ": "ro",
    "わ": "wa", "ゐ": "i", "ゑ": "e", "を": "o", "ん": "n",
    "ぁ": "a", "ぃ": "i", "ぅ": "u", "ぇ": "e", "ぉ": "o", "ゔ": "vu",
}
SMALL_Y = {"ゃ": "a", "ゅ": "u", "ょ": "o"}
Y_STEM = {"し": "sh", "ち": "ch", "じ": "j", "ぢ": "j"}

SPECIAL = {
    "ぜんこく": "Nationwide",
    "そのほか": "Other",
    "アジア": "Asia",
    "ヨーロッパ": "Europe",
    "アフリカ": "Africa",
    "オセアニア": "Oceania",
    "きたアメリカ": "North America",
    "みなみアメリカ": "South America",
    "ちゅうきんとう": "Middle East",
    "ほっかいどう": "Hokkaido",
    "とうきょうと": "Tokyo",
    "きょうとふ": "Kyoto",
    "おおさかふ": "Osaka",
}
SUFFIXES = [("ちょう", "Town"), ("まち", "Town"), ("むら", "Village"), ("そん", "Village"),
            ("し", "City"), ("く", "Ward")]


def to_hiragana(s):
    return "".join(chr(ord(c) - 0x60) if "ァ" <= c <= "ヶ" else c for c in s)


def romanize(kana):
    s = to_hiragana(kana)
    out = []
    i = 0
    double = False
    while i < len(s):
        c = s[i]
        if c == "っ":
            double = True
            i += 1
            continue
        if c == "ー":
            if out and out[-1][-1] in "aeiou":
                out.append(out[-1][-1])
            i += 1
            continue
        nxt = s[i + 1] if i + 1 < len(s) else ""
        if nxt in SMALL_Y and c in BASE:
            stem = Y_STEM.get(c, BASE[c][:-1] + "y")
            syl = stem + SMALL_Y[nxt]
            i += 2
        elif c in BASE:
            syl = BASE[c]
            i += 1
        else:
            syl = c
            i += 1
        if double and syl[0] not in "aeiou":
            syl = ("t" if syl.startswith("ch") else syl[0]) + syl
        double = False
        out.append(syl)
    r = "".join(out)
    # drop long vowels the way English place names do
    r = r.replace("ou", "o").replace("oo", "o").replace("uu", "u")
    return r


def place_name(kana):
    if kana in SPECIAL:
        return SPECIAL[kana]
    if ":" in kana:  # designated city ward, e.g. さっぽろし:あつべつく
        city, ward = kana.split(":", 1)
        city = city[:-1] if city.endswith("し") else city
        return f"{romanize(city).capitalize()}: {place_name(ward)}"
    m = re.fullmatch(r"(.+?)\((.+?)ぐん\)", kana)
    if m:
        base = m.group(1)
        for suf, _ in SUFFIXES:
            if base.endswith(suf) and len(base) > len(suf):
                base = base[:-len(suf)]
                break
        return f"{romanize(base).capitalize()} ({romanize(m.group(2)).capitalize()})"
    if kana.endswith("けん"):  # prefecture; と/ふ/どう ones are in SPECIAL
        return romanize(kana[:-2]).capitalize()
    for suf, word in SUFFIXES:
        if kana.endswith(suf) and len(kana) > len(suf):
            return f"{romanize(kana[:-len(suf)]).capitalize()} {word}"
    return romanize(kana).capitalize()


def in_city_table(where):
    for loc in where.split():
        parts = loc.split("=")[0].split(":")
        if len(parts) == 3 and parts[0] in CITY_RANGES:
            sec, lo, hi = CITY_RANGES[parts[0]]
            if int(parts[1]) == sec and lo <= int(parts[2], 16) < hi:
                return True
    return False


def cmd_cities(dump, out):
    rows = []
    with open(dump, encoding="utf-8", newline="") as fh:
        r = csv.reader(fh, delimiter="\t", quoting=csv.QUOTE_NONE)
        next(r)
        for text, _, where in r:
            if in_city_table(where):
                rows.append((text, place_name(text), where))
    with open(out, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n", quoting=csv.QUOTE_NONE,
                       escapechar=None, quotechar=None)
        w.writerow(["text", "translation", "where"])
        w.writerows(rows)
    print(f"wrote {len(rows)} place names to {out}")


def main():
    if len(sys.argv) >= 2 and sys.argv[1] == "romanize":
        for k in sys.argv[2:]:
            print(k, "->", place_name(k))
    elif len(sys.argv) == 4 and sys.argv[1] == "cities":
        cmd_cities(sys.argv[2], sys.argv[3])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
