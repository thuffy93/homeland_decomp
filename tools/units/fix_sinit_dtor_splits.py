#!/usr/bin/env python3
# Move compiler-generated destructors back to the TU whose static initializer
# registers them.
#
# For a global object with a destructor, CodeWarrior's __sinit calls
# __register_global_object(obj, dtor, chain). When the destructor is inline
# (implicit), it is generated while compiling __sinit and emitted after it,
# i.e. at the very end of the TU's .text. The original splitter ends each TU
# at its __sinit, so these destructors land at the start of the next TU. This
# pass extends a TU's .text over the destructors its __sinit registers when
# they are contiguous with its end (in any order).
#
# CAUTION: this cannot tell a compiler-generated destructor from an explicit
# one defined at the top of the next TU (e.g. CManualMsgSender::~CManualMsgSender,
# registered by NetMsg.cpp's __sinit but defined in CManualMsgSender.cpp).
# Treat the output as candidates and verify each before applying; a block of
# destructors for several unrelated classes is a safe case.
#
# Run after `ninja` has generated build/<version>/ asm.
# usage: python3 tools/units/fix_sinit_dtor_splits.py [--apply] alone client server start main
import os, re, sys, glob

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
VERSION = 'GHEE91'
apply = '--apply' in sys.argv
mods = [a for a in sys.argv[1:] if not a.startswith('--')]


def main():
    matching = open(f'{ROOT}/configure.py').read()
    for m in mods:
        path = f'{ROOT}/config/{VERSION}/splits.txt' if m == 'main' else f'{ROOT}/config/{VERSION}/{m}/splits.txt'
        asm_dir = f'{ROOT}/build/{VERSION}/asm' if m == 'main' else f'{ROOT}/build/{VERSION}/{m}/asm'
        symp = f'{ROOT}/config/{VERSION}/symbols.txt' if m == 'main' else f'{ROOT}/config/{VERSION}/{m}/symbols.txt'
        text = open(path).read()
        # function name -> (start, size)
        funcs = {}
        for l in open(symp):
            mm = re.match(r'"?([^"=\s]+)"? = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)', l)
            if mm:
                funcs[mm.group(1)] = (int(mm.group(2), 16), int(mm.group(3), 16))
        # __sinit-like functions: those that call __register_global_object; collect dtor args
        registered = {}  # sinit fn -> [dtor names]
        for f in glob.glob(f'{asm_dir}/**/*.s', recursive=True):
            t = open(f).read()
            for fn in re.finditer(r'\.fn (\S+), \w+\n(.*?)\.endfn', t, re.S):
                body = fn.group(2)
                if '__register_global_object' not in body:
                    continue
                dtors = re.findall(r'lis r\d+, (\S+)@ha', body)
                registered[fn.group(1).strip('"')] = [d.strip('"') for d in dtors if d.strip('"') in funcs]
        units = list(re.finditer(r'^(\S+\.(?:cpp|c|s)):\n((?:\t[^\n]*\n)+)', text, re.M))
        spans = []
        for u in units:
            t0 = re.search(r'\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', u.group(2))
            spans.append((u, int(t0.group(1), 16), int(t0.group(2), 16)) if t0 else (u, None, None))
        changes = []
        for i, (u, s0, s1) in enumerate(spans):
            if s0 is None:
                continue
            sinits = [n for n in registered if n in funcs and s0 <= funcs[n][0] < s1]
            dt = {}
            for n in sinits:
                for d in registered[n]:
                    dt[funcs[d][0]] = funcs[d][1]
            end = s1
            while end in dt:
                end += dt[end]
            if end != s1:
                nxt = next(((v, a, b) for v, a, b in spans[i + 1:] if a is not None), None)
                if nxt is None or nxt[1] != s1 or end > nxt[2]:
                    continue
                flag = any(f'Object(Matching, "{n}")' in matching for n in (u.group(1), nxt[0].group(1)))
                print(f'{m}: {u.group(1)} .text end 0x{s1:X} -> 0x{end:X} (from {nxt[0].group(1)})' + ('  [Matching TU, skipped]' if flag else ''))
                if not flag:
                    changes.append((s1, end))
        if apply:
            for s1, end in changes:
                text = text.replace(f'end:0x{s1:08X}\n', f'end:0x{end:08X}\n', 1)
                text = re.sub(rf'(\.text\s+start:)0x{s1:08X}( end:)', rf'\g<1>0x{end:08X}\2', text, count=1)
            open(path, 'w').write(text)
        print(f'{m}: {len(changes)} changes')


main()
