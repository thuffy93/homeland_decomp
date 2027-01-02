#!/usr/bin/env python3
"""Adds a mascot of our own to the shelf in the bedroom, beside the original 14.

tools/playtest.py and tools/newcreature.py take its mod.json like any other mod:

    {
      "name": "Bean",
      "mascot": {
        "like": "Gant", "model": "model", "stand": "stand.glb", "module": "0x70004000",
        "comment": ["[Bean Mascot]", "A sprout from the garden.", "It is small, but it grows."]
      }
    }

    like     the original mascot whose stats and abilities it has
    model    a folder with a mod.json that replaces that mascot's model (tools/mods.py); the
             skeleton, animations, size and poses are that one's too
    body     instead of model: a file for a skeleton, animations and size of its own, see below
    stand    a .glb that it stands on, beside the shelf; its origin is on the floor, its top
             STAND_HEIGHT above
    module   the first of the module ids for its models; it uses 0x40
    comment  up to three lines for the shelf
    levels   its own growth: {level: [life, pow, power, speed, wisdom]} for level 1, 50 and
             some between; the others follow a smooth line through them. Without weapons
    learns   its own skills: {level: [name or number, ..]}, with the names the game shows,
             or the internal ones (feat_heal) where two are shown alike. It should have
             Call Somone, which all have, at 1
    spell    a skill of its own that isn't the original's (tools/spell.py)

A body's file, which a script of the mod makes with tools/rig.py:

    pack     the file with the model's module and the animations', next to it
    slots    for the game's 16 animations: which of the pack's it is, from 0, or null
    scale    the model's size in the world, and figure, on the shelf and in the dresser
    radius   of the body, and width, for touching others (gCreatureKindInfo); joints, the
             ten points there: joint or 0, mode, x, y, z. 5 is the head's top, where the
             name is, 6 the middle, 7 a hand, 8 and 9 points in front
    mass, length, size   as in gModelInfo; the small mascots have about 4, 2 and 2.2
    hold     where the hands hold things (gItemPoses), each x, y, z, three angles, size:
             with a handle, claws, gloves, shields (in the left hand), fans
    wear     the same for the dresser's 60 accessories
    hits     the frame of the hit in animation 9, for bare hands, claws and gloves, and in
             animation 3, for all other weapons. Both have to work with a weapon in the hand

It is always owned and can be picked for a solo adventure and dressed. The original's
mascots, saves and story stay as they are; but a save with an adventure of the new one's
must not be continued without the mod, nor one in which it is away in somebody's world.
In play over a network the host's game needs the mod too (tools/packcheck.py sees to it).

A creature kind is needed for it, with a row in every table that has one for each kind
or body. All that the original has are used, but the story's companions are only in the
story. So the mascot takes the place of one of them (STORY_KIND) while the story isn't
played: tools/modcode/mascot.cpp exchanges the rows when the models are loaded that stay
in memory, which are different ones for the two. No script of the other modes uses that
companion, nor a townsperson with its body. Play over a network has no story, so in
client.rel and server.rel the rows are written over: patch_online.

The new models are put behind the contents of files that the original loads anyway, as
the disc can't have more files.
"""

import json
import os
import struct

import accessories
import area
import mods
import modcode
import newcreature
import rel
import spell
import tfh

