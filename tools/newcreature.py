#!/usr/bin/env python3
"""Adds creatures to Homeland beside the original ones, as a patch to a disc.

    tools/newcreature.py [--iso ISO] build MOD.json... OUT.iso
    tools/newcreature.py [--iso ISO] verify MOD.json... OUT.iso    compare OUT.iso with ISO

Each mod.json has:

    id       a creature id no script places; its name and stats are replaced
    like     the creature it is made from: body, animations, behaviour, stats
    module   the first of the unused module ids for its model and animations
    pack     ENTRY.comp, `like`'s pack with the new model (mods/gloop/build.py)
    name     at most as long as the name of `id` on the disc
    stats    hp, mp, level, exp, money, force, agility, mind; the rest are `like`'s
    scale    the size it is drawn at, times its model's; `like`'s if left out
    body     for a model unlike `like`'s: radius and width for touching others, top (where its
             name is) and front (how far it reaches) in its model's units; mass, length and
             size (what it needs to stand) as in gModelInfo. Its joints are numbered as in
             tools/rig.py, and its pack's modules as `like`'s
    zones    {zone: weight}: in these areas' spawn lists it is added wherever `like`
             is; weight null means `like`'s own weight
    people   {zone: {"at": [x, z], "facing": radians}}: in these areas it stands
             there and can be talked to
    says     what it says when talked to: a list of pages of up to three lines, and of
             {"ask": page, "yes": [..], "no": [..]}         a yes or no question
             {"pay": price, "then": [..], "else": [..]}     "else" if one can't
             {"item": number, "then": [..], "full": [..]}   "full" if the bag is
             {"money": amount}, {"heal": true}
             {"if": flag, "then": [..], "else": [..]}       a saved flag, such as a boss's
             {"set": flag}                                  to remember something (331 to 439 are free)
             {"marked": mark, "then": [..], "else": [..]}   the same for only this player (tools/marks.py),
             {"mark": mark}                                 where a flag is the whole world's (5 to 31)
             whose lists have the same form; nothing can follow one that has any

A .json with "area" makes an area of our own (tools/area.py).
A .json with "replaces" puts a model in the place of an original one (tools/mods.py).
A .json without either changes items, monsters and shops (tools/gamedata.py), and can
give accessories a model that shows on who wears them and add some to the dresser
(tools/accessories.py).

Every creature gets a body of its own, from number 229 on: the body tables are copied
to the end of each .rel with rows added, and the .rel's references are pointed there.

Areas with the same creature packs and the same additions share one new list, in the
place of a list that the disc holds twice (SPARES).
"""

import argparse
import json
import os
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import accessories  # noqa: E402
import allbin  # noqa: E402
import area  # noqa: E402
import cndy  # noqa: E402
import gamedata  # noqa: E402
import godview  # noqa: E402
import marks  # noqa: E402
import mascot  # noqa: E402
import mods  # noqa: E402
import packcheck  # noqa: E402
import rel  # noqa: E402
import script  # noqa: E402
import tfh  # noqa: E402
import tfh_mesh  # noqa: E402
from comp import compress, decompress  # noqa: E402

CONFIG = os.path.join(HERE, "..", "config", "GHEJ91")
SECTION = {"rodata": 4, "data": 5}
# Pairs of zones whose 12 creature packs are the same; the second's become free.
SPARES = (12, 221), (242, 243), (124, 125), (111, 115)
BODIES = 229  # rows of the body tables; the first new one's number
MONSTERS = range(0x27, 0x148)  # the creature ids with a row in gMonsterStats
MODEL_HEAP, MODELS, ARAM, ANIMATIONS = 0x13B000, 12, 0x24C000, 192  # AppearanceCCreature.cpp
# The two global scripts: a zone has a script for each, the solo story's and the other
# modes', which name the global's functions by their offsets in its names.
GLOBALS = script.GLOBALS
CITIZEN = "6 642"  # the inherited slots and first method number of every class of townspeople
LINE = 30  # letters; a balloon breaks longer lines
# The steps of a conversation, and the ways it can go on after them.
STEPS = {"ask": ("yes", "no"), "pay": ("then", "else"), "item": ("then", "full"), "heal": (), "if": ("then", "else"), "money": (), "set": (),
         "marked": ("then", "else"), "mark": ()}
STATS = {"exp": (4, "i"), "money": (8, "i"), "hp": (12, "h"), "mp": (14, "h"), "level": (16, "B"),
         "force": (17, "B"), "agility": (18, "B"), "mind": (19, "B")}


