#!/usr/bin/env python3
"""Lists Homeland's items, monsters and shops, and changes them through a mod.

    tools/gamedata.py [--iso ISO] list [DIR]        items.csv, monsters.csv and shops.csv
    tools/gamedata.py [--iso ISO] show MOD.json...  what a mod changes, before and after

A mod for data is a .json without a "pack" or "replaces". It goes to tools/playtest.py and
tools/newcreature.py like the ones with creatures, alone or together with them:

    {
      "name": "Cheaper herbs",
      "items": {"Herb": {"sell": 5}, "Twig": {"attack": 3}},
      "monsters": {"0x33": {"hp": 60, "money": 40,
                            "drops": {"chance": 50, "Herb": 3, "Revive Stone": 1}}},
      "shops": {"0": {"Herb": 2, "Revive Stone": 400, "Twig": null}}
    }

Items and monsters go by number, or by name where only one has it. Shops go by the
number of their list, which several shops can share; a price adds an item or changes
it, null takes it out. Drops replace the monster's: the chance of a drop in percent,
then items with weights (3 to 1 here). The solo story and the other modes have separate
shops and drops. A change is for both, or with "solo" or "other" for one of them:

    "shops": {"0": {"other": {"Herb": 2}}},  "drops": {"solo": {"chance": 50, "Herb": 1}}

The price a shop pays for an item is the item's "sell"; what it asks is in the shop's list.
"eaten" is the life an item gives with the technique of eating items (MakeImbibe). What it
does when used is in the code (SToolItem::MakePhenomenon), so it is only listed.
"""

import argparse
import collections
import csv
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402
import cndy  # noqa: E402
import newcreature  # noqa: E402
import script  # noqa: E402
import tfh  # noqa: E402

ITEMS, FIRST_MONSTER, MONSTERS = 0x172, 0x27, 289
EQUIPMENT = range(1, 0x76)  # the items with a row in gItemTable, from 1
GOODS = range(0x77, ITEMS)  # ... in gItemBonusTable
# Each field: table, size of a row, offset, format. (CCreature.h, SPlayer.cpp, Item.cpp)
KIND, TABLE, BONUS = ("gItemKind", 6), ("gItemTable", 24), ("gItemBonusTable", 6)
ITEM_FIELDS = {"sell": (*KIND, 0, ">H"), "attack": (*TABLE, 6, ">h"), "defense": (*TABLE, 8, ">h"),
               "force": (*TABLE, 10, ">b"), "agility": (*TABLE, 11, ">b"), "mind": (*TABLE, 12, ">b"),
               "hit": (*TABLE, 13, ">b"), "evade": (*TABLE, 14, ">b"), "critical": (*TABLE, 15, ">b"),
               "eaten": (*BONUS, 4, ">h")}
MONSTER_FIELDS = {"level": (16, ">B"), "hp": (12, ">h"), "mp": (14, ">h"), "attack": (20, ">h"), "defense": (22, ">h"),
                  "force": (17, ">B"), "agility": (18, ">B"), "mind": (19, ">B"), "hit": (24, ">b"), "evade": (25, ">b"),
                  "exp": (4, ">i"), "money": (8, ">i")}
MODES = {"solo": 0, "other": 1}  # the order of a monster's drops, and of a shop's lists
DROPS, DROP_ROW, DROP_ROWS = "gMonsterDropTable", 0x4A, 109
REWARDS = {1: "points", 2: "a monster", 3: "life", 4: "POW", 5: "condition 11", 6: "condition 29", 7: "element 7",
           8: "element 8", 9: "element 9", 10: "element 10", 11: "element 11"}  # WorldStateQuery13C
USED = {121: "revives", 122: "70 life", 123: "150 life", 124: "300 life", 125: "all life", 126: "150 life",
        127: "50 life", 128: "50 POW", 129: "150 POW", 130: "all POW", 131: "all life and POW", 152: "100 life"}