MODULE = "alone"
SOURCE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "modcode", "mascot.cpp")
ONLINE_SOURCE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "modcode", "mascot_online.cpp")
STORY_KIND, STORY_BODY = 29, 20  # Nel
MODULES = 0x40
LINE = 60  # letters
STAND_HEIGHT = 5.6
PLACE = (20.5, STAND_HEIGHT, 3.4)
SHELF = 14796  # the shelf's models, two entries each, in the order of the mascots
SPOT = ">2I3f3f2f2fI"  # FigureSpot of CModeGameFigure.cpp
# The shelf's camera is further away for it and more to the right; the original's labels follow.
CLOSER, RIGHT = 180 / 200, 3.2 * 17.1 * 180 / 200
ACTIONS = 0xE0
SKILLS = 251
# The store for the models that stay loaded takes 16, which the original has, but its array of keys
# has 22 places. LoadIntoHeap compares with the number: (function, offset, instruction, instead).
MORE_MODELS = "LoadIntoHeap__FUlP9SerLoaderi", 0x6C, 0x28060010, 0x28060016
# Calls that go to mascot.cpp: (function, what it calls, what instead).
FIGURE = "15CModeGameFigureF"
CALLS = [
    (f"Step__{FIGURE}v", f"Setup__{FIGURE}v", "MascotSetup"),
    (f"Step__{FIGURE}v", f"Teardown__{FIGURE}v", "MascotTeardown"),
    (f"Step__{FIGURE}v", f"Input__{FIGURE}v", "MascotInput"),
    (f"Step__{FIGURE}v", f"Take__{FIGURE}v", "MascotTake"),
    (f"Step__{FIGURE}v", f"UpdateMarker__{FIGURE}Uc", "MascotMarker"),
    ("FigureDrawLabelsTask", f"DrawLabels__{FIGURE}v", "MascotLabels"),
    (f"DrawLabels__{FIGURE}v", "IsFigureOwned", "MascotOwned"),
    (f"UpdateMarker__{FIGURE}Uc", "IsFigureOwned", "MascotOwned"),
    ("Update__26SModeStateAloneWorldCreateFv", "CreatePlayers__26SModeStateAloneWorldCreateFv", "MascotCreatePlayers"),
    ("CreatePlayers__26SModeStateAloneWorldCreateFv", "CreateAccountPlayerAt", "MascotCreatePlayer"),
    ("ReadAccountPlayer__FP9SaveEntryP9mpsStream", "CreateAccountPlayerWithId", "MascotRestorePlayer"),
    ("ReadSave__FP9mpsStream", "ReadAccountPlayer__FP9SaveEntryP9mpsStream", "MascotRead"),
    ("PsOn_017C", "SetDisguise", "MascotDisguise"),
    ("StartAnim__19AppearanceCCreatureFiii", "PoseOffset__19AppearanceCCreatureCFv", "MascotPoseOffset"),
    ("Builtin130ED0__FiP11ScriptValue", "ModeSlot__Fv", "MascotModeSlot"),
    ("Builtin130F10__FiP11ScriptValue", "SetModeSlot__Fi", "MascotSetModeSlot"),
    ("Builtin1311B8__FiP11ScriptValue", "OpenMenuC__Fv", "MascotOpenAdventure"),
    ("Builtin131310__FiP11ScriptValue", "OpenMenuE__Fv", "MascotOpenNetwork"),
]
# The same for client.rel and server.rel, with mascot_online.cpp.
WORLD_IN = "17CModeStateWorldInFv"
ONLINE_CALLS = {"client": [
    (f"Update__{WORLD_IN}", f"EnterWorld__{WORLD_IN}", "MascotEnterWorld"),
    (f"EnterWorld__{WORLD_IN}", "EnterWorld__9CSocketPSFPvPFPvPv_vlPvilPv", "MascotSendEnter"),
    ("OnWorldEnterReply", "StoreSystemSave", "MascotStoreSave"),
    ("StartAnim__19AppearanceCCreatureFiii", "PoseOffset__19AppearanceCCreatureCFv", "MascotPoseOffset"),
], "server": [
    ("ReadSave__FP9mpsStream", "ReadAccountPlayer__FP9SaveEntryP9mpsStream", "MascotRead"),
]}
# Functions whose address is in tables, and what is there instead.
TABLED = [
    (f"Enter__{FIGURE}v", "MascotEnter"),
    ("Enter__18CModeGameAccessoryFv", "MascotDresserEnter"),
    ("Exit__18CModeGameAccessoryFv", "MascotDresserExit"),
    ("PsOn_017C", "MascotArrives"),
    ("LoadDone__Fv", "MascotScreenFile"),
]