class Module:
    """A .rel of the disc whose tables can be changed in place."""

    def __init__(self, disc, name):
        files = disc.src.fst_files()
        self.path = next(k for k in files if k.endswith(name + ".rel"))
        _, off, size = files[self.path]
        self.data = bytearray(disc.src._read(off, size))
        self.sections = rel.Rel(bytes(self.data)).sections
        self.added = bytearray()
        self.symbols, self.moved = {}, {}
        self.names = {}
        for line in open(os.path.join(CONFIG, name, "symbols.txt")):
            m = re.match(r"(\w+) = \.(\w+):0x(\w+);.*size:0x(\w+)", line)
            if m and m[2] in SECTION:
                self.symbols[m[1]] = SECTION[m[2]], int(m[3], 16), int(m[4], 16)
        if name == "alone":  # its symbol is the split's start
            self.symbols["gCreatureKindInfo"] = SECTION["rodata"], 0x18258, 0xBA10

    def row(self, table, size, i):
        """File offset of a table's row."""
        sec, off, total = self.symbols[table]
        if not 0 <= i * size < total:
            raise SystemExit(f"{table} has no row {i}")
        return self.sections[sec][0] + off + i * size

    def get(self, table, size, i):
        o = self.row(table, size, i)
        return bytes(self.data[o:o + size])

    def put(self, table, size, i, row):
        if len(row) != size:
            raise SystemExit(f"{table}: a row is {size} bytes")
        o = self.row(table, size, i)
        self.data[o:o + size] = row

    def move(self, table, data):
        """Puts new contents of a table at the end of the module, and points its users there."""
        sec, off, total = self.symbols[table]
        r = rel.Rel(bytes(self.data))
        mine = [x for x in r.relocs if x.module == r.id and x.target_sec == sec and off <= x.addend < off + total]
        if not mine or any(x.addend != off for x in mine):
            raise SystemExit(f"{table} is not only used by its start")
        if any(x.src_sec == sec and off <= x.src_off < off + total for x in r.relocs):
            raise SystemExit(f"{table} holds pointers")
        self.added += bytes(-len(self.added) % 32)
        for x in mine:
            struct.pack_into(">BI", self.data, x.pos + 3, SECTION["data"], self.sections[SECTION["data"]][1]
                             + len(self.added))
        self.moved[table] = SECTION["data"], self.sections[SECTION["data"]][1] + len(self.added), len(data)
        self.added += data

    def finish(self):
        """Adds what was moved to the last section, .data."""
        longer, _, _ = rel.Rel(bytes(self.data)).append_to_section(SECTION["data"], bytes(self.added))
        self.data = bytearray(longer)
        self.added = bytearray()
        self.sections = rel.Rel(bytes(self.data)).sections
        self.symbols.update(self.moved)
        self.moved = {}

    def name_at(self, i, table="gCitizenNames"):
        """The .rel's contents, and its reference to a creature's name, or an item's."""
        sec, off, _ = self.symbols[table]
        r = rel.Rel(bytes(self.data))
        return r, next(x for x in r.relocs if x.type == rel.R_PPC_ADDR32 and (x.src_sec, x.src_off) == (sec, off + 4 * i))

    def name(self, i, table="gCitizenNames"):
        if table not in self.names:
            sec, off, size = self.symbols[table]
            self.names[table] = {(x.src_off - off) // 4: x for x in rel.Rel(bytes(self.data)).relocs
                                 if x.type == rel.R_PPC_ADDR32 and x.src_sec == sec and off <= x.src_off < off + size}
        x = self.names[table][i]
        o = self.sections[x.target_sec][0] + x.addend
        return self.data[o:self.data.index(0, o)].decode("cp932")

    def set_name(self, i, name):
        r, x = self.name_at(i)
        if x.module != r.id or sum((y.module, y.target_sec, y.addend) == (x.module, x.target_sec, x.addend)
                                   for y in r.relocs) != 1:
            raise SystemExit(f"the name of {i:#x} is shared")
        o = self.sections[x.target_sec][0] + x.addend
        room = self.data.index(0, o) - o
        if len(name) > room:
            raise SystemExit(f"the name can be at most {room} bytes")
        self.data[o:o + room] = name.ljust(room, b"\0")


