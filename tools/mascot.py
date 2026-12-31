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

    like     the original mascot whose skeleton, animations, poses, stats and abilities it has
    model    a folder with a mod.json that replaces that mascot's model (tools/mods.py)
    stand    a .glb that it stands on, beside the shelf; its origin is on the floor, its top
             STAND_HEIGHT above
    module   the first of the module ids for its models; it uses 0x40
    comment  up to three lines for the shelf

It is always owned and can be picked for a solo adventure and dressed. The original's
mascots, saves and story stay as they are; but a save with an adventure of the new one's
must not be continued without the mod. It is only for alone.rel, which has all play
without a network: over a network the picked mascot is the one it is like.

A creature kind is needed for it, with a row in every table that has one for each kind
or body. All that the original has are used, but the story's companions are only in the
story. So the mascot takes the place of one of them (STORY_KIND) while the story isn't
played: tools/modcode/mascot.cpp exchanges the rows when the models are loaded that stay
in memory, which are different ones for the two. No script of the other modes uses that
companion, nor a townsperson with its body.

The new models are put behind the contents of files that the original loads anyway, as
the disc can't have more files.
"""

import os
import struct

import accessories
import area
import mods
import modcode
import newcreature
import rel
import tfh

MODULE = "alone"
SOURCE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "modcode", "mascot.cpp")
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
    ("PsOn_017C", "SetDisguise", "MascotDisguise"),
    ("StartAnim__19AppearanceCCreatureFiii", "PoseOffset__19AppearanceCCreatureCFv", "MascotPoseOffset"),
    ("Builtin130ED0__FiP11ScriptValue", "ModeSlot__Fv", "MascotModeSlot"),
    ("Builtin130F10__FiP11ScriptValue", "SetModeSlot__Fi", "MascotSetModeSlot"),
    ("Builtin1311B8__FiP11ScriptValue", "OpenMenuC__Fv", "MascotOpenAdventure"),
    ("Builtin131310__FiP11ScriptValue", "OpenMenuE__Fv", "MascotOpenNetwork"),
]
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


def dresser_kinds(found):
    """{creature kind: the one whose poses of accessories it has}."""
    return {STORY_KIND: found[2] + 1} if found else {}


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


def patch(disc, m, mod_files, entries):
    """Adds the mods' mascot, if there is one, to alone.rel and to the files with models."""
    found = read(mod_files)
    if not found:
        return
    spec, folder, body = found
    kind, first = body + 1, int(spec["module"], 16)

    # The models: those for the world, then the shelf's, the dresser's and the stand.
    _, pack, _ = mods.make(disc, os.path.join(folder, spec["model"]))
    if struct.unpack(">I", pack[0][:4])[0] != struct.unpack(">I", disc.members(accessories.CHARACTERS[spec["like"]][1])[0][:4])[0]:
        raise SystemExit(f"{spec['model']} is not a model for {spec['like']}")
    world, ids = newcreature.renumber(pack, first)
    row = struct.unpack(">17i", m.get("gCreatureAnims", 68, body))
    still = next(x for x in pack if struct.unpack(">I", x[:4])[0] == row[1])
    figure, _ = newcreature.renumber([pack[0], still], first + 0x20)
    stand = tfh.build(area.make_model(disc, os.path.join(folder, spec["stand"]), first + 0x22))
    stand += bytes(-len(stand) % 4)
    if len(world) > 0x20:
        raise SystemExit("too many modules")
    names = [first + k for k in range(MODULES)]
    if any(tfh.is_module(d) and struct.unpack(">I", d[:4])[0] in names for d in entries.values()):
        raise SystemExit("another mod uses the mascot's module ids")
    tails = []
    for entry, modules in ((accessories.CHARACTERS[spec["like"]][1], world), (SHELF + 2 * body, figure + [stand]),
                           (accessories.FIRST_FIGURE + 2 * body, figure)):
        data = mods.join(modules)
        tails.append((entry, add_tail(disc, entries, entry, data), len(data)))

    # What is exchanged: (table, size of a row, the companion's row, the new contents).
    copy = lambda table, size, to, like: (table, size, to, m.get(table, size, like))  # noqa: E731
    rows = [("gCreatureAnims", 68, STORY_BODY, struct.pack(">17i", *(ids[a] if a != -1 else -1 for a in row))),
            copy("gCreatureKindInfo", 0xD0, STORY_BODY, body), copy("gItemPoses", 140, STORY_BODY, body),
            copy("gModelInfo", 24, STORY_KIND, kind), copy("gModelVariants", 1, STORY_KIND, kind),
            copy("sLevelStats", 400, STORY_KIND - 1, kind - 1), copy("gLevelExp", 200, STORY_KIND - 1, kind - 1)]
    for action in range(ACTIONS):
        for lists, table, size in (("gMotionDefRanges", "gMotionDefs", 128), ("gVariantLists", "gVariants", 6)):
            to, like = (tagged(m, lists, table, size, action, b) for b in (STORY_BODY, body))
            if to is not None and like is not None:
                rows.append((table, size, to, bytes([STORY_BODY]) + m.get(table, size, like)[1:]))
            elif to is not None:
                raise SystemExit(f"{table}: the companion has a row of its own for action {action:#x}")
            elif like is not None and table == "gMotionDefs":
                print(f"  action {action:#x} is everyone's, not {spec['like']}'s own")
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
    learned = next(x for x in relocs if (x.src_sec, x.src_off) == (
        m.symbols["gTechniqueLearnTable"][0], m.symbols["gTechniqueLearnTable"][1] + 4 * (kind - 1)))
    for name, to, value in (("gTechniqueLearnTable", STORY_KIND - 1, (learned.target_sec, learned.addend)),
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
            scale = spot[9]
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
        "gMascotStand": struct.pack(">I", first + 0x22), "gMascotScreen": struct.pack(">2If", first + 0x20, first + 0x21, scale),
        "gMascotName": text(spec["name"]), "gMascotComment": text("\n ".join(spec["comment"])),
        "gMascotAway": text("I'm already on an adventure")}, local, pointers)
    calls = list(CALLS)
    if not accessories.read_dresser(mod_files):  # its code knows the mascot
        calls.append(("SetMotionModel__17AppearanceCPlayerFii", "GetPlayerMotionPose__Fii", "MascotPose"))
    data = modcode.recall(data, MODULE, [(a, b, new[c]) for a, b, c in calls])
    for name, to in TABLED:
        modcode.repoint(data, MODULE, name, new[to])
    name, at, old, instead = MORE_MODELS
    _, section, start = modcode.addresses(MODULE)[name]
    at += m.sections[section][0] + start
    if struct.unpack_from(">I", data, at)[0] != old:
        raise SystemExit(f"{name} is not as expected")
    struct.pack_into(">I", data, at, instead)
    packs = m.symbols["sParams"][:2]
    modcode.redirect(data, packs, 0, new["MascotStoryPack"])
    modcode.redirect(data, packs, 8, new["MascotPack"])
    print(f"mascot: {spec['name']}, {len(rows) + 2} rows exchanged, {sum(t[2] for t in tails)} bytes of models; "
          f"{MODULE}.rel is {len(data) - len(m.data)} bytes longer")
    m.data = data