def read(mod_files):
    """The mascot of the mods, as (its spec, its folder, the body of the one it is like), or None."""
    found = [(newcreature.read(mod), mod) for mod in mod_files]
    found = [(spec, mod) for spec, mod in found if "mascot" in spec]
    if not found:
        return None
    if len(found) > 1:
        raise SystemExit("only one mascot can be added so far")
    (spec, mod), = found
    spec = {"name": spec["name"], **spec["mascot"]}
    body = accessories.CHARACTERS.get(spec["like"], (14,))[0]
    if body >= 14:
        raise SystemExit(f"{spec['like']!r} is not one of {', '.join(list(accessories.CHARACTERS)[:14])}")
    lines = spec["comment"]
    if len(lines) > 3 or any(len(x) > LINE or not x.isascii() for x in lines) or not spec["name"].isascii():
        raise SystemExit(f"a mascot's comment has up to 3 lines of {LINE} plain letters")
    return spec, os.path.dirname(os.path.abspath(mod)), body


def own_body(found):
    """What a mascot's body file says, and its pack's modules, or None."""
    spec, folder, _ = found
    if "body" not in spec:
        return None
    path = os.path.join(folder, spec["body"])
    with open(path) as f:
        own = json.load(f)
    with open(os.path.join(os.path.dirname(path), own["pack"]), "rb") as f:
        pack = tfh.split(f.read())
    sizes = {"slots": 16, "joints": 10, "hold": 5, "wear": 60, "hits": 2}
    if any(len(own[k]) != n for k, n in sizes.items()):
        raise SystemExit(f"{path}: there must be " + ", ".join(f"{n} {k}" for k, n in sizes.items()))
    if any(k is not None and not 0 <= k < len(pack) - 1 for k in own["slots"]) or None in own["slots"][:2]:
        raise SystemExit(f"{path}: the pack doesn't have an animation of the slots")
    return own, pack


def growth(levels):
    """The rows of sLevelStats for 50 levels, from those of some of them."""
    known = {int(k): v for k, v in levels.items()}
    at = sorted(known)
    if at[0] != 1 or at[-1] != 50 or any(len(v) != 5 for v in known.values()):
        raise SystemExit("a mascot's levels need 1 and 50, with 5 numbers each")
    columns = []
    for most, y in zip((999, 999, 255, 255, 255), zip(*(known[k] for k in at))):
        if any(b < a for a, b in zip(y, y[1:])) or y[0] < 1 or y[-1] > most:
            raise SystemExit("a mascot's numbers must not fall from level to level, or be too large")
        # A cubic between each two, with slopes that never make it fall (Fritsch and Carlson).
        d = [(b - a) / (q - p) for a, b, p, q in zip(y, y[1:], at, at[1:])]
        m = [d[0], *(2 * a * b / (a + b) if a * b else 0 for a, b in zip(d, d[1:])), d[-1]]
        column = [y[0]]
        for k, (p, q) in enumerate(zip(at, at[1:])):
            for level in range(p + 1, q + 1):
                h, t = q - p, (level - p) / (q - p)
                column.append(round(y[k] * (1 + 2 * t) * (1 - t) ** 2 + h * m[k] * t * (1 - t) ** 2
                                    + y[k + 1] * t * t * (3 - 2 * t) - h * m[k + 1] * t * t * (1 - t)))
        columns.append(column)
    return b"".join(struct.pack(">2h4B", *row, 0) for row in zip(*columns))


def skills(m, learns, own=None):
    """The list of (level, skill) for gTechniqueLearnTable."""
    names = {own.lower(): [spell.NUMBER]} if own else {}
    for table in "gTechniqueNames", "gTechniqueMasks":  # what the code calls them, and what is shown
        for i in range(1, SKILLS):
            # Those called feat_ct_ are shown like the ones they are variants of.
            if table == "gTechniqueNames" or not m.name(i, "gTechniqueNames").startswith("feat_ct_"):
                names.setdefault(m.name(i, table).lower(), []).append(i)
    out = []
    for level, wanted in sorted((int(k), v) for k, v in learns.items()):
        if not 1 <= level <= 50:
            raise SystemExit(f"there is no level {level}")
        for name in wanted:
            found = [name] if isinstance(name, int) else names.get(name.lower(), [])
            if len(found) != 1 or not 0 < found[0] < SKILLS:
                raise SystemExit(f"{len(found)} skills are called {name!r}" + "".join(
                    f"; {i} is {m.name(i, 'gTechniqueNames')}" for i in found))
            out.append((level, found[0]))
    if len({i for _, i in out}) != len(out) or not 0 < len(out) <= 0x2E:
        raise SystemExit("a mascot learns 1 to 46 skills, each once")
    data = b"".join(bytes(x) for x in out) + bytes(2)
    return data + bytes(-len(data) % 4)


