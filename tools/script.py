#!/usr/bin/env python3
"""Turns Homeland's event scripts into text and back, and checks them for mistakes.

    tools/script.py [--iso ISO] dis ENTRY [OUT.txt]     an all.bin entry, as text
    tools/script.py [--iso ISO] asm IN.txt OUT.cndy     checks the text, then writes a script
    tools/script.py [--iso ISO] check IN.txt...         only checks
    tools/script.py [--iso ISO] test                    every script of the disc, there and back

The game answers most script mistakes with an endless loop and no message, so asm
refuses a script with an error (see Checker). The text has one item per line; a line
that starts with ';' is a comment:

    class NAME : PARENT FLAGS MBASE     then its slots, methods and code
      slot NAME
      static NAME/ARGC LABEL            called on the class
      method NAME/ARGC LABEL            called on an object
    LABEL:
        OPERATION OPERANDS

A value is a number (7), a float (0.5f), a text ("..", written as cndy.py does) or nil.
".."#1 is the second copy of a text, ".."+7 the text from its 7th byte on.
`arg N` and `local N` push an argument and a local variable; `reserve N`, a method's
first operation, makes the locals. (ScriptThread11A5D0.cpp has the names OpLoadArg and
OpLoadLocal the wrong way round.) Names are the script's own or its global script's.
`name`, `order` and `string` lines keep the original's layout. They can be left out.

There are two global scripts, the solo story's and the other modes'. A text says which
one it uses on its first line, `script 14753` or `script 14754`.
"""

import argparse
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import cndy  # noqa: E402
import tfh  # noqa: E402
from cndy import FMT, INLINE_ARRAY, LOCAL, NIL  # noqa: E402

GLOBALS = 14753, 14754
OPS = ("nop push dup over swap reserve setlocal local setarg arg arg_at argc setslot slot self setvar var setelem "
       "elem fillslot filllocal fillarg drop add sub mul div neg gt lt ge le eq ne and or not jump jumpt jumpf call "
       "calllocal callstatic callobj callobj_under builtin print return return_empty end end_empty message1 message2 "
       "message3 text_clear text_add text_name text_initial text_player text_push push0 push1 push8").split()
assert len(OPS) == len(FMT)
NUMBER = {n: i for i, n in enumerate(OPS)}
JUMPS = {NUMBER["jump"], NUMBER["jumpt"], NUMBER["jumpf"]}
NAMED = {NUMBER["call"], NUMBER["callobj"], NUMBER["callobj_under"]}  # calllocal has a method's number
STATIC, BUILTIN = NUMBER["callstatic"], NUMBER["builtin"]
RETURNS = {NUMBER["return"], NUMBER["return_empty"], NUMBER["end"], NUMBER["end_empty"]}
# What each operation takes from the stack and leaves on it; the others are in effect().
EFFECT = {"nop": (0, 0), "push": (0, 1), "dup": (1, 2), "over": (2, 3), "swap": (2, 2), "setelem": (3, 0),
          "elem": (2, 1), "neg": (1, 1), "not": (1, 1), "arg_at": (1, 1), "jump": (0, 0), "message1": (2, 0),
          "message2": (3, 0), "message3": (4, 0), "return_empty": (0, 0), "end_empty": (0, 0)}
EFFECT.update({n: (0, 1) for n in "local arg argc slot self var text_push push0 push1 push8".split()})
EFFECT.update({n: (1, 0) for n in "setlocal setarg setslot setvar drop jumpt jumpf return end text_add".split()})
EFFECT.update({n: (2, 1) for n in "add sub mul div gt lt ge le eq ne and or".split()})
EFFECT.update({n: (0, 0) for n in "fillslot filllocal fillarg text_clear text_name text_initial text_player".split()})
TEXT_BUFFER = 256
ANY = 0xFFFFFFFF  # the argument count of a method that takes any number
PLAIN = re.compile(r"[A-Za-z_]\w*\Z", re.A)
WORD = re.compile(r'"(?:[^"\\]|\\.)*"(?:#\d+)?(?:\+\d+)?|\S+')
TEXT = re.compile(r'("(?:[^"\\]|\\.)*")(?:#(\d+))?(?:\+(\d+))?\Z')


class ScriptError(Exception):
    pass


def quote(s):
    return json.dumps(s, ensure_ascii=False)


def at_name(blob, o):
    return blob[o:blob.index(b"\0", o)]