def add_variants(m, lists, table, size, bodies):
    """Gives new bodies ({number: the one it is like}) their model's entry of each action, in rows put before the table.

    Actions list their rows as first and count; the code finds a row by its body and
    checks numbers only against the table's end (MotionPlayer.cpp, Variants114DA4.cpp).
    People have no entries.
    """
    new_lists = bytearray(m.get(lists, 0x700, 0))
    rows = []
    for new, like in bodies.items():
        found = []
        for action in range(0xE0):
            first, count = struct.unpack_from(">ih", m.get(lists, 0x700, 0), 8 * action)
            for k in range(first, first + count):
                if m.get(table, size, k)[0] == like:
                    found.append((action, first, m.get(table, size, k)))
        if not found:
            continue
        if len(found) != 1 or found[0][:2] != (0, 0):
            raise SystemExit(f"{table}: only a body with one entry, in the first action, can be copied")
        rows.insert(0, bytes([new]) + found[0][2][1:])
    if not rows:
        return
    # The lists end where the table starts, so moving them makes room for the rows.
    (sec, at, total), (tsec, tat, _) = m.symbols[lists], m.symbols[table]
    if (sec, at + total) != (tsec, tat) or len(rows) * size > total:
        raise SystemExit(f"{lists} is not right before {table}, or is too small")
    first, count = struct.unpack_from(">ih", new_lists, 0)
    struct.pack_into(">ih", new_lists, 0, first - len(rows), count + len(rows))
    m.move(lists, bytes(new_lists))
    o = m.sections[tsec][0] + tat
    m.data[o - len(rows) * size:o] = b"".join(rows)


def patch_tables(m, jobs):
    """Gives each job's new creature a body made of its model's with modules renumbered by ids."""
    t = m.symbols
    kinds = m.get("gCreatureKindTable", 620, 0)
    if BODIES in kinds:
        raise SystemExit("this disc already has an added body")
    body = {BODIES + k: kinds[job["like"]] for k, job in enumerate(jobs)}
    # Without new creatures client.rel stays as it is (tools/packcheck.py); mascots need alone.rel's tables moved.
    if "gCreatureAnims" in t and (jobs or m.path.endswith("alone.rel")):
        anims, infos = m.get("gCreatureAnims", 68 * BODIES, 0), m.get("gCreatureKindInfo", 0xD0 * BODIES, 0)
        for job, old in zip(jobs, body.values()):
            row = struct.unpack(">17i", m.get("gCreatureAnims", 68, old))
            anims += struct.pack(">17i", *(job["ids"][a] if a != -1 else -1 for a in row))
            info, own = bytearray(m.get("gCreatureKindInfo", 0xD0, old)), job["spec"].get("body")
            if own:
                struct.pack_into(">2f", info, 0, own["radius"], own["width"])
                for k, y, z in ((5, own["top"], 0), (6, own["top"] / 2, 0), (8, own["top"] / 2, own["front"]),
                                (9, own["top"] / 2, own["front"])):
                    struct.pack_into(">3f", info, 8 + 20 * k + 8, 0, y, z)
            infos += info
            m.put("gModelVariants", 1, job["new"], m.get("gModelVariants", 1, job["like"]))
        add_variants(m, "gMotionDefRanges", "gMotionDefs", 128, body)
        m.move("gCreatureAnims", anims)
        m.move("gCreatureKindInfo", infos)
    if "gVariants" in t:
        add_variants(m, "gVariantLists", "gVariants", 6, body)
    for number, job in zip(body, jobs):
        spec, like, new = job["spec"], job["like"], job["new"]
        m.put("gCreatureKindTable", 1, new, bytes([number]))
        info = list(struct.unpack(">6f", m.get("gModelInfo", 24, like)))
        info[4] = spec.get("scale", info[4])  # CreatureModelInfo::mScale
        for k, name in (2, "mass"), (3, "length"), (5, "size"):
            info[k] = spec.get("body", {}).get(name, info[k])
        m.put("gModelInfo", 24, new, struct.pack(">6f", *info))
        if new in MONSTERS and like in MONSTERS:
            stats = bytearray(m.get("gMonsterStats", 44, like - MONSTERS.start))
            for key, value in spec.get("stats", {}).items():
                at, kind = STATS[key]
                struct.pack_into(">" + kind, stats, at, value)
            m.put("gMonsterStats", 44, new - MONSTERS.start, bytes(stats))
        elif spec.get("stats") or spec.get("zones"):
            raise SystemExit(f"{new:#x} or {like:#x} is not a monster's id")
        m.set_name(new, spec["name"].encode("cp932"))
    m.finish()