# Where a shop is, by the start of its class's name.
TOWNS = {"Croats": "Clotz Village", "Dm_Croats": "Clotz Village", "Kanel": "Kanel", "Ilmina": "Illumina", "Kiro": "Kiro",
         "Apricant": "Aprikant", "Palmalla": "Palmara", "Polka": "Polka", "Valk": "Balk", "Kokotto": "Cocotte Village"}
SHOP_GOODS = 15  # MenuShopBuy
SHOP_LIST = re.compile(r"    push(?:8 )?(\d+)\n    over\n    eq\n    jumpt (\w+)\n    jump \w+\n\2:\n    builtin 771 0\n"
                       r"    jumpf \w+\n    fillarg 0 (.*)\n    jump \w+\n\w+:\n    fillarg 0 (.*)\n")


def is_data(spec):
    return not {"pack", "replaces", "area", "mascot"} & set(spec)


class Data:
    """The tables of one .rel."""

    def __init__(self, module):
        self.m = module
        self.drops = bytearray(module.get(DROPS, DROP_ROW * DROP_ROWS, 0)) if DROPS in module.symbols else None

    def item(self, i, field):
        table, size, at, kind = ITEM_FIELDS[field]
        row = i if table == "gItemKind" else i - EQUIPMENT.start if table == "gItemTable" else i - GOODS.start
        if table not in self.m.symbols or (table == "gItemTable" and i not in EQUIPMENT) or (
                table == "gItemBonusTable" and i not in GOODS):
            return None
        return self.m.symbols[table], self.m.row(table, size, row) + at, kind

    def get_item(self, i, field):
        found = self.item(i, field)
        return None if not found else struct.unpack_from(found[2], self.m.data, found[1])[0]

    def monster(self, i, field):
        at, kind = MONSTER_FIELDS[field]
        return self.m.row("gMonsterStats", 44, i - FIRST_MONSTER) + at, kind

    def get_monster(self, i, field):
        at, kind = self.monster(i, field)
        return struct.unpack_from(kind, self.m.data, at)[0]

    def get_drops(self, i, mode):
        """(chance, [(kind, value, weight)], the number of the row)"""
        number, chance = self.m.get("gMonsterStats", 44, i - FIRST_MONSTER)[40 + 2 * MODES[mode]:][:2]
        if not chance or number >= len(self.drops) // DROP_ROW:
            return 0, [], number
        row = self.drops[DROP_ROW * number:]
        out, before = [], 0
        for k in range(row[3]):
            upto, kind, _, value, _ = struct.unpack_from(">hBBHh", row, 10 + 8 * k)
            out.append((kind, value, upto - before))
            before = upto
        return min(chance, 100), out, number


def put(data, at, kind, value, what):
    try:
        struct.pack_into(kind, data, at, value)
    except struct.error:
        raise SystemExit(f"{what} can't be {value}") from None


class Names:
    """The names of the items and monsters, for looking them up."""

    def __init__(self, module):
        self.items = [module.name(i, "gItemNames") for i in range(ITEMS)]
        self.monsters = {i: module.name(i) for i in range(FIRST_MONSTER, FIRST_MONSTER + MONSTERS)}

    @staticmethod
    def find(names, key, what):
        if re.fullmatch(r"\d+|0x[0-9a-fA-F]+", key):
            i = int(key, 0)
            if i not in names or i == 0:
                raise SystemExit(f"there is no {what} {key}")
            return i
        found = [i for i, n in names.items() if n.lower() == key.lower()]
        if len(found) != 1:
            raise SystemExit(f"no {what} is called {key}" if not found else
                             f"{len(found)} {what}s are called {key}; use a number: " + ", ".join(map(hex, found)))
        return found[0]

    def item(self, key):
        return self.find(dict(enumerate(self.items)), key, "item")

    def monster(self, key):
        return self.find(self.monsters, key, "monster")


