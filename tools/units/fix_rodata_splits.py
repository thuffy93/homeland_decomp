#!/usr/bin/env python3
# Re-derive .rodata split boundaries from each TU's static initializer.
#
# Every game TU includes the common header, so its __sinit loads a 0.0f
# constant (for VEC2_ZERO/VEC3_ZERO). CodeWarrior emits that constant as the
# last item of the TU's .rodata, so a TU's .rodata ends at align8(anchor + 4)
# and starts where the previous TU's ends. This pass computes those boundaries
# from the .ctors entries and reports (or, with --apply, fixes) splits that
# disagree. TUs without a static initializer keep their current .rodata only if
# it fits between their neighbours; otherwise it is dropped (left to auto
# splitting), and is reported.
#
# Run after `ninja` has generated build/<version>/ asm.
# usage: python3 tools/units/fix_rodata_splits.py [--apply] start alone client server
import os, re, sys, glob

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
VERSION = 'GHEJ91'
apply = '--apply' in sys.argv
mods = [a for a in sys.argv[1:] if not a.startswith('--')]


def parse_splits(path):
    text = open(path).read()
    units = []
    for mm in re.finditer(r'^(\S+\.(?:cpp|c|s)):\n((?:\t[^\n]*\n)+)', text, re.M):
        secs = {}
        extra = {}
        for s in re.finditer(r'\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)([^\n]*)', mm.group(2)):
            secs[s.group(1)] = [int(s.group(2), 16), int(s.group(3), 16)]
            extra[s.group(1)] = s.group(4)
        units.append({'name': mm.group(1), 'secs': secs, 'extra': extra, 'span': (mm.start(2), mm.end(2))})
    return text, units


def load_ctors_and_anchors(m):
    # .ctors word -> function; function -> first .rodata label it references
    asm_dir = f'{ROOT}/build/{VERSION}/{m}/asm'
    ctors = {}  # ctors address -> function name
    fn_rodata = {}
    for f in glob.glob(f'{asm_dir}/**/*.s', recursive=True):
        t = open(f).read()
        for sec in re.finditer(r'# 0x([0-9A-F]+)\.\.0x[0-9A-F]+ \| size: 0x[0-9A-F]+\n\.section \.ctors[^\n]*\n\.balign 4\n((?:\t\.4byte \S+\n)+)', t):
            base = int(sec.group(1), 16)
            for i, w in enumerate(re.findall(r'\.4byte (\S+)', sec.group(2))):
                ctors[base + 4 * i] = w.strip('"')
        for fn in re.finditer(r'\.fn (\S+), \w+\n(.*?)\.endfn', t, re.S):
            r = re.search(r'lis r\d+, (\w+_rodata_[0-9A-F]+)@ha', fn.group(2))
            if r:
                fn_rodata[fn.group(1).strip('"')] = int(r.group(1).rsplit('_', 1)[1], 16)
    return ctors, fn_rodata


_sizes = {}


def rodata_sizes(m):
    if m not in _sizes:
        d = {}
        for l in open(f'{ROOT}/config/{VERSION}/{m}/symbols.txt'):
            mm = re.match(r'\S+ = \.rodata:0x([0-9A-F]+); // type:object size:0x([0-9A-F]+)', l)
            if mm:
                d[int(mm.group(1), 16)] = int(mm.group(2), 16)
        _sizes[m] = d
    return _sizes[m]


def rodata_refs(m, unit_name):
    """Addresses of .rodata labels referenced by a TU's own code."""
    path = f'{ROOT}/build/{VERSION}/{m}/asm/{os.path.splitext(unit_name)[0]}.s'
    if not os.path.exists(path):
        return set()
    t = open(path).read()
    text = t.split('\n.rodata')[0]
    return {int(x, 16) for x in re.findall(r'lbl_\d+_rodata_([0-9A-F]+)@', text)}