def renumber(members, first):
    """The pack's modules with ids from `first` on, and {old id: new id}."""
    ids = {struct.unpack(">I", m[:4])[0]: first + k for k, m in enumerate(members)}
    out = []
    for data in members:
        m = tfh.parse(data)
        m["id"] = ids[m["id"]]
        for n in m["nodes"]:
            for c in n.get("curves", []):
                c["ref"] = (ids.get(c["ref"][0], c["ref"][0]), c["ref"][1])
        new = tfh.build(m)
        out.append(new + bytes(-len(new) % 4))
    return out, ids


def global_of(disc, script):
    """The global script that a zone's script belongs to."""
    found = []
    for e in GLOBALS:
        g = cndy.Cndy(disc.entry(e))
        parents = {c["parent"] for c in script.chunks if c["parent"] < cndy.LOCAL}
        if parents and parents <= {c["name"] for c in g.chunks} and any(g_name(g, p) == "Zone" for p in parents):
            found.append(g)
    if len(found) != 1:
        raise SystemExit("can't tell which global script a zone's script belongs to")
    return found[0]


def g_name(script, at):
    return script.sym_blob[at:script.sym_blob.index(b"\0", at)].decode("latin1")


def number_of(script, name):
    """The number of a name in a script's own names, or None."""
    at = [o for o in script.sym_offset if g_name(script, o) == name]
    return at[0] if at else None


def add_spawns(disc, data, like, new, weight):
    """A zone script whose spawn lists have `new` wherever they have `like`, and how many do."""
    s = cndy.Cndy(data)
    chunk = s.chunks[-1]
    name = number_of(global_of(disc, s), "addSpawn")
    ops = list(s.walk(chunk))
    code = data[chunk["code"]:chunk["code"] + chunk["code_size"]]
    push = {0x3C: 0, 0x3D: 1}
    inserts = []  # (offset, bytes)
    for k, (at, op, args) in enumerate(ops):
        if op != 0x28 or args[0][2] != name or args[1][2] != 4:
            continue
        pushes = ops[k - 4:k]
        if any(p[1] not in (0x3C, 0x3D, 0x3E) for p in pushes) or ops[k + 1][1] != 0x16:
            raise SystemExit("an addSpawn call has an unexpected form")
        values = [push.get(p[1], p[2][0][2] if p[2] else None) for p in pushes]
        if values[2] != like:
            continue
        words = [values[0], values[1], new, values[3] if weight is None else weight]
        call = b"".join(bytes([0x3E, w]) for w in words) + code[at:ops[k + 1][0] + 1]
        inserts.append((ops[k + 1][0] + 1, call))
    if not inserts:
        return data, 0

    moved = lambda at: at + sum(len(c) for o, c in inserts if o <= at)  # noqa: E731
    for at, op, args in ops:
        if op in (0x25, 0x26, 0x27):
            end = at + 5
            to = end + struct.unpack(">i", struct.pack(">I", args[0][2]))[0]
            if moved(to) - moved(end) != to - end:
                raise SystemExit("a jump crosses a spawn list")
    out = bytearray()
    last = 0
    for at, call in inserts:
        out += code[last:at] + call
        last = at
    out += code[last:]
    out += bytes(-len(out) % 4)

    head = 12 + 4 + 4 * len(chunk["A"]) + 4 + 12 * len(chunk["B"]) + 4 + 4 + 12 * len(chunk["M"]) + 4
    if chunk["code"] + chunk["code_size"] != len(data):
        raise SystemExit("the zone's class is not the script's last")
    start = chunk["code"] - head
    h = struct.pack(">3I", chunk["name"], chunk["parent"], chunk["f0c"])
    h += struct.pack(f">{len(chunk['A']) + 1}I", len(chunk["A"]), *chunk["A"])
    methods = lambda l: struct.pack(">I", len(l)) + b"".join(  # noqa: E731
        struct.pack(">3I", n, argc, moved(at)) for n, argc, at in l)
    h += methods(chunk["B"]) + struct.pack(">I", chunk["mbase"]) + methods(chunk["M"]) + struct.pack(">I", len(out))
    size_at = s.str_start + len(s.str_blob) + 4 + 4 * (len(s.chunks) - 1)
    size = struct.unpack_from(">I", data, size_at)[0]
    if size & 0xFFFF != len(data) - start or head + len(out) > 0xFFFF:
        raise SystemExit("unexpected chunk size")
    size = size & 0xFFFF0000 | head + len(out)
    result = data[:size_at] + struct.pack(">I", size) + data[size_at + 4:start] + h + out
    cndy.Cndy(result)  # reads back
    return result, len(inserts)