def by_mode(change, what):
    """{mode: change} of a change for both modes or one."""
    if not isinstance(change, dict):
        raise SystemExit(f"{what} must be a list of changes in {{}}")
    if set(change) & set(MODES):
        if set(change) - set(MODES):
            raise SystemExit(f"{what} has changes both inside and outside of \"solo\" and \"other\"")
        return change
    return dict.fromkeys(MODES, change)


def patch_tables(module, specs, names):
    """Makes the changes to items and monsters in a .rel."""
    d = Data(module)
    added = False
    for spec in specs:
        for key, change in spec.get("items", {}).items():
            i = names.item(key)
            for field, value in change.items():
                if field not in ITEM_FIELDS:
                    raise SystemExit(f"items have no {field!r}; they have {', '.join(ITEM_FIELDS)}")
                table = ITEM_FIELDS[field][0]
                if table == "gItemTable" and i not in EQUIPMENT or table == "gItemBonusTable" and (
                        i not in GOODS or d.get_item(i, field) == -1):
                    raise SystemExit(f"{names.items[i]} has no {field}")
                if value < 0 and field in ("sell", "eaten"):
                    raise SystemExit(f"{names.items[i]}: {field} can't be {value}")
                found = d.item(i, field)
                if found:  # the client has no gItemBonusTable
                    put(module.data, found[1], found[2], value, f"{names.items[i]}: {field}")
        for key, change in spec.get("monsters", {}).items():
            i = names.monster(key)
            what = names.monsters[i]
            for field, value in change.items():
                if field == "drops":
                    continue
                if field not in MONSTER_FIELDS:
                    raise SystemExit(f"monsters have no {field!r}; they have drops, {', '.join(MONSTER_FIELDS)}")
                if value < (1 if field in ("hp", "level") else 0) and field not in ("hit", "evade"):
                    raise SystemExit(f"{what}: {field} can't be {value}")
                put(module.data, *d.monster(i, field), value, f"{what}: {field}")
            for mode, drops in by_mode(change.get("drops", {}), f"{what}: drops").items():
                if not drops:
                    continue
                goods = {names.item(k): v for k, v in drops.items() if k != "chance"}
                chance = drops.get("chance")
                if not isinstance(chance, int) or not 0 <= chance <= 100 or not 1 <= len(goods) <= 8 or any(
                        not isinstance(w, int) or w < 1 for w in goods.values()) or sum(goods.values()) > 255:
                    raise SystemExit(f"{what}: drops need a chance from 0 to 100 and 1 to 8 items with weights of 255 in all")
                if d.drops is None:
                    number = 0  # the client doesn't look at drops
                else:
                    # A row of its own, since monsters and chests share the original ones.
                    row, upto = bytearray(DROP_ROW), 0
                    for k, (item, weight) in enumerate(goods.items()):
                        upto += weight
                        struct.pack_into(">hBBHh", row, 10 + 8 * k, upto, 0, 0, item, 0)
                    struct.pack_into(">4B3h", row, 0, 0, 1, 1, len(goods), 0, 0, upto - 1)
                    number = len(d.drops) // DROP_ROW
                    if number > 0xFF:
                        raise SystemExit("too many monsters with new drops")
                    d.drops += row
                    added = True
                at = module.row("gMonsterStats", 44, i - FIRST_MONSTER) + 40 + 2 * MODES[mode]
                module.data[at:at + 2] = bytes([number, chance])
    if added:
        module.move(DROPS, bytes(d.drops))


def shop_lists(text):
    """{number: ({item: price} of the solo story, of the other modes)} from the class of the shops."""
    out = {}
    for m in SHOP_LIST.finditer(shop_part(text)):
        lists = [list(map(int, m[k].split())) for k in (3, 4)]
        out[int(m[1])] = tuple(dict(zip(v[::2], v[1::2])) for v in lists)
    return out


def shop_part(text):
    at = text.find("\nclass CitizenShop : ")
    if at < 0:
        return ""
    end = text.find("\nclass ", at + 1)
    return text[at:end if end >= 0 else len(text)]


