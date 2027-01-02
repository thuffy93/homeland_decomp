"""The skill of a mascot's own: taking root (tools/modcode/root.cpp), for tools/mascot.py.

mod.json has, under "mascot":

    spell    {"name": up to 20 letters, "about": what the menu says, "cost": pow, "color": its plate's
             in the menu, "pack": a file next to the body's with four modules, "loop": [the part of
             the body's animation in slot 14 after which it repeats, how long that is], "grown": the
             part of the roots' animation after which they draw back in, "power": [least healing,
             more for 255 wisdom, how much it varies]}
    learns   can name it like any other

The pack has the roots, their animation, the light of a healing and its animation. The skill takes
number 1, which the original keeps for one that can't be used, and nobody has. It is only for play
without a network: online the mascot doesn't have it.
"""

import json
import os
import struct

import modcode
import tfh

NUMBER = 1
SOURCE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "modcode", "root.cpp")
KIND_SELF = 2  # the technique class
INFO = 20  # bytes of a row of gTechniqueInfo


def read(spec, folder):
    """(the spell, its modules) of a mascot, or None."""
    spell = spec.get("spell")
    if not spell:
        return None
    if "body" not in spec:
        raise SystemExit("only a mascot with a body of its own can have a spell")
    with open(os.path.join(folder, spec["body"])) as f:
        if json.load(f)["slots"][14] is None:
            raise SystemExit("the body has no animation in slot 14, for the spell")
    with open(os.path.join(folder, spell["pack"]), "rb") as f:
        pack = tfh.split(f.read())
    if len(pack) != 4 or len(spell["name"]) > 20 or not (spell["name"] + spell["about"]).isascii() or not 0 <= spell["cost"] < 256:
        raise SystemExit("a spell needs a pack of 4 modules, a plain name of up to 20 letters and a cost under 256")
    return spell, pack


def patch(data, m, spell, roots, pulse):
    """Adds the code to alone.rel; roots, pulse: the module ids of the two animations. Returns the new .rel."""
    text = lambda x: x.encode() + b"\0"  # noqa: E731
    data, new = modcode.add(data, "alone", modcode.compile_source(SOURCE, "alone"), {
        "gRootsModel": struct.pack(">i", roots), "gRootPulse": struct.pack(">i", pulse),
        "gRootLoop": struct.pack(">2f", *spell["loop"]), "gRootsGrown": struct.pack(">f", spell["grown"]),
        "gRootPower": struct.pack(">3f", *spell["power"]),
        "gSpellName": text(spell["name"]), "gSpellAbout": text(spell["about"])})
    data = modcode.recall(data, "alone", [("Tick__9SCreatureFv", "TickPower__9SCreatureFv", new["RootTick"])])
    modcode.repoint(data, "alone", "PsOn_01C2", new["RootShown"])
    modcode.repoint(data, "alone", "PsOn_01C3", new["RootOver"])
    modcode.redirect(data, m.symbols["__vt__16StateCCPMeditate"][:2], 0x14, new["RootInput"])
    for table, to in (("sFactories", "RootCreate"), ("gTechniqueMasks", "gSpellName"), ("gTechniqueDescriptions", "gSpellAbout")):
        modcode.redirect(data, m.symbols[table][:2], 4 * NUMBER, new[to])
    info = struct.pack(">4I", spell["cost"] << 16, 0, 0xFFFF & int(spell["color"][:4], 16), int(spell["color"][4:], 16) << 24 | 0xFF0000)
    at = m.row("gTechniqueInfo", INFO, NUMBER)
    data[at:at + INFO] = info + struct.pack(">I", KIND_SELF)
    return data