def talk_code(talk):
    """The operations of a conversation, a list of steps as in the text at the top.

    They are written like the original townspeople's: the balloon stops at the mark at
    the end of each page, and closes at the last one's. A question stays open for the menu.
    """
    out, count = [], 0

    def page(text, mark, more):
        lines = text.split("\n")
        if len(lines) > 3 or any(len(x.encode("cp932")) > LINE for x in lines):
            raise SystemExit(f"a page has at most 3 lines of {LINE} letters: {text!r}")
        out.extend(["text_clear", "push " + script.quote(("\n" if more else "") + text + mark), "text_add", "text_push",
                    f"call {'say_continue' if more else 'say'} 1", "drop"])

    def steps(talk):
        nonlocal count
        opened = False

        def close():
            nonlocal opened
            if opened:
                out.extend(["text_clear", 'push "■"', "text_add", "text_push", "call say_continue 1", "drop"])
            opened = False

        for k, step in enumerate(talk):
            if isinstance(step, str):
                page(step, "▼", opened)
                opened = True
                continue
            kind = [key for key in step if key in STEPS]
            if len(kind) != 1 or set(step) - {kind[0], *STEPS[kind[0]]}:
                raise SystemExit(f"a step of a conversation has an unknown form: {step}")
            kind, ways = kind[0], [step.get(key, []) for key in STEPS[kind[0]]]
            if ways and k != len(talk) - 1:
                raise SystemExit(f"nothing can follow {kind!r}; put it into its {' and '.join(STEPS[kind])}")
            if kind not in ("item", "if", "marked") and any(not w or not (isinstance(w[0], str) or "pay" in w[0]) for w in ways):
                raise SystemExit(f"{' and '.join(STEPS[kind])} of {kind!r} must begin with something to say")
            if kind in ("pay", "money", "item") and not (isinstance(step[kind], int) and 0 < step[kind] < 1 << 20):
                raise SystemExit(f"{kind!r} needs a number")
            if kind == "ask":
                page(step[kind], "{FE:07}★", opened)
                opened = False
                out.extend(["push1", "arg 0", "callobj menuCommonYesNoBool 1"])
            else:
                close()
            if kind == "if":
                out.append(f"var 1 {int(step[kind])}")
            elif kind == "set":
                out.extend(["push1", f"setvar 1 {int(step[kind])}"])
            elif kind in ("mark", "marked"):
                out.extend([f"push8 {marks.number(step[kind])}", "arg 0"])
                out.extend(["callobj participate 1", "drop"] if kind == "mark" else ["callobj isParticipate 1"])
            elif kind == "heal":  # like a night at an inn, with its sound
                out.extend(["push1", "arg 0", "callobj recoverByYadoya 1", "drop"])
            elif kind == "money":
                out.extend(["arg 0", f"push {step[kind]}", "call scrAddMoneyIM 2", "drop"])
            elif kind == "item":  # false if the bag is full
                out.extend(["arg 0", f"push {step[kind]}", "call scrAddItemIM 2"])
            elif kind == "pay":
                out.extend([f"push {step[kind]}", "arg 0", "callobj getMoney 0", "le"])
            if ways:
                count += 1
                other, end = f"other{count}", f"end{count}"
                out.append(f"jumpf {other}")
                if kind == "pay":
                    out.extend([f"push {step[kind]}", "neg", "arg 0", "callobj addMoney 1", "drop"])
                steps(ways[0])
                out.extend([f"jump {end}", f"{other}:"])
                steps(ways[1])
                out.append(f"{end}:")
        close()

    steps(talk)
    return out