def signed(v):
    return v - (1 << 32) if v >> 31 else v


class World:
    """The global script that a script is loaded beside: its names and classes."""

    def __init__(self, entry, data):
        self.entry = entry
        s = self.script = cndy.Cndy(data)
        self.names = {at_name(s.sym_blob, o).decode("cp932"): o for o in s.sym_offset}
        self.by_offset = {o: n for n, o in self.names.items()}
        self.classes = [Class(self.by_offset[c["name"]], self.by_offset.get(c["parent"]),
                              {(self.by_offset[n], a) for n, a, _ in c["B"]},
                              {(self.by_offset[n], a) for n, a, _ in c["M"]}) for c in s.chunks]


class Class:
    def __init__(self, name, parent, statics, methods):
        self.name, self.parent, self.statics, self.methods = name, parent, statics, methods


def worlds(disc):
    return [World(e, disc.entry(e)) for e in GLOBALS]


def world_of(script, all_worlds):
    """The world whose names a script's name numbers are. None for a global script."""
    if script.base == 0:
        return None
    used = {c["parent"] for c in script.chunks} | {n for c in script.chunks for n in c["A"]}
    for c in script.chunks:
        used |= {c["name"]} | {n for n, _, _ in c["B"] + c["M"]}
        for _, op, ops in script.walk(c):
            if op in NAMED:
                used.add(ops[0][2])
            elif op == STATIC:
                used.add(ops[1][2])
    used = {n for n in used if n < LOCAL}
    found = [w for w in all_worlds if used <= set(w.by_offset)]
    if len(found) != 1:
        raise ScriptError("can't tell which global script this one belongs to")
    return found[0]


# --- to text ---------------------------------------------------------------

def to_text(script, all_worlds, entry=None):
    s, world = script, world_of(script, all_worlds)
    base = 0 if world is None else LOCAL
    own = {o: at_name(s.sym_blob, o).decode("cp932") for o in s.sym_offset}
    before = [] if world is None else [c.name for c in world.classes]

    def name(v):
        if v == NIL:
            return "-"
        if base <= v and v - base in own:
            n = own[v - base]
        else:
            n = world.by_offset[v]
            if n in own.values():
                raise ScriptError(f"the name {n} is both the script's and the global's")
        return n if PLAIN.match(n) else quote(n)

    classes = before + [name(c["name"]) for c in s.chunks]
    texts = []
    at = 0
    last = max((o for _, o in s.string_sites()), default=-1)
    while at <= last or any(s.str_blob[at:]):  # what follows is padding
        texts.append(at)
        at = s.str_blob.index(b"\0", at) + 1
    plain = [cndy.decode(s.cstr(o)) for o in texts]
    where = {o: i for i, o in enumerate(texts)}

    def value(v):
        o = s.str_target(v)
        if o is not None:
            start = max(t for t in texts if t <= o)  # a patched disc has texts inside others
            i = where[start]
            copy = plain[:i].count(plain[i])
            return quote(plain[i]) + (f"#{copy}" if copy else "") + (f"+{o - start}" if o != start else "")
        if v == NIL:
            return "nil"
        if v & 3 == 1:
            return str(signed(v) >> 2)
        if v & 3 == 2:
            return repr(struct.unpack(">f", struct.pack(">I", v & ~3))[0]) + "f"
        return f"raw:{v:#x}"

    out = [f"script {world.entry if world else 'global'}"]
    out += [f"name {name(base + o)}" for o in sorted(own)]
    order = [own[o] for o in s.sym_offset]
    if order != sorted((own[o] for o in sorted(own)), key=lambda n: cndy.symhash(n.encode("cp932"))):
        out.append("order " + " ".join(name(base + o) for o in s.sym_offset))
    seen = list(dict.fromkeys(o for _, o in s.string_sites()))
    if seen != texts or len(set(plain)) != len(plain):
        out += ["string " + quote(t) for t in plain]
    for c in s.chunks:
        out += ["", f"class {name(c['name'])} : {name(c['parent'])} {c['f0c']} {c['mbase']}"]
        out += ["  slot " + name(n) for n in c["A"]]
        labels = {}
        for kind, table in (("static", c["B"]), ("method", c["M"])):
            for n, argc, o in table:
                labels[o] = f"L{o:x}"
                out.append(f"  {kind} {name(n)}/{argc} L{o:x}")
        code = list(s.walk(c))
        goal = lambda ops: ops[0][0] - c["code"] + 4 + signed(ops[0][2])  # noqa: E731
        labels.update((goal(ops), f"L{goal(ops):x}") for _, op, ops in code if op in JUMPS)
        for at, op, ops in code:
            if at in labels:
                out.append(labels.pop(at) + ":")
            v = [x for _, _, x in ops]
            if op in JUMPS:
                v = [f"L{goal(ops):x}"]
            elif op in NAMED:
                v[0] = name(v[0])
            elif op == STATIC:
                n = classes[v[0]] if v[0] < len(classes) else None
                v[:2] = [n if classes.count(n) == 1 else v[0], name(v[1])]
            elif op == 1:
                v = [value(v[0])]
            elif op in INLINE_ARRAY:
                v = [v[0]] + [value(x) for x in v[2:]]
            out.append("    " + " ".join(map(str, [OPS[op]] + v)))
        if c["code_size"] in labels:
            out.append(labels.pop(c["code_size"]) + ":")
        if labels:
            raise ScriptError("a jump or method goes into the middle of an operation")
    return "\n".join(out) + "\n"


