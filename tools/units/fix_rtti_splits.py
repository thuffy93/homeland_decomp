# Fix RTTI/vtable blocks that the splitter attributed to the wrong TU.
#
# CodeWarrior emits a class's RTTI (name string, typeinfo, base list) and vtable
# into the TU that defines its key function. The original splitter assigned
# .data by code references, so a TU whose only reference to its vtable comes
# from another TU (e.g. a ctor elsewhere) lost its RTTI block to the following
# TU. This pass finds leading RTTI blocks in a TU's .data whose vtable functions
# all live in one earlier TU, and moves the block back to that TU when the data
# order allows it (every TU in between has no .data).
#
# Run from the repo after `ninja` has generated build/<version>/ asm; repeat
# --apply (rebuilding config.json in between) until no moves remain, since
# fixing one block can expose the next one in a run of classes.
#
# usage: python3 tools/units/fix_rtti_splits.py [--apply] start alone client server [main]
import re, sys, glob, os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
VERSION = 'GHEE91'
apply = '--apply' in sys.argv
mods = [a for a in sys.argv[1:] if not a.startswith('--')]

OBJ_RE = re.compile(r'# \.data:0x[0-9A-F]+ \| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)\n\.obj (\S+), (?:global|local|weak)\n(.*?)\.endobj', re.S)


def load_splits(m):
    path = f'{ROOT}/config/{VERSION}/splits.txt' if m == 'main' else f'{ROOT}/config/{VERSION}/{m}/splits.txt'
    text = open(path).read()
    units = []
    for mm in re.finditer(r'^(\S+\.(?:cpp|c|s)):\n((?:\t[^\n]*\n)+)', text, re.M):
        secs = {}
        for s in re.finditer(r'\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', mm.group(2)):
            secs[s.group(1)] = [int(s.group(2), 16), int(s.group(3), 16)]
        units.append({'name': mm.group(1), 'secs': secs})
    return path, text, units


def load_symbols(m):
    syms = {}
    for l in open(f'{ROOT}/config/{VERSION}/symbols.txt' if m == 'main' else f'{ROOT}/config/{VERSION}/{m}/symbols.txt'):
        mm = re.match(r'(\S+) = (\.\w+):0x([0-9A-F]+);', l)
        if mm:
            syms[mm.group(1).strip('"')] = (mm.group(2), int(mm.group(3), 16))
    return syms


def load_data_objects(m):
    objs = {}
    asm_dir = f'{ROOT}/build/{VERSION}/asm' if m == 'main' else f'{ROOT}/build/{VERSION}/{m}/asm'
    for f in glob.glob(f'{asm_dir}/**/*.s', recursive=True):
        t = open(f).read()
        if '.data' not in t:
            continue
        for mm in OBJ_RE.finditer(t):
            addr, size, name, body = int(mm.group(1), 16), int(mm.group(2), 16), mm.group(3), mm.group(4)
            words = re.findall(r'\.4byte (\S+)', body)
            s = re.search(r'\.string "([^"]*)"', body)
            objs[addr] = {'addr': addr, 'size': size, 'name': name.strip('"'), 'words': [w.strip('"') for w in words], 'str': s.group(1) if s else None}
    return objs


def text_owner(units, addr):
    for i, u in enumerate(units):
        t = u['secs'].get('.text')
        if t and t[0] <= addr < t[1]:
            return i
    return None


