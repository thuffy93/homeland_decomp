#!/usr/bin/env python3
# mktgt.py base.o target.o N:"asm" ...: copy base.o to target.o, replacing the
# Nth instruction (1-based, as in `objdump -d` line order of .text) with the
# assembled instruction. Builds a permuter target for a minimal harness whose
# only difference from the original is the registers/instructions given.
import struct, subprocess, sys, tempfile, os
ROOT = os.environ.get('HOMELAND_ROOT') or subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()
AS = os.path.join(ROOT, 'build/binutils/powerpc-eabi-as')
def text_off(d):
    shoff = struct.unpack('>I', d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack('>HHH', d[0x2e:0x34])
    secs = [struct.unpack('>IIIIIIIIII', d[shoff + i * shentsize:shoff + (i + 1) * shentsize]) for i in range(shnum)]
    strtab = secs[shstrndx][4]
    for s in secs:
        name = d[strtab + s[0]:d.index(0, strtab + s[0])].decode()
        if name == '.text':
            return s[4]
def assemble(txt):
    with tempfile.TemporaryDirectory() as t:
        open(t + '/a.s', 'w').write('.text\n' + txt + '\n')
        subprocess.run([AS, '-mgekko', '-mregnames', t + '/a.s', '-o', t + '/a.o'], check=True)
        d = open(t + '/a.o', 'rb').read()
        o = text_off(d)
        return d[o:o + 4]
d = bytearray(open(sys.argv[1], 'rb').read())
off = text_off(d)
for spec in sys.argv[3:]:
    n, txt = spec.split(':', 1)
    i = int(n) - 1
    d[off + 4 * i:off + 4 * i + 4] = assemble(txt)
open(sys.argv[2], 'wb').write(d)