def dresser_kinds(found):
    """{creature kind: the one whose poses of accessories it has}."""
    return {STORY_KIND: found[2] + 1} if found else {}


def worn_body(found):
    """For the accessories equipped for their effect: a mascot's body, the one it is like, and its own model's nodes."""
    if not found:
        return None
    own = own_body(found)
    return STORY_BODY, found[2], tfh.parse(own[1][0])["nodes"] if own else None


def dresser_own(found):
    """For the dresser's own code: a mascot with a body of its own, as (kind, its figure's module, places, nodes)."""
    own = own_body(found) if found else None
    if not own:
        return None
    return STORY_KIND, int(found[0]["module"], 16) + 0x20, own[0]["wear"], tfh.parse(own[1][0])["nodes"]


def add_tail(disc, entries, entry, data):
    """Puts data behind a file's contents, and returns where it is."""
    old = entries.get(entry) or disc.entry(entry)
    old += bytes(-len(old) % 32)
    entries[entry] = old + data
    return len(old)


def tagged(m, lists, table, size, action, body):
    """The number of a body's own row for an action."""
    first, count = struct.unpack_from(">ih", m.get(lists, 8 * ACTIONS, 0), 8 * action)
    # Those before the table are new creatures' (newcreature.add_variants).
    return next((k for k in range(max(first, 0), first + count) if m.get(table, size, k)[0] == body), None)


def rows_of(m, spec, own, row, body):
    """What the companion's rows get in the tables a module has: [(table, size of a row, its number, contents)]."""
    kind, rows = body + 1, []
    for table, size, to, like in (
            ("gCreatureAnims", 68, STORY_BODY, body), ("gCreatureKindInfo", 0xD0, STORY_BODY, body),
            ("gItemPoses", 140, STORY_BODY, body), ("gModelInfo", 24, STORY_KIND, kind),
            ("gModelVariants", 1, STORY_KIND, kind), ("sLevelStats", 400, STORY_KIND - 1, kind - 1),
            ("gLevelExp", 200, STORY_KIND - 1, kind - 1)):
        if table in m.symbols:
            rows.append((table, size, to, row if table == "gCreatureAnims" else m.get(table, size, like)))
    for action in range(ACTIONS):
        for lists, table, size in (("gMotionDefRanges", "gMotionDefs", 128), ("gVariantLists", "gVariants", 6)):
            if table not in m.symbols:
                continue
            to, like = (tagged(m, lists, table, size, action, b) for b in (STORY_BODY, body))
            if to is not None and like is not None:
                new = bytearray(bytes([STORY_BODY]) + m.get(table, size, like)[1:])
                if own and table == "gMotionDefs" and action < 2:
                    old, = struct.unpack_from(">h", new, 2)
                    for k in range(3):  # the hit, and two times after it
                        at, = struct.unpack_from(">h", new, 2 + 2 * k)
                        struct.pack_into(">h", new, 2 + 2 * k, at - old + own["hits"][action])
                rows.append((table, size, to, bytes(new)))
            elif to is not None:
                raise SystemExit(f"{table}: the companion has a row of its own for action {action:#x}")
            elif like is not None and table == "gMotionDefs":
                print(f"  action {action:#x} is everyone's, not {spec['like']}'s own")
    if own:
        info = bytearray(next((x[3] for x in rows if x[0] == "gCreatureKindInfo"), bytes(0xD0)))
        struct.pack_into(">2f", info, 0, own["radius"], own["width"])
        for k, point in enumerate(own["joints"]):
            struct.pack_into(">2i3f", info, 8 + 20 * k, *point)
        model = m.get("gModelInfo", 24, kind)[:8] + struct.pack(">4f", *(own[k] for k in ("mass", "length", "scale", "size")))
        hold = b"".join(struct.pack(">7f", *pose) for pose in own["hold"])
        mine = {"gCreatureKindInfo": bytes(info), "gModelInfo": model, "gItemPoses": hold}
        rows = [(*x[:3], mine.get(x[0], x[3])) for x in rows]
        # When a swing is heard: a few frames before it hits.
        if "sSwingDelays" in m.symbols:
            delays = [struct.unpack(">i2h", m.get("sSwingDelays", 8, k)) for k in range(27)]
            at = next(k for k, x in enumerate(delays) if x[0] == STORY_BODY)
            rows.append(("sSwingDelays", 8, at, struct.pack(">i2h", STORY_BODY, *(x - 4 for x in own["hits"]))))
    if "levels" in spec:
        rows = [(*x[:3], growth(spec["levels"]) if x[0] == "sLevelStats" else x[3]) for x in rows]
    return rows