def patch_shops(text, specs, names):
    """A script's text with the changed lists. Every script with a shop has all the lists."""
    part = shop_part(text)
    lists = shop_lists(text)
    for spec in specs:
        for key, change in spec.get("shops", {}).items():
            number = int(key) if key.isdigit() else -1
            if number not in lists:
                raise SystemExit(f"there is no shop list {key}")
            for mode, goods in by_mode(change, f"shop {key}").items():
                now = lists[number][MODES[mode]]
                for item, price in goods.items():
                    i = names.item(item)
                    if price is None:
                        if i not in now and set(change) & set(MODES):
                            raise SystemExit(f"shop {key} doesn't sell {names.items[i]}")
                        now.pop(i, None)
                    elif not isinstance(price, int) or not 0 < price < 1000000:
                        raise SystemExit(f"shop {key}: the price of {names.items[i]} can't be {price}")
                    else:
                        now[i] = price
                if not 1 <= len(now) <= SHOP_GOODS:
                    raise SystemExit(f"shop {key} would sell {len(now)} things; it can be 1 to {SHOP_GOODS}")

    def line(m):
        out, start = m[0], m.start()
        for k in (4, 3):  # the later one first
            goods = lists[int(m[1])][k - 3]
            new = " ".join(f"{i} {p}" for i, p in goods.items())
            out = out[:m.start(k) - start] + new + out[m.end(k) - start:]
        return out

    return text.replace(part, SHOP_LIST.sub(line, part))


def patch_scripts(disc, worlds, entries, specs, names):
    """Changes the shops in all scripts; entries has those that are changed already."""
    if not any(spec.get("shops") for spec in specs):
        return 0
    count = 0
    for e in range(allbin.ENTRY_COUNT):
        if e in script.GLOBALS or disc.src.entry(disc.offsets[e], 4) != b"CNDY":
            continue
        data = entries.get(e) or disc.entry(e)
        if b"createSellArray\0" not in data or b"CitizenShop\0" not in data or b"AreaShop\0" in data:  # area.py's
            continue
        old = script.to_text(cndy.Cndy(data), worlds)
        new = patch_shops(old, specs, names) if shop_part(old) else old
        if new != old:
            try:
                entries[e] = script.assemble(new, worlds)
            except script.ScriptError as x:
                raise SystemExit(f"script {e}: {x}") from None
            count += 1
    if not count:
        raise SystemExit("the shops are the same as before")
    return count


def warnings(specs, names, item_price, lists):
    """Things that are allowed but probably not meant."""
    out = set()
    for goods in (g for pair in lists.values() for g in pair):
        for i, price in goods.items():
            if item_price(i) > price:
                out.add((i, item_price(i), price))
    return [f"{names.items[i]} sells for {a} and costs {b}: endless money" for i, a, b in sorted(out)]


# --- the lists -----------------------------------------------------------------

def shops(disc, worlds, group):
    """[(list number, shop, town, area, mode)] and the lists."""
    out, lists = set(), None
    for zone in range(326):
        for e in newcreature.zone_scripts(disc, group, zone):
            data = disc.entry(e)
            if b"getAssortmentID\0" not in data:
                continue
            s = cndy.Cndy(data)
            text = script.to_text(s, worlds)
            if shop_part(text):
                lists = lists or shop_lists(text)
            mode = "solo" if script.world_of(s, worlds).entry == script.GLOBALS[0] else "other"
            for part in re.split(r"^class ", text, flags=re.M)[1:]:
                if part.startswith("CitizenShop") or "getAssortmentID/0" not in part:
                    continue
                label = re.search(r"getAssortmentID/0 (\w+)", part)[1]
                body = re.split(r"^\w+:$", part[part.index(f"\n{label}:\n") + len(label) + 3:], flags=re.M)
                name = re.search(r'push "([^"]*)"\n    call setName 1', part)
                # One list, or by the story: the numbers it can return, to the end of the method.
                starts = {x for x in re.findall(r"^  (?:static|method) \S+ (\w+)$", part, re.M)}
                code = part[part.index(f"\n{label}:\n") + len(label) + 3:]
                end = re.search(rf"^(?:{'|'.join(starts)}):$", code, re.M)
                code = code[:end.start()] if end else code
                for n in re.findall(r"push(?:8 )?(\d+)\n    return\n", code) or re.findall(r"push(?:8 )?(\d+)", body[0])[:1]:
                    kind = part.split(" ")[0]
                    out.add((int(n), name[1] if name else kind, TOWNS.get(kind.rsplit("_", 1)[0]), zone, mode))
    return sorted(out, key=str), lists