# --- from text ---------------------------------------------------------------

def assemble(text, all_worlds):
    names, order, strings, classes = [], [], [], []
    world, base, current = None, LOCAL, None
    start = False
    for number, line in enumerate(text.split("\n"), 1):
        words = WORD.findall(line)
        if not words or words[0][0] == ";":
            continue
        head, rest = words[0], words[1:]
        try:
            if head == "script":
                start = True
                if rest == ["global"]:
                    base = 0
                else:
                    world = {w.entry: w for w in all_worlds}[int(rest[0])]
            elif not start:
                raise ScriptError("the first line must say which global script this one uses")
            elif head == "name":
                names.append(unquote(rest[0]))
            elif head == "order":
                order = [unquote(n) for n in rest]
            elif head == "string":
                strings.append(json.loads(rest[0]))
            elif head == "class":
                n, colon, parent, flags, mbase = rest
                if colon != ":":
                    raise ScriptError("expected class NAME : PARENT FLAGS MBASE")
                current = {"name": unquote(n), "parent": unquote(parent), "flags": int(flags), "mbase": int(mbase),
                           "slot": [], "static": [], "method": [], "code": [], "labels": {}, "line": number}
                classes.append(current)
            elif current is None:
                raise ScriptError("not inside a class")
            elif head == "slot":
                # "slot" is also an operation, whose operand is a number.
                if rest[0].isdigit():
                    current["code"].append((number, NUMBER["slot"], rest))
                else:
                    current["slot"].append(unquote(rest[0]))
            elif head in ("static", "method"):
                n, _, argc = rest[0].rpartition("/")
                current[head].append((unquote(n), int(argc), rest[1]))
            elif head.endswith(":") and not rest:
                if head[:-1] in current["labels"]:
                    raise ScriptError(f"the label {head[:-1]} is there twice")
                current["labels"][head[:-1]] = len(current["code"])
            elif head in NUMBER:
                current["code"].append((number, NUMBER[head], rest))
            else:
                raise ScriptError(f"no operation is called {head}")
        except (ValueError, KeyError, IndexError) as e:
            raise ScriptError(f"line {number}: can't read {line.strip()!r}") from e
        except ScriptError as e:
            raise ScriptError(f"line {number}: {e}") from None

    # A new name goes after those of the same hash.
    known = set(names)
    theirs = world.names if world else {}

    def name(n):
        if n == "-":
            return NIL
        if n not in known:
            if n in theirs:
                return theirs[n]
            raise ScriptError(f"no name {n}; a new one needs a line `name {n}`")
        return base + offsets[n]

    if len(known) != len(names) or not set(order) <= known:
        raise ScriptError("the names and their order don't agree")
    offsets, blob = {}, bytearray()
    for n in names:
        offsets[n] = len(blob)
        blob += n.encode("cp932") + b"\0"
    blob += bytes(-len(blob) % 4)
    key = lambda n: cndy.symhash(n.encode("cp932"))  # noqa: E731
    order = sorted(order + [n for n in names if n not in set(order)], key=key)

    numbers = [c.name for c in world.classes] if world else []
    numbers += [c["name"] for c in classes]
    texts = [(t, strings[:i].count(t)) for i, t in enumerate(strings)]
    text_at = {t: None for t in texts}
    used = set()

    def value(w):
        if w[0] == '"':
            m = TEXT.match(w)
            t = json.loads(m[1]), int(m[2] or 0)
            text_at.setdefault(t, None)
            t += (int(m[3] or 0),)
            used.add(t)
            return t
        if w == "nil":
            return NIL
        if w.startswith("raw:"):
            return int(w[4:], 16)
        if w.endswith("f"):
            return struct.unpack(">I", struct.pack(">f", float(w[:-1])))[0] & ~3 | 2
        if not -(1 << 29) <= int(w) < 1 << 29:
            raise ScriptError(f"{w} is too big")
        return (int(w) << 2 | 1) & 0xFFFFFFFF

    # The operands, then the sizes, then the bytes.
    for c in classes:
        ops = []
        for number, op, words in c["code"]:
            words = [w for w in words]
            try:
                if op in JUMPS:
                    v = [words[0]]
                elif op == 1:
                    v = [value(words[0])]
                elif op in INLINE_ARRAY:
                    v = [int(words[0]), len(words) - 1] + [value(w) for w in words[1:]]
                elif op in NAMED:
                    v = [name(unquote(words[0])), int(words[1])]
                elif op == STATIC:
                    if words[0].isdigit():
                        k = int(words[0])
                    elif numbers.count(unquote(words[0])) == 1:
                        k = numbers.index(unquote(words[0]))
                    else:
                        raise ScriptError(f"no class, or more than one, is called {words[0]}")
                    v = [k, name(unquote(words[1])), int(words[2])]
                else:
                    v = [int(w) for w in words]
                if op not in INLINE_ARRAY and len(words) != len(FMT[op]):
                    raise ScriptError(f"{OPS[op]} takes {len(FMT[op])} operands")
            except (ValueError, IndexError) as e:
                raise ScriptError(f"line {number}: bad operands for {OPS[op]}") from e
            except ScriptError as e:
                raise ScriptError(f"line {number}: {e}") from None
            ops.append((number, op, v))
        c["ops"] = ops
    strs = bytearray()
    for t in text_at:
        text_at[t] = len(strs)
        strs += cndy.encode(t[0]) + b"\0"
    strs += bytes(-len(strs) % 4)

    chunks = []
    for c in classes:
        starts, at = [], 0
        for _, op, v in c["ops"]:
            starts.append(at)
            at += 1 + sum(cndy.SIZE[f] for f in FMT[op]) + (1 + 4 * (len(v) - 2) if op in INLINE_ARRAY else 0)
        starts.append(at)
        labels = {n: starts[i] for n, i in c["labels"].items()}
        code = bytearray()
        for i, (number, op, v) in enumerate(c["ops"]):
            try:
                code.append(op)
                if op in JUMPS:
                    v = [(labels[v[0]] - starts[i] - 5) & 0xFFFFFFFF]
                v = [(base + text_at[x[:2]] + x[2]) << 2 | 3 if isinstance(x, tuple) else x for x in v]
                fmt = FMT[op] + ("b" + "v" * (len(v) - 2) if op in INLINE_ARRAY else "")
                for f, x in zip(fmt, v):
                    code += x.to_bytes(cndy.SIZE[f], "big")
            except KeyError:
                raise ScriptError(f"line {number}: no label {v[0]} in this class") from None
            except OverflowError:
                raise ScriptError(f"line {number}: an operand is out of range") from None
        code += bytes(-len(code) % 4)
        try:
            table = lambda kind: struct.pack(">I", len(c[kind])) + b"".join(  # noqa: E731
                struct.pack(">3I", name(n), argc, labels[at]) for n, argc, at in c[kind])
            chunk = struct.pack(f">{4 + len(c['slot'])}I", name(c["name"]), name(c["parent"]), c["flags"],
                                len(c["slot"]), *map(name, c["slot"]))
            chunk += table("static") + struct.pack(">I", c["mbase"]) + table("method")
        except KeyError as e:
            raise ScriptError(f"class {c['name']}: no label {e}") from None
        chunk += struct.pack(">I", len(code)) + code
        if len(chunk) > 0xFFFF:
            raise ScriptError(f"class {c['name']} is too long")
        chunks.append(chunk)
    if len(chunks) > 0xC0:
        raise ScriptError("too many classes")
    hashes = bytes(map(key, order))
    data = (b"CNDY" + struct.pack(">II", len(names), len(blob)) + blob + hashes + bytes(-len(hashes) % 4)
            + struct.pack(f">{len(order)}I", *(offsets[n] for n in order))
            + struct.pack(">II", len(used), len(strs)) + strs
            + struct.pack(f">{len(chunks) + 1}I", len(chunks), *map(len, chunks)) + b"".join(chunks))
    if len(data) > (cndy.LARGEST_LOCAL if base else cndy.GLOBAL_BUFFER):
        raise ScriptError("the script is longer than the game has room for")
    return data