def skills_row(m, spec, kind):
    """The mascot's list of skills for gTechniqueLearnTable: a blob's name or a place in the module, and the blobs."""
    if "learns" in spec:
        return "gMascotLearns", {"gMascotLearns": spec["learns"]}
    learned = next(x for x in rel.Rel(bytes(m.data)).relocs if (x.src_sec, x.src_off) == (
        m.symbols["gTechniqueLearnTable"][0], m.symbols["gTechniqueLearnTable"][1] + 4 * (kind - 1)))
    return (learned.target_sec, learned.addend), {}


def more_models(data, m, module):
    """Lets the store for the models that stay loaded take more."""
    name, at, old, instead = MORE_MODELS
    _, section, start = modcode.addresses(module)[name]
    at += m.sections[section][0] + start
    if struct.unpack_from(">I", data, at)[0] != old:
        raise SystemExit(f"{name} is not as expected")
    struct.pack_into(">I", data, at, instead)


def patch(disc, m, mod_files, entries):
    """Adds the mods' mascot, if there is one, to alone.rel and to the files with models.

    Returns what patch_online needs for the other modules.
    """
    found = read(mod_files)
    if not found:
        return None
    spec, folder, body = found
    kind, first = body + 1, int(spec["module"], 16)

    # The models: those for the world, then the shelf's, the dresser's and the stand.
    own = own_body(found)
    if own:
        own, pack = own
        number = lambda k: struct.unpack(">I", pack[k][:4])[0]  # noqa: E731
        row = (number(0), *(-1 if k is None else number(k + 1) for k in own["slots"]))
    else:
        _, pack, _ = mods.make(disc, os.path.join(folder, spec["model"]))
        if struct.unpack(">I", pack[0][:4])[0] != struct.unpack(">I", disc.members(accessories.CHARACTERS[spec["like"]][1])[0][:4])[0]:
            raise SystemExit(f"{spec['model']} is not a model for {spec['like']}")
        row = struct.unpack(">17i", m.get("gCreatureAnims", 68, body))
    magic = spell.read(spec, folder)
    world, ids = newcreature.renumber(pack + (magic[1] if magic else []), first)
    world, effects = world[:len(pack)], world[len(pack):]
    still = next(x for x in pack if struct.unpack(">I", x[:4])[0] == row[1])
    figure, _ = newcreature.renumber([pack[0], still], first + 0x20)
    stand = tfh.build(area.make_model(disc, os.path.join(folder, spec["stand"]), first + 0x22))
    stand += bytes(-len(stand) % 4)
    if len(world) + len(effects) > 0x20:
        raise SystemExit("too many modules")
    names = [first + k for k in range(MODULES)]
    if any(tfh.is_module(d) and struct.unpack(">I", d[:4])[0] in names for d in entries.values()):
        raise SystemExit("another mod uses the mascot's module ids")
    tails = []
    for entry, modules in ((accessories.CHARACTERS[spec["like"]][1], world), (SHELF + 2 * body, figure + [stand]),
                           (accessories.FIRST_FIGURE + 2 * body, figure)):
        data = mods.join(modules)
        tails.append((entry, add_tail(disc, entries, entry, data), len(data)))
    extra = mods.join(effects) if magic else b""
    extra = tails[0][0], add_tail(disc, entries, tails[0][0], extra), len(extra)

    # What is exchanged.
    if "learns" in spec:
        spec["learns"] = skills(m, spec["learns"], magic and magic[0]["name"])
    row = struct.pack(">17i", *(ids[a] if a != -1 else -1 for a in row))
    rows = rows_of(m, spec, own, row, body)
    if m.get("gCreatureKindTable", 1, STORY_KIND)[0] != STORY_BODY:
        raise SystemExit("the companion has another body")
    relocs = rel.Rel(bytes(m.data)).relocs
    table, mine, pointers = bytearray(), bytearray(), {}
    for name, size, to, data in rows:
        section, at, _ = m.symbols[name]
        at += size * to
        if len(data) != size or any(x.src_sec == section and at <= x.src_off < at + size for x in relocs):
            raise SystemExit(f"{name}: a row can't be exchanged")
        pointers["gMascotRows", len(table)] = section, at
        pointers["gMascotRows", len(table) + 4] = ("gMascotMine", len(mine))
        table += struct.pack(">3I", 0, 0, size)
        mine += data + bytes(-len(data) % 4)
    # Two tables have pointers.
    learned, own_skills = skills_row(m, spec, kind)
    for name, to, value in (("gTechniqueLearnTable", STORY_KIND - 1, learned),
                            ("gCitizenNames", STORY_KIND, "gMascotName")):
        section, at, _ = m.symbols[name]
        pointers["gMascotRows", len(table)] = section, at + 4 * to
        pointers["gMascotRows", len(table) + 4] = ("gMascotMine", len(mine))
        pointers["gMascotMine", len(mine)] = value
        table += struct.pack(">3I", 0, 0, 4)
        mine += bytes(4)

    # The shelf's places.
    size = struct.calcsize(SPOT)
    for i in range(15):
        spot = list(struct.unpack(SPOT, m.get("sFigures", size, i)))
        if i == body:
            scale = own["figure"] if own else spot[9]
        spot[10] = round(320 + (spot[10] - 320) * CLOSER - RIGHT)
        spot[11] = round(240 + (spot[11] - 240) * CLOSER)
        o = m.row("sFigures", size, i)
        m.data[o + 40:o + 48] = struct.pack(">2f", *spot[10:12])  # not the last, a pointer
    label = 320 + PLACE[0] * 17.1 * CLOSER - RIGHT, 240 + (335 - 240) * CLOSER
    spot = struct.pack(SPOT, first + 0x20, first + 0x21, *PLACE, PLACE[0], PLACE[1] + 0.25, PLACE[2], 0, scale,
                       *map(round, label), 0)
    pointers["gMascotSpot", size - 4] = "gMascotComment"
    text = lambda x: x.encode() + b"\0"  # noqa: E731
    local = {name: m.symbols[name][:2] for name in ("sFigures", "sFigureModels")}
    data, new = modcode.add(m.data, MODULE, modcode.compile_source(SOURCE, MODULE), {
        "gMascotKind": struct.pack(">i", STORY_KIND), "gMascotLike": struct.pack(">i", body),
        "gMascotRows": bytes(table), "gMascotRowCount": struct.pack(">i", len(table) // 12), "gMascotMine": bytes(mine),
        "gMascotTails": b"".join(struct.pack(">3I", *t) for t in tails), "gMascotSpot": spot,
        "gMascotEffects": struct.pack(">3I", *extra),
        "gMascotStand": struct.pack(">I", first + 0x22), "gMascotScreen": struct.pack(">2If", first + 0x20, first + 0x21, scale),
        **own_skills, "gMascotName": text(spec["name"]), "gMascotComment": text("\n ".join(spec["comment"])),
        "gMascotWears": struct.pack(">i", bool(own)),
        "gMascotWear": b"".join(struct.pack(">7f", *pose) for pose in (own["wear"] if own else [[0] * 7])),
        "gMascotAway": text("I'm already on an adventure")}, local, pointers)
    calls = list(CALLS)
    if not accessories.read_dresser(mod_files):  # its code knows the mascot
        calls += [(name, "GetPlayerMotionPose__Fii", "MascotPose") for name in
                  ("SetMotionModel__17AppearanceCPlayerFii", "UpdateView__18CModeGameAccessoryFUc")]
    data = modcode.recall(data, MODULE, [(a, b, new[c]) for a, b, c in calls])
    for name, to in TABLED:
        modcode.repoint(data, MODULE, name, new[to])
    more_models(data, m, MODULE)
    if magic:
        data = spell.patch(data, m, magic[0], *(ids[struct.unpack(">I", magic[1][k][:4])[0]] for k in (1, 3)))
    packs = m.symbols["sParams"][:2]
    modcode.redirect(data, packs, 0, new["MascotStoryPack"])
    modcode.redirect(data, packs, 8, new["MascotPack"])
    print(f"mascot: {spec['name']}, {len(rows) + 2} rows exchanged, {sum(t[2] for t in tails)} bytes of models; "
          f"{MODULE}.rel is {len(data) - len(m.data)} bytes longer")
    m.data = data
    return spec, own, row, body, tails[0]


def patch_online(m, module, mod_files, made):
    """Adds the mascot that patch made to client.rel or server.rel."""
    spec, own, row, body, tail = made
    kind, rows = body + 1, rows_of(m, spec, own, row, body)
    if m.get("gCreatureKindTable", 1, STORY_KIND)[0] != STORY_BODY:
        raise SystemExit("the companion has another body")
    relocs = rel.Rel(bytes(m.data)).relocs
    for name, size, to, data in rows:
        section, at, _ = m.symbols[name]
        at += size * to
        if any(x.src_sec == section and at <= x.src_off < at + size for x in relocs):
            raise SystemExit(f"{name}: a row can't be written over")
        m.put(name, size, to, data)
    if "learns" in spec:  # its own one is only in alone.rel
        pairs = [spec["learns"][k:k + 2] for k in range(0, len(spec["learns"]), 2)]
        learns = b"".join(x for x in pairs if x[1] and x[1] != spell.NUMBER) + bytes(2)
        spec = {**spec, "learns": learns + bytes(-len(learns) % 4)}
    learned, blobs = skills_row(m, spec, kind)
    blobs.update({"gMascotKind": struct.pack(">i", STORY_KIND), "gMascotLike": struct.pack(">i", body),
                  "gMascotName": spec["name"].encode() + b"\0"})
    if module == "client":
        blobs.update({"gMascotTail": struct.pack(">3I", *tail), "gMascotWears": struct.pack(">i", bool(own)),
                      "gMascotWear": b"".join(struct.pack(">7f", *pose) for pose in (own["wear"] if own else [[0] * 7]))})
    data, new = modcode.add(m.data, module, modcode.compile_source(ONLINE_SOURCE, module), blobs)
    calls = list(ONLINE_CALLS[module])
    if module == "client" and not accessories.read_dresser(mod_files):  # its code knows the mascot
        calls.append(("SetMotionModel__17AppearanceCPlayerFii", "GetPlayerMotionPose__Fii", "MascotPose"))
    data = modcode.recall(data, module, [(a, b, new[c]) for a, b, c in calls])
    for name, to, value in (("gTechniqueLearnTable", STORY_KIND - 1, learned), ("gCitizenNames", STORY_KIND, "gMascotName")):
        modcode.redirect(data, m.symbols[name][:2], 4 * to, new[value] if isinstance(value, str) else value)
    if module == "client":
        more_models(data, m, module)
        modcode.redirect(data, m.symbols["sParams"][:2], 8, new["MascotPack"])
    print(f"mascot: {len(rows) + 2} rows written in {module}.rel, which is {len(data) - len(m.data)} bytes longer")
    m.data = data
