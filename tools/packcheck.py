"""Has a host turn away players whose mods are not the same as its own.

The network carries only numbers, such as an area's or a creature's, and each player's
game looks them up on its own disc. With other mods they mean something else there, or
nothing, so everybody in a world needs the same ones.

A build gets a fingerprint of 32 bits, made from all it changes that matters for online play,
and a number from 1 to 127. The code in tools/modcode/packcheck.cpp sends the number in seven
bits of the messages for joining that are always 0 in the original, so the original's own check
of that byte refuses, both ways, players with the original game. The fingerprint follows at the
end of the message and tells builds apart that have the same number, as two real ones had.

alone.rel doesn't count, as only solo play uses it. Neither do models that are only
replaced: a build with nothing else gets no number and can play with everybody. Compressed
files can come out different with other versions of the tools, so share a build instead of
having everybody make their own.
"""

import hashlib
import os
import struct

import modcode
import rel

SOURCE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "modcode", "packcheck.cpp")
SEND = ("EnterWorld__9CSocketPSFPvPFPvPv_vlPvilPv", "Send105__9CSocketPSFPvPFPvPv_vlPvlUc")
TEXTS, TEXT_SIZE, MISMATCH = "gNetworkErrorTexts", 0x80, 0x3F1 - 1000  # src/shared/system/ErrorTexts.cpp
MESSAGE = b"*This world uses different mods\nor another connection method.\nEveryone needs the same modpack."


def fingerprint(entries, files):
    """(1 to 127, 32 bits that aren't all 0) for changed entries of all.bin {number: contents} and files {path: contents}."""
    h = hashlib.sha256()
    for name, data in sorted((f"{k:05}" if isinstance(k, int) else k, v) for k, v in {**entries, **files}.items()):
        h.update(f"{name} {len(data)}\n".encode())
        h.update(data)
    return int.from_bytes(h.digest(), "big") % 127 + 1, int.from_bytes(h.digest()[:4], "big") or 1


def patch(disc, entries, files, looks):
    """Adds the check to the files of a build. looks: the entries that only replace a model."""
    known = disc.src.fst_files()
    original = lambda k: bytes(disc.src.dol) if k == "main.dol" else disc.src._read(*known[k][1:])  # noqa: E731
    counted = {e: d for e, d in entries.items() if looks.get(e) != d}
    changed = {k: d for k, d in files.items() if not k.endswith("alone.rel") and d != original(k)}
    if not counted and not changed:
        print("online: only looks are changed, so this can play with everybody")
        return None
    number, mark = fingerprint(counted, changed)
    blobs = {"gPackNumber": bytes([number]), "gPackPrint": struct.pack(">I", mark)}
    for module in ("client", "server"):
        path = next(k for k in files if k.endswith(module + ".rel"))
        data, new = modcode.add(files[path], module, modcode.compile_source(SOURCE, module), blobs)
        if module == "client":
            data = modcode.recall(data, module, [(f, a, new[b]) for f in SEND for a, b in (
                ("NetMsgBegin__FUs", "PackMsgBegin"), ("NetMsgWriteU8__FUc", "PackMsgWriteU8"),
                ("NetMsgEnd__Fv", "PackMsgEnd"))])
            _, section, at = modcode.addresses(module)[TEXTS]
            at += rel.Rel(bytes(data)).sections[section][0] + TEXT_SIZE * MISMATCH
            data[at:at + TEXT_SIZE] = MESSAGE.ljust(TEXT_SIZE, b"\0")
        else:
            for a, b in (("PsRead_0103__FPUc", "PackRead103"), ("PsRead_0105__FPUc", "PackRead105")):
                if modcode.repoint(data, module, a, new[b]) != 1:
                    raise SystemExit(f"{a} is in more than one table")
        files[path] = bytes(data)
    print(f"online: only for players with this same build ({mark:08X})")
    return mark