def add_person(worlds, data, new, name, spot, talk):
    """A zone script with a class for a person, who is put in the area with its other people.

    Returns None for a script whose zone has no method for that. The new class goes last,
    so that the others keep their numbers.
    """
    s = cndy.Cndy(data)
    text = script.to_text(s, worlds)
    known = script.check(data, worlds)
    if re.search(rf"^name {name}$", text, re.M) or any(name in w.names for w in worlds):
        raise SystemExit(f"the script already has the name {name}")
    zone = text.index("\nclass MyZone : ")
    place = re.search(r"^  method onInitPlaceCreatures/0 (\w+)$", text[zone:], re.M)
    if "\nclass " in text[zone + 1:]:
        raise SystemExit("the zone's class is not the script's last")
    if not place:
        return None

    # The call goes to the end of the method that places the area's people, or if that
    # returns in several places, to its start.
    code = text.index(f"\n{place[1]}:\n", zone)
    starts = {m[1] for m in re.finditer(r"^  (?:static|method) \S+ (\w+)$", text[zone:], re.M)}
    after = re.compile(rf"^(?:{'|'.join(starts)}):$", re.M).search(text, code + len(place[1]) + 3)
    body = text[code:after.start() if after else len(text)]
    end = "    return_empty\n"
    if body.count(" return") == 1 and end in body and not set(body[body.index(end) + len(end):].split()) - {"nop"}:
        at = code + body.index(end)
    else:
        begin = re.match(r"\n\w+:\n    reserve \d+\n", body)
        if not begin:
            raise SystemExit("the method that places people has an unexpected form")
        at = code + begin.end()
    x, z = spot["at"]
    lines = [f"class {name} : Citizen {CITIZEN}", "static arrange/1 create", "method onInitialize/0 begin",
             "method onAsk/1 ask", "create:", "reserve 0", f"push {new}", f"push {float(spot.get('facing', 0))}f",
             f"push {float(x)}f", f"push {float(z)}f", "arg 0", "callobj createCitizenXZ 5", "return", "return_empty",
             "begin:", "reserve 0", "push " + script.quote(spot["name"]), "call setName 1", "drop", "return_empty",
             "ask:", "reserve 0", "arg 0", "call scrFaceAndZoom 1", "drop", *talk_code(talk), "return_empty"]
    # createCitizenXZ's first argument is the number of the class.
    count = len(script.world_of(s, worlds).classes) + len(s.chunks)
    lines.insert(lines.index(f"push {new}"), f"push {count}")
    text = (text[:at] + f"    self\n    callstatic {name} arrange 1\n    drop\n" + text[at:] + "\n".join(lines) + "\n")
    names = [m.end() for m in re.finditer(r"^name .*\n", text, re.M)]
    added = [n for n in ("arrange", name) if not re.search(rf"^name {n}$", text, re.M)
             and n not in script.world_of(s, worlds).names]
    text = text[:names[-1]] + "".join(f"name {n}\n" for n in added) + text[names[-1]:]
    try:
        return script.build(text, worlds, known)
    except script.ScriptError as e:
        raise SystemExit(f"{name}: {e}")


def zone_scripts(disc, group, zone):
    """The entries of a zone's scripts, first group of its seven."""
    first, count = group(zone * 7)
    return [e for e in range(first, first + count) if disc.entry(e)[:4] == b"CNDY"]


def read(mod):
    with open(mod) as f:
        return json.load(f)


def load(disc, mod):
    """A mod.json with its numbers, its pack with the new module ids, and the ids."""
    spec = read(mod)
    new, like, first = (int(str(spec[k]), 0) for k in ("id", "like", "module"))
    pack = open(os.path.join(os.path.dirname(mod), spec["pack"]), "rb").read()
    members, ids = renumber(tfh.split(decompress(pack)), first)
    offsets = [4 + 4 * (len(members) + 1)]
    for m in members:
        offsets.append(offsets[-1] + len(m))
    payload = struct.pack(f">{len(offsets) + 1}I", len(members), *offsets) + b"".join(members)
    packed = compress(payload)
    if decompress(packed) != payload:
        raise SystemExit("the compressed pack does not read back")
    return {"spec": spec, "new": new, "like": like, "ids": ids, "pack": packed,
            "zones": {int(k): v for k, v in spec.get("zones", {}).items()},
            "people": {int(k): v for k, v in spec.get("people", {}).items()}}