def area_names():
    out = {}
    with open(os.path.join(HERE, "..", "translation", "banners.tsv"), encoding="utf-8") as f:
        for row in csv.reader(f, delimiter="\t", quoting=csv.QUOTE_NONE):
            if row and row[0].isdigit():
                out[int(row[0])] = row[3]
    return out


def write(path, head, rows):
    with open(path, "w", newline="", encoding="utf-8-sig") as f:  # so that Excel sees it is UTF-8
        out = csv.writer(f)
        out.writerow(head)
        out.writerows(rows)
    print(f"{path}: {len(rows)} rows")


def cmd_list(disc, folder):
    os.makedirs(folder, exist_ok=True)
    module = newcreature.Module(disc, "alone")
    d, names, worlds = Data(module), Names(module), script.worlds(disc)
    raw = disc.src.dol_bytes(allbin.GROUP_TABLE, 4 * allbin.GROUP_COUNT)
    group = lambda g: struct.unpack_from(">HH", raw, 4 * g)  # noqa: E731
    banners = area_names()

    def area(zone):
        first, count = group(zone * 7 + 6)
        return next((banners[e] for e in range(first, first + count) if e in banners), f"area {zone}")

    where, lists = shops(disc, worlds, group)
    of = collections.defaultdict(dict)
    for n, shop, town, zone, mode in where:
        of[n, mode].setdefault(f"{shop}, {town or area(zone)}")
    rows, sold = [], collections.defaultdict(set)
    for n, pair in sorted(lists.items()):
        for mode, k in MODES.items():
            for i, price in pair[k].items():
                rows.append((n, "; ".join(of[n, mode]) or "(not used)", mode, i, names.items[i], price, d.get_item(i, "sell")))
                if of[n, mode]:
                    sold[i].add(n)
    write(os.path.join(folder, "shops.csv"), ("list", "shops", "mode", "item", "name", "price", "shop pays"), rows)

    # Where the monsters are, from the areas' spawn lists.
    found = collections.defaultdict(dict)
    for zone in range(326):
        for e in newcreature.zone_scripts(disc, group, zone):
            data = disc.entry(e)
            text = script.to_text(cndy.Cndy(data), worlds)
            for call in re.finditer(r"((?:    push\S*(?: \S+)?\n){4})    call addSpawn 4\n", text):
                values = re.findall(r"push(?:8 | )?(\d+)$", call[1], re.M)
                if len(values) == 4 and int(values[2]) in names.monsters:
                    found[int(values[2])].setdefault(area(zone))
    rows, dropped = [], collections.defaultdict(dict)
    for i, name in names.monsters.items():
        drops = []
        for mode in MODES:
            chance, goods, _ = d.get_drops(i, mode)
            total = sum(w for *_, w in goods) or 1
            for kind, value, _ in goods:
                if kind == 0:
                    dropped[value].setdefault(name)
            drops.append(f"{chance}%: " + ", ".join(
                f"{names.items[v] if k == 0 else REWARDS.get(k, k)} {100 * w // total}%" for k, v, w in goods) if chance and goods else "")
        rows.append((f"{i:#x}", name, *(d.get_monster(i, f) for f in MONSTER_FIELDS), *drops, "; ".join(found[i])))
    write(os.path.join(folder, "monsters.csv"), ("id", "name", *MONSTER_FIELDS, "drops, solo", "drops, other modes", "areas"), rows)
    rows = []
    for i, name in enumerate(names.items):
        values = [d.get_item(i, f) for f in ITEM_FIELDS]
        rows.append((i, name, *("" if v is None or f == "eaten" and v == -1 else v for f, v in zip(ITEM_FIELDS, values)),
                     USED.get(i, ""), " ".join(map(str, sorted(sold[i]))), "; ".join(dropped[i])))
    write(os.path.join(folder, "items.csv"), ("id", "name", *ITEM_FIELDS, "when used", "shop lists", "dropped by"), rows)


