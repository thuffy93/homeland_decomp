#!/usr/bin/env python3
"""Decompress Homeland "COMP" files (custom LZSS used inside all.bin).

Format (see docs/disc_layout.md):
    0x0  "COMP"
    0x4  u32 BE decompressed size
    0x8  bitstream, read LSB-first
         flag 0 -> literal: next 8 bits
         flag 1 -> 4-bit length (+3); length 18 ends the stream,
                   otherwise a 13-bit back-distance into an 8 KiB window
                   (positions before the start of output read as zero)

Usage: tools/comp.py IN [OUT]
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


def main() -> None:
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