def main():
    matching = open(f'{ROOT}/configure.py').read()
    for m in mods:
        path = f'{ROOT}/config/{VERSION}/{m}/splits.txt'
        text, units = parse_splits(path)
        ctors, fn_rodata = load_ctors_and_anchors(m)
        anchor = {}
        for i, u in enumerate(units):
            c = u['secs'].get('.ctors')
            fn = ctors.get(c[0]) if c else None
            if fn in fn_rodata:
                anchor[i] = fn_rodata[fn]
        # anchors must increase in TU order; keep the longest increasing
        # subsequence and ignore the rest (their sinit referenced some other
        # constant first)
        keys = sorted(anchor)
        best = []  # LIS by patience sorting with back-pointers
        tails, tails_idx, back = [], [], {}
        import bisect
        for k in keys:
            v = anchor[k]
            pos = bisect.bisect_left(tails, v)
            back[k] = tails_idx[pos - 1] if pos else None
            if pos == len(tails):
                tails.append(v); tails_idx.append(k)
            else:
                tails[pos] = v; tails_idx[pos] = k
        keep = set()
        k = tails_idx[-1] if tails_idx else None
        while k is not None:
            keep.add(k); k = back[k]
        for k in keys:
            if k not in keep:
                print(f'{m}: ignoring out-of-order anchor 0x{anchor[k]:X} of {units[k]["name"]}')
                del anchor[k]
        changes = []
        prev = None  # index of previous unit holding .rodata
        prev_end = None
        for i, u in enumerate(units):
            cur = u['secs'].get('.rodata')
            nxt = [anchor[j] for j in anchor if j > i]
            limit = min(nxt) if nxt else None
            lo = prev_end if prev_end is not None else (cur[0] if cur else 0)
            if i in anchor:
                anc = anchor[i]
                ok = cur is not None and lo <= cur[0] <= anc < cur[1] and (limit is None or cur[1] <= limit)
                if ok:
                    new = cur
                else:
                    own = [x for x in rodata_refs(m, u['name']) if lo <= x <= anc]
                    start = min(own) if own else (anc & ~7)
                    if cur is not None and lo <= cur[0] <= start:
                        start = cur[0]
                    end = cur[1] if (cur is not None and anc < cur[1] and (limit is None or cur[1] <= limit)) else (anc + 4 + 7) & ~7
                    new = [start, end]
                    # bytes between the previous unit and our start go to the previous
                    # unit only if its code references them; otherwise they are ours
                    # (CodeWarrior emits a TU's constants before its sinit's float)
                    if prev is not None and start > prev_end:
                        sizes = rodata_sizes(m)
                        reach = max([x + sizes.get(x, 4) for x in rodata_refs(m, units[prev]['name'])
                                     if x < start], default=0)
                        if reach <= prev_end:
                            start = prev_end
                            new = [start, end]
                        elif reach < start:
                            # previous unit owns up to the end of what it references
                            start2 = (reach + 7) & ~7 if ((reach + 7) & ~7) <= start else start
                            pu = units[prev]
                            changes.append((prev, pu['secs']['.rodata'], [pu['secs']['.rodata'][0], start2]))
                            pu['secs']['.rodata'] = [pu['secs']['.rodata'][0], start2]
                            prev_end = start2
                            start = start2
                            new = [start, end]
                    if prev is not None and start > prev_end:
                        pu = units[prev]
                        pnew = [pu['secs']['.rodata'][0], start]
                        changes.append((prev, pu['secs']['.rodata'], pnew))
                        pu['secs']['.rodata'] = pnew
                if new != cur:
                    changes.append((i, cur, new))
                    u['secs']['.rodata'] = new
                prev, prev_end = i, new[1]
            elif cur:
                start = max(cur[0], lo)
                end = cur[1] if limit is None else min(cur[1], limit)
                if start >= end:
                    changes.append((i, cur, None))
                    u['secs'].pop('.rodata')
                    continue
                if [start, end] != cur:
                    changes.append((i, cur, [start, end]))
                    u['secs']['.rodata'] = [start, end]
                prev, prev_end = i, end
        flag_count = 0
        final = {}
        for i, cur, new in changes:
            final.setdefault(i, [cur, new])[1] = new
        for i, (cur, new) in final.items():
            u = units[i]
            mflag = f'Object(Matching, "{u["name"]}")' in matching
            flag_count += mflag
            fmt = lambda r: 'none' if r is None else f'0x{r[0]:X}-0x{r[1]:X}'
            print(f'{m}: {u["name"]}: {fmt(cur)} -> {fmt(new)}' + ('  [Matching TU!]' if mflag else ''))
        if apply and final and not flag_count:
            out = []
            last = 0
            order = ['.text', '.ctors', '.dtors', '.rodata', '.data', '.bss']
            for u in units:
                s0, s1 = u['span']
                out.append(text[last:s0])
                lines = ''
                for sec in order + [x for x in u['secs'] if x not in order]:
                    if sec in u['secs']:
                        a, b = u['secs'][sec]
                        lines += f'\t{sec:<11} start:0x{a:08X} end:0x{b:08X}{u["extra"].get(sec, "")}\n'
                out.append(lines)
                last = s1
            out.append(text[last:])
            open(path, 'w').write(''.join(out))
        print(f'{m}: {len(final)} changes ({flag_count} in Matching TUs{", not applied" if flag_count else ""})')


main()
