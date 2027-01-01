"""Marks that each player has for themselves, for the builds of tools/newcreature.py.

A saved flag (`var 1 N`) belongs to the world, so online it is the same for everybody. A mark
belongs to one player in one world: the scripts' Player.participate(N) and isParticipate(N).
The story uses 0 to 4, and tools/modcode/marks.cpp adds 5 to 31. An area's boss has one for
who has beaten it, and conversations can test and set them.
"""

import os

import modcode

SOURCE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "modcode", "marks.cpp")
MODULES = ("alone", "server")
CALLS = (("Builtin12CC18__FiP11ScriptValue", "Host13EA78__Fi", "MarkPlayer"),
         ("Builtin12CC60__FiP11ScriptValue", "Host13EAB4__Fi", "IsPlayerMarked"))


def number(value):
    if not isinstance(value, int) or not 5 <= value <= 31:
        raise SystemExit(f"{value!r} is not a mark of a mod's own (5 to 31)")
    return value


def used(spec):
    """Whether a mod.json has an area's boss or a conversation with marks."""
    if isinstance(spec, dict):
        return "marked" in spec or "mark" in spec or any(map(used, spec.values()))
    return isinstance(spec, list) and any(map(used, spec))


def patch(data, module):
    data, new = modcode.add(data, module, modcode.compile_source(SOURCE, module), {})
    return modcode.recall(data, module, [(a, b, new[c]) for a, b, c in CALLS])