def describe(disc, specs):
    """What the mods change, as lines, and warnings."""
    before, after = newcreature.Module(disc, "alone"), newcreature.Module(disc, "alone")
    names, worlds = Names(before), script.worlds(disc)
    old, out = Data(before), []
    drops = {}
    real = after.move
    after.move = lambda table, data: (drops.update({table: data}), real(table, data))
    patch_tables(after, specs, names)
    new = Data(after)
    new.drops = drops.get(DROPS, new.drops)
    for i, name in enumerate(names.items):
        for f in ITEM_FIELDS:
            a, b = old.get_item(i, f), new.get_item(i, f)
            if a != b:
                out.append(f"item {name}: {f} {a} -> {b}")
    said = lambda x: f"{x[0]}% " + ", ".join(  # noqa: E731
        f"{names.items[v] if k == 0 else REWARDS.get(k, k)} ({w})" for k, v, w in x[1]) if x[1] else "nothing"
    for i, name in names.monsters.items():
        for f in MONSTER_FIELDS:
            a, b = old.get_monster(i, f), new.get_monster(i, f)
            if a != b:
                out.append(f"monster {name} ({i:#x}): {f} {a} -> {b}")
        for mode in MODES:
            a, b = old.get_drops(i, mode), new.get_drops(i, mode)
            if a != b:
                out.append(f"monster {name} ({i:#x}): drops, {mode}: {said(a)} -> {said(b)}")
    e = next(e for e in range(allbin.ENTRY_COUNT) if disc.src.entry(disc.offsets[e], 4) == b"CNDY"
             and b"getAssortmentID\0" in disc.entry(e) and shop_part(script.to_text(cndy.Cndy(disc.entry(e)), worlds)))
    text = script.to_text(cndy.Cndy(disc.entry(e)), worlds)
    a, b = shop_lists(text), shop_lists(patch_shops(text, specs, names))
    for n in a:
        for mode, k in MODES.items():
            for i in {**a[n][k], **b[n][k]}:
                x, y = a[n][k].get(i), b[n][k].get(i)
                if x != y:
                    out.append(f"shop {n}, {mode}: {names.items[i]} " + ("added for " + str(y) if x is None else
                                                                        "taken out" if y is None else f"{x} -> {y}"))
    known = warnings(specs, names, lambda i: old.get_item(i, "sell"), a)
    return out, [w for w in warnings(specs, names, lambda i: new.get_item(i, "sell"), b) if w not in known]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", help="the disc; mods/playtest.json's if left out")
    ap.add_argument("command", choices=("list", "show"))
    ap.add_argument("args", nargs="*")
    args = ap.parse_args()
    config = {}
    if not args.iso or args.command == "list" and not args.args:
        with open(os.path.join(HERE, "..", "mods", "playtest.json")) as f:
            config = json.load(f)
    disc = tfh.Disc(args.iso or config["iso"])
    if args.command == "list":
        cmd_list(disc, args.args[0] if args.args else os.path.join(config["folder"], "lists"))
        return
    specs = []
    for path in args.args:
        with open(path) as f:
            specs.append(json.load(f))
    changes, warned = describe(disc, [s for s in specs if is_data(s)])
    print("\n".join(changes) or "nothing changes")
    for w in warned:
        print("LOOK", w)


if __name__ == "__main__":
    main()