def make(disc, mod_files):
    """What the mods change: entries of all.bin {number: contents}, files {path: contents}, and the build's number or None."""
    data = [spec for spec in map(read, mod_files) if gamedata.is_data(spec)]
    jobs = [load(disc, mod) for mod in mod_files if "pack" in read(mod)]
    raw = bytearray(disc.src.dol_bytes(allbin.GROUP_TABLE, 4 * allbin.GROUP_COUNT))
    original = bytes(raw)
    group = lambda g: struct.unpack_from(">HH", original, 4 * g)  # noqa: E731
    entries, files, looks = {}, {}, {}
    for mod in mod_files:
        if "replaces" in read(mod):
            new = mods.replacements(disc, os.path.dirname(os.path.abspath(mod)))
            if set(new) & set(entries):
                raise SystemExit(f"{mod} replaces the same model as another mod")
            entries.update(new)
            looks.update(new)
    worlds = script.worlds(disc)
    extra = area.patch(disc, worlds, [mod for mod in mod_files if "area" in read(mod)], entries, raw)
    files.update(area.tunes([mod for mod in mod_files if "area" in read(mod)]))
    maps = godview.add_maps(disc, mod_files, entries, raw)

    used = [i for job in jobs for i in job["ids"].values()]
    if len({job["new"] for job in jobs}) != len(jobs) or len(set(used)) != len(used):
        raise SystemExit("two mods use the same creature or module id")
    for i in range(allbin.ENTRY_COUNT):  # raw modules start with their id
        if struct.unpack(">I", disc.src.entry(disc.offsets[i], 4))[0] in used:
            raise SystemExit(f"entry {i} already uses one of the new module ids")

    # The areas' creature packs, and the new ones, in the place of duplicate lists.
    span = lambda z: range(group(z * 7 + 4)[0], sum(group(z * 7 + 4)))  # noqa: E731
    content = lambda z: [entries.get(e) or disc.entry(e) for e in span(z)]  # noqa: E731
    lists = {}
    for z in sorted({z for job in jobs for z in (*job["zones"], *job["people"])} | {z for z, v in extra.items() if any(v)}):
        own, kinds = extra.get(z, ([], ()))
        packs = content(z) + own + [job["pack"] for job in jobs if z in job["zones"] or z in job["people"] or job["new"] in kinds]
        lists.setdefault(tuple(packs), []).append(z)
    if len(lists) > len(SPARES):
        raise SystemExit("too many different areas")
    for (keep, spare), (packs, zones) in zip(SPARES, lists.items()):
        room = span(spare)
        users = [g for g in range(allbin.GROUP_COUNT) if group(g)[0] != 0xFFFF and group(g)[1]
                 and group(g)[0] < room.stop and sum(group(g)) > room.start]
        if content(keep) != content(spare) or users != [spare * 7 + 4] or {keep, spare} & {z for v in lists.values() for z in v}:
            raise SystemExit("the spare list is in use")
        models = [tfh.split(decompress(p)) for p in packs]
        loaded = sum((tfh_mesh.memory(tfh.parse(m[0]))[0] + 31) & ~31 for m in models)
        anims = [len(x) + 31 & ~31 for m in models for x in m[1:]]
        print(f"zones {zones}: {len(packs)} of {MODELS} models, {loaded} of {MODEL_HEAP} bytes; {len(anims)} of "
              f"{ANIMATIONS} animations, {sum(anims)} of {ARAM} bytes")
        if len(packs) > min(MODELS, len(room)) or loaded > MODEL_HEAP or len(anims) > ANIMATIONS or sum(anims) > ARAM:
            raise SystemExit("the area is full")
        entries.update(zip(room, packs))
        struct.pack_into(">HH", raw, 4 * (spare * 7 + 4), *group(keep * 7 + 4))
        for z in zones:
            struct.pack_into(">HH", raw, 4 * (z * 7 + 4), room.start, len(packs))

    for job in jobs:
        for z, weight in job["zones"].items():
            done = {}
            for e in zone_scripts(disc, group, z):
                added, done[e] = add_spawns(disc, entries.get(e) or disc.entry(e), job["like"], job["new"], weight)
                if done[e]:
                    entries[e] = added
            print(f"zone {z}: {job['spec']['name']} in spawn lists by script {done}")
            if not any(done.values()):
                raise SystemExit(f"{job['like']:#x} is in none of the zone's spawn lists")
    for job in jobs:  # after all the spawn lists, which are looked for in the original's form
        for z, spot in job["people"].items():
            done = {}
            for e in zone_scripts(disc, group, z):
                added = add_person(worlds, entries.get(e) or disc.entry(e), job["new"],
                                   re.sub(r"\W", "", job["spec"]["name"]), {"name": job["spec"]["name"], **spot},
                                   job["spec"]["says"])
                done[e] = bool(added)
                if added:
                    entries[e] = added
            print(f"zone {z}: {job['spec']['name']} placed by script {done}")
            if not any(done.values()):
                raise SystemExit("none of the zone's scripts can place people")

    names = own = None
    for name in ("alone", "client", "server"):
        m = Module(disc, name)
        if data:
            names = names or gamedata.Names(m)
            gamedata.patch_tables(m, data, names)
        patch_tables(m, jobs)
        if name == "server":
            godview.patch(disc, m, mod_files, maps)
        if name in accessories.MODULES and any("accessories" in spec for spec in data):
            accessories.patch(disc, m, name, mod_files, entries, names, mascot.worn_body(mascot.read(mod_files)))
        if name in accessories.MODULES and any("dresser" in spec for spec in data):
            who = mascot.read(mod_files)
            accessories.patch_dresser(disc, m, name, mod_files, entries, mascot.dresser_kinds(who), mascot.dresser_own(who))
        if name == mascot.MODULE:  # last, as it adds to files whose models the dresser looks at
            own = mascot.patch(disc, m, mod_files, entries)
        elif own:
            mascot.patch_online(m, name, mod_files, own)
        files[m.path] = bytes(m.data)
        if name in marks.MODULES and any(marks.used(read(mod)) for mod in mod_files):
            files[m.path] = bytes(marks.patch(files[m.path], name))
    if data:
        count = gamedata.patch_scripts(disc, worlds, entries, data, names)
        print(f"data: {', '.join(spec.get('name', 'unnamed') for spec in data)}; shops changed in {count} scripts")
    dol = bytearray(disc.src.dol)
    at = disc.src.dol_offset(allbin.GROUP_TABLE, len(raw))
    dol[at:at + len(raw)] = raw
    files["main.dol"] = bytes(dol)
    return entries, files, packcheck.patch(disc, entries, files, looks)


