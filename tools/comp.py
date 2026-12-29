#!/usr/bin/env python3
"""Compress and decompress Homeland "COMP" files (custom LZSS used inside all.bin).

Format (see docs/disc_layout.md):
    0x0  "COMP"
    0x4  u32 BE decompressed size
    0x8  bitstream, read LSB-first
         flag 0 -> literal: next 8 bits
         flag 1 -> 4-bit length (+3); length 18 ends the stream,
                   otherwise a 13-bit back-distance into an 8 KiB window
                   (positions before the start of output read as zero)

Usage: tools/comp.py IN [OUT]       decompress
       tools/comp.py -c IN OUT      compress
"""

import struct
import sys


def decompress(data: bytes) -> bytes:
    if data[:4] != b"COMP":
        raise ValueError("not a COMP file")
    out_len = struct.unpack(">I", data[4:8])[0]
    pos = 8
    acc = 0
    nbits = 0
    end = len(data)
    out = bytearray()

    def bits(n: int) -> int:
        nonlocal acc, nbits, pos
        while nbits < n:
            acc |= (data[pos] if pos < end else 0) << nbits
            pos += 1
            nbits += 8
        v = acc & ((1 << n) - 1)
        acc >>= n
        nbits -= n
        return v

    while True:
        if pos > end + 4:
            raise ValueError("bitstream overrun")
        if bits(1) == 0:
            out.append(bits(8))
            continue
        length = bits(4) + 3
        if length == 18:
            break
        dist = bits(13)
        for _ in range(length):
            k = len(out) - dist
            out.append(out[k] if k >= 0 else 0)

    if len(out) != out_len:
        raise ValueError(f"size mismatch: header {out_len:#x}, got {len(out):#x}")
    return bytes(out)


def compress(data: bytes, tries: int = 8192) -> bytes:
    """A COMP file that decompress() and the game unpack to data."""
    acc = nbits = 0
    out = bytearray(b"COMP" + struct.pack(">I", len(data)))

    def put(v: int, n: int) -> None:
        nonlocal acc, nbits
        acc |= v << nbits
        nbits += n
        while nbits >= 8:
            out.append(acc & 0xFF)
            acc >>= 8
            nbits -= 8

    seen: dict = {}  # 3 bytes -> their positions

    def note(i: int) -> None:
        if i + 3 <= len(data):
            seen.setdefault(data[i:i + 3], []).append(i)

    def match(i: int):
        """(length, distance) of the longest earlier copy of what is at i."""
        best, dist = 0, 0
        limit = min(17, len(data) - i)  # 18 is the end mark
        for k in reversed(seen.get(data[i:i + 3], ())[-tries:] if limit >= 3 else ()):
            if i - k > 0x1FFF:
                break
            n = 3
            while n < limit and data[k + n] == data[i + n]:
                n += 1
            if n > best:
                best, dist = n, i - k
                if n == limit:
                    break
        return best, dist

    i = 0
    found = match(0)
    while i < len(data):
        n, dist = found
        note(i)
        following = match(i + 1)
        if n < 3 or following[0] > n:  # a longer match starts one byte on
            put(0, 1)
            put(data[i], 8)
            i += 1
            found = following
            continue
        put(1, 1)
        put(n - 3, 4)
        put(dist, 13)
        for k in range(i + 1, i + n):
            note(k)
        i += n
        found = match(i)
    put(1, 1)
    put(15, 4)
    put(0, 7)  # flush
    out += bytes(-len(out) % 4)
    return bytes(out)


def main() -> None:
    if len(sys.argv) == 4 and sys.argv[1] == "-c":
        with open(sys.argv[2], "rb") as f:
            result = compress(f.read())
        with open(sys.argv[3], "wb") as f:
            f.write(result)
        return
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    with open(sys.argv[1], "rb") as f:
        result = decompress(f.read())
    if len(sys.argv) == 3:
        with open(sys.argv[2], "wb") as f:
            f.write(result)
    else:
        sys.stdout.buffer.write(result)


if __name__ == "__main__":
    main()