def unquote(w):
    return json.loads(w) if w[0] == '"' else w


# --- the checks ----------------------------------------------------------------

def builtins():
    """How many arguments each builtin takes; -1 for any number."""
    with open(os.path.join(HERE, "..", "src", "shared", "script", "ScriptBuiltinTable.inc")) as f:
        return [int(n) for n in re.findall(r"\{\s*-?\w+\s*,\s*(-?\d+)\s*\}", f.read())]


class Checker:
    """Finds what would stop the game or go wrong without a sign:

    a stack that runs empty or has a different height on two ways to the same place, code
    that runs past its method, locals and arguments a method doesn't have, methods and
    builtins that don't exist with that many arguments, and texts too long for the buffer
    or without the mark that a balloon waits at.
    """

    def __init__(self, script, all_worlds):
        self.s = script
        world = world_of(script, all_worlds)
        base = 0 if world is None else LOCAL
        names = dict(world.by_offset) if world else {}
        names.update((base + o, at_name(script.sym_blob, o).decode("cp932")) for o in script.sym_offset)
        self.names = names
        mine = [Class(names[c["name"]], names.get(c["parent"]), {(names[n], a) for n, a, _ in c["B"]},
                      {(names[n], a) for n, a, _ in c["M"]}) for c in script.chunks]
        self.classes = (world.classes if world else []) + mine
        self.first = len(self.classes) - len(mine)
        self.methods = {m for c in self.classes for m in c.methods}
        self.by_name = {}
        for c in self.classes:
            self.by_name.setdefault(c.name, []).append(c)
        self.builtins = builtins()
        self.found = []

    def has(self, name, argc, table):
        return (name, argc) in table or (name, ANY) in table or argc == 0xFF and any(n == name for n, _ in table)

    def statics(self, c):
        """The statics of a class and those it inherits."""
        out, todo, done = set(), [c], set()
        while todo:
            c = todo.pop()
            out |= c.statics
            if c.parent and c.parent not in done:
                done.add(c.parent)
                todo += self.by_name.get(c.parent, [])
        return out

    def run(self):
        for i, c in enumerate(self.s.chunks):
            self.code = {}
            code = list(self.s.walk(c))
            for k, (at, op, ops) in enumerate(code):
                self.code[at] = op, ops, code[k + 1][0] if k + 1 < len(code) else None
            for n, argc, o in c["B"] + c["M"]:
                self.where = f"{self.classes[self.first + i].name}.{self.names[n]}/{argc}"
                self.method(c, argc, o)
        return self.found

    def bad(self, at, what):
        message = f"{self.where} at {at:#x}: {what}"
        if message not in self.found:
            self.found.append(message)

    def effect(self, op, v):
        n = OPS[op]
        if n in EFFECT:
            return EFFECT[n]
        if n == "reserve":
            return 0, v[0]
        if n == "print":
            return v[0], 0
        argc = v[-1] if v[-1] < 0x80 else None
        if argc is None:
            return int(n in ("callobj", "callobj_under")), 1  # it gets a copy of the method's own arguments
        return argc + (n in ("callobj", "callobj_under")), 1

    def method(self, c, argc, start):
        if start not in self.code:
            return self.bad(start, "there is no code")
        op, ops, _ = self.code[start]
        room = ops[0][2] if OPS[op] == "reserve" else 0
        # On each way through: the stack's height, and the text so far.
        seen, todo = {start: 0}, [start]
        texts = {start: (0, None)}
        while todo:
            at = todo.pop()
            op, ops, after = self.code[at]
            v, n = [x for _, _, x in ops], OPS[op]
            takes, gives = self.effect(op, v)
            if seen[at] - (0 if at == start else room) < takes:
                self.bad(at, f"{n} finds too little on the stack")
                return
            self.operands(at, op, v, argc, room)
            size, last = texts[at]
            if n == "text_clear":
                size, last = 0, None
            elif n == "text_add":
                size += len(last or b"") if last is not None else 0
                if size >= TEXT_BUFFER:
                    self.bad(at, f"the text is longer than {TEXT_BUFFER - 1} bytes")
                last = None
            elif n == "push":
                o = self.s.str_target(v[0])
                last = self.s.cstr(o) if o is not None else None
            else:
                last = None
            if op in RETURNS:
                continue
            ways = [after]
            if op in JUMPS:
                goal = ops[0][0] - c["code"] + 4 + signed(ops[0][2])
                ways = [goal] if n == "jump" else [after, goal]
            for w in ways:
                if w not in self.code:
                    self.bad(at, "the code runs out")
                    return
                high = seen[at] - takes + gives
                if w not in seen:
                    seen[w], texts[w] = high, (size, last)
                    todo.append(w)
                elif seen[w] != high:
                    self.bad(w, "the stack's height depends on the way here")
                    return

    def operands(self, at, op, v, argc, room):
        n = OPS[op]
        if n in ("local", "setlocal") and v[0] >= room:
            self.bad(at, f"{n} {v[0]}, but the method has {room} locals")
        elif n in ("arg", "setarg") and argc != ANY and v[0] >= argc:
            self.bad(at, f"{n} {v[0]}, but the method has {argc} arguments")
        elif op in NAMED and not self.has(self.names[v[0]], v[1], self.methods):
            self.bad(at, f"no class has a method {self.names[v[0]]}/{v[1]}")
        elif op == STATIC:
            if v[0] >= len(self.classes):
                self.bad(at, f"there is no class {v[0]}")
            elif not self.has(self.names[v[1]], v[2], self.statics(self.classes[v[0]])):
                self.bad(at, f"{self.classes[v[0]].name} has no static {self.names[v[1]]}/{v[2]}")
        elif op == BUILTIN:
            if v[0] >= len(self.builtins):
                self.bad(at, f"there is no builtin {v[0]}")
            elif self.builtins[v[0]] not in (-1, v[1]):
                self.bad(at, f"builtin {v[0]} takes {self.builtins[v[0]]} arguments, not {v[1]}")