def cmd_build(args):
    if os.path.exists(args.disc) and os.path.samefile(args.disc, args.iso):
        raise SystemExit("the new disc can't replace the one it is made from")
    entries, files, _ = make(tfh.Disc(args.iso), args.mods)
    with tempfile.TemporaryDirectory() as tmp:
        repl = os.path.join(tmp, "entries")
        os.mkdir(repl)
        for e, data in entries.items():
            with open(os.path.join(repl, f"{e:05}.bin"), "wb") as f:
                f.write(data)
        command = [sys.executable, os.path.join(HERE, "allbin.py"), "--iso", args.iso, "build-iso", repl, args.disc]
        for k, (path, data) in enumerate(files.items()):
            local = os.path.join(tmp, str(k))
            with open(local, "wb") as f:
                f.write(data)
            command += ["--file", f"{path}={local}"]
        subprocess.run(command, check=True)


def cmd_verify(args):
    """Every entry and file of the new disc is either as before or as intended."""
    a, b = tfh.Disc(args.iso), tfh.Disc(args.disc)
    entries, files, _ = make(a, args.mods)
    wrong = [e for e in range(allbin.ENTRY_COUNT)
             if b.entry(e) != (lambda d: d + bytes(-len(d) % 4))(entries.get(e, a.entry(e)))]
    fa, fb = a.src.fst_files(), b.src.fst_files()
    for name, (_, off, size) in fa.items():
        if name == "all.bin":
            continue
        want = files.get(name) or a.src._read(off, size)
        if name not in fb or b.src._read(*fb[name][1:]) != want:
            wrong.append(name)
    spans = sorted((o, o + s, n) for n, (_, o, s) in fb.items() if s)
    wrong += [f"{x[2]} overlaps {y[2]}" for x, y in zip(spans, spans[1:]) if x[1] > y[0]]
    dol = bytearray(b.src.dol)
    at = b.src.dol_offset(allbin.OFFSET_TABLE, 4 * (allbin.ENTRY_COUNT + 1))
    want = files["main.dol"]
    dol[at:at + 4 * (allbin.ENTRY_COUNT + 1)] = want[at:at + 4 * (allbin.ENTRY_COUNT + 1)]
    if bytes(dol) != want:
        wrong.append("main.dol")
    print(f"{len(entries)} entries and {len(files)} files changed as intended; wrong: {wrong or 'none'}")
    if wrong:
        raise SystemExit(1)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", default=allbin.DEFAULT_ISO, help="disc image to start from")
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("build", "verify"):
        p = sub.add_parser(name)
        p.add_argument("mods", nargs="+", metavar="mod")
        p.add_argument("disc")
    args = ap.parse_args()
    {"build": cmd_build, "verify": cmd_verify}[args.cmd](args)


if __name__ == "__main__":
    main()