def main():
    matching = open(f'{ROOT}/configure.py').read()
    for m in mods:
        path, text, units = load_splits(m)
        syms = load_symbols(m)
        objs = load_data_objects(m)
        addrs = sorted(objs)
        name_of = {o['name']: o for o in objs.values()}
        moves = []
        for ti, u in enumerate(units):
            d = u['secs'].get('.data')
            if not d:
                continue
            # previous TU with .data must end at or before d[0]; candidates are TUs
            # after it (with no .data) up to ti-1
            prev_with_data = max([j for j in range(ti) if '.data' in units[j]['secs']], default=-1)
            # the previous TU with .data may also own the block if its .data ends
            # exactly where this TU's begins (the block is then appended to it)
            lowest = prev_with_data
            if prev_with_data >= 0 and units[prev_with_data]['secs']['.data'][1] == d[0]:
                lowest = prev_with_data - 1
            # walk leading objects that form RTTI blocks
            a = d[0]
            block_end = None
            owner = None
            strings = []
            while a < d[1] and a in objs:
                o = objs[a]
                fns = [w for w in o['words'] if w in syms and syms[w][0] == '.text']
                if o['str'] is not None or o['name'].startswith('gap_'):
                    if o['str'] is not None:
                        strings.append(o['str'])
                elif fns:
                    # vtable: all function owners
                    owners = {text_owner(units, syms[f][1]) for f in fns}
                    owners.discard(None)
                    own = [x for x in owners if lowest < x < ti]
                    if ti in owners or not own:
                        break
                    # the class's own TU is the latest one among its functions
                    cand = max(own)
                    if owner is not None and cand != owner:
                        break
                    owner = cand
                    block_end = a + o['size']
                elif all(w == '0x00000000' or w in name_of for w in o['words']):
                    pass  # typeinfo / base list / padding
                else:
                    break
                a = a + o['size']
                # skip alignment gaps between objects
                while a not in objs and a < d[1]:
                    nxt = [x for x in addrs if x > a]
                    if not nxt:
                        break
                    a = nxt[0]
            if owner is None or block_end is None:
                continue
            # validate: a real RTTI block — every string is a typeinfo name and
            # every function table starts with a typeinfo pointer
            blk = [objs[x] for x in addrs if d[0] <= x < block_end]
            tinfo = {o['name'] for o in blk if o['size'] == 8 and len(o['words']) == 2}
            tnames = {o['words'][0] for o in blk if o['name'] in tinfo}
            ok = all(o['name'] in tnames for o in blk if o['str'] is not None)
            ok = ok and all(o['words'][0] in tinfo for o in blk
                            if any(w in syms and syms[w][0] == '.text' for w in o['words']))
            if not ok:
                print(f'{m}: rejected non-RTTI block 0x{d[0]:X}-0x{block_end:X} in {u["name"]}')
                continue
            # extend over trailing padding objects belonging to the vtable block
            # (block ends exactly at vtable end, which is 4/8-aligned)
            moves.append((ti, owner, d[0], block_end, strings[:1]))
        for ti, owner, a, b, names in moves:
            src, dst = units[ti], units[owner]
            flag = ''
            for n in (src['name'], dst['name']):
                if f'Object(Matching, "{n}")' in matching:
                    flag = '  [touches Matching TU, skipped]'
            print(f'{m}: 0x{a:X}-0x{b:X} {names} : {src["name"]} -> {dst["name"]}{flag}')
            if apply and not flag:
                src['secs']['.data'][0] = b
                if src['secs']['.data'][0] >= src['secs']['.data'][1]:
                    del src['secs']['.data']
                if '.data' in dst['secs'] and dst['secs']['.data'][1] == a:
                    dst['secs']['.data'][1] = b
                else:
                    dst['secs']['.data'] = [a, b]
        if apply and moves:
            out = text
            for u in units:
                blk = re.search(r'^' + re.escape(u['name']) + r':\n((?:\t[^\n]*\n)+)', out, re.M)
                order = ['.text', '.ctors', '.dtors', '.rodata', '.data', '.bss']
                lines = []
                existing = re.findall(r'\t(\.\w+)\s+start', blk.group(1))
                for sec in order + [s for s in existing if s not in order]:
                    if sec in u['secs']:
                        s0, s1 = u['secs'][sec]
                        lines.append(f'\t{sec:<11} start:0x{s0:08X} end:0x{s1:08X}\n')
                # keep any extra attributes (align:...) from original lines
                orig = {re.match(r'\t(\.\w+)', l).group(1): l for l in blk.group(1).splitlines(True)}
                for k, l in enumerate(lines):
                    sec = re.match(r'\t(\.\w+)', l).group(1)
                    if sec in orig and 'align:' in orig[sec]:
                        lines[k] = l.rstrip('\n') + ' ' + orig[sec].split('end:')[1].split(' ', 1)[1]
                out = out[:blk.start(1)] + ''.join(lines) + out[blk.end(1):]
            open(path, 'w').write(out)


main()