def check(data, all_worlds):
    return Checker(cndy.Cndy(data), all_worlds).run()


def build(text, all_worlds, known=()):
    """Assembles a text and checks it; errors in `known` were in the original already."""
    data = assemble(text, all_worlds)
    strip = lambda m: re.sub(r" at 0x\w+", "", m)  # noqa: E731
    bad = [m for m in check(data, all_worlds) if strip(m) not in {strip(k) for k in known}]
    if bad:
        raise ScriptError("\n".join(bad))
    return data


def test(disc, all_worlds):
    count, wrong, found = 0, [], []
    for i in range(len(disc.offsets) - 1):
        if disc.src.entry(disc.offsets[i], 4) != b"CNDY":
            continue
        count += 1
        data = disc.entry(i)
        try:
            s = cndy.Cndy(data)
            if assemble(to_text(s, all_worlds), all_worlds) != data:
                wrong.append(f"{i}: differs")
            found += [f"{i}: {m}" for m in Checker(s, all_worlds).run()]
        except (ScriptError, ValueError, KeyError) as e:
            wrong.append(f"{i}: {type(e).__name__} {e}")
    print("\n".join(wrong[:20] + found[:40]))
    print(f"{count} scripts, {len(wrong)} not the same after a round trip, {len(found)} remarks by the checker")
    return not wrong


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", default=os.path.join(HERE, "..", "orig", "GHEE91", "homeland.iso"))
    ap.add_argument("command", choices=("dis", "asm", "check", "test"))
    ap.add_argument("files", nargs="*")
    args = ap.parse_args()
    disc = tfh.Disc(args.iso)
    all_worlds = worlds(disc)
    if args.command == "test":
        sys.exit(not test(disc, all_worlds))
    try:
        if args.command == "dis":
            text = to_text(cndy.Cndy(disc.entry(int(args.files[0]))), all_worlds)
            with open(args.files[1], "w") if len(args.files) > 1 else sys.stdout as f:
                f.write(text)
        else:
            for path in args.files[:1] if args.command == "asm" else args.files:
                with open(path) as f:
                    data = build(f.read(), all_worlds)
                print(f"{path}: no mistakes found, {len(data)} bytes")
            if args.command == "asm":
                with open(args.files[1], "wb") as f:
                    f.write(data)
    except ScriptError as e:
        raise SystemExit(str(e))


if __name__ == "__main__":
    main()
