#!/usr/bin/env python3
# rawptr_audit.py: generated host units whose own structs hold a RAW pointer member (`T* name;`, `T (*fn)(...)`): on the host a raw pointer is 8 bytes,
# so the member and everything after it sit at the wrong guest offset (fn_8015E044 / fn_80300244: `struct A { S32* d; S32 n; }`, FIXER 2026-10-07).
# Guest pointers must be GP(T) (4 bytes). Output build/port/rawptr_audit.tsv (unit, struct, member, state) and a summary.
import os, re, glob
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ver = set(l.split('\t')[0] for l in open(R + '/build/port/verify_state.tsv') if l.count('\t') >= 3 and l.split('\t')[3] == '0' and l.split('\t')[1].isdigit() and int(l.split('\t')[1]) >= 12)
en = set(l.strip() for l in open(R + '/build/port/experimental/runtime/overrides_enabled.txt')) if os.path.exists(R + '/build/port/experimental/runtime/overrides_enabled.txt') else set()
rows = []
for p in sorted(glob.glob(R + '/runtime/generated/fn_*_unit.cpp')):
    fn = os.path.basename(p)[3:11]; s = re.sub(r'//[^\n]*|/\*.*?\*/', '', open(p, errors='replace').read(), flags=re.S)
    for m in re.finditer(r'\bstruct\s+(\w+)\s*(?::[^{]*)?\{', s):
        i = m.end(); d = 1; j = i
        while j < len(s) and d: d += {'{': 1, '}': -1}.get(s[j], 0); j += 1
        body = s[i:j - 1]
        flat = ''; d = 0
        for ch in body:   # members at depth 0 only (skip inline function bodies)
            if ch == '{': d += 1
            elif ch == '}': d -= 1; flat += ';' if d == 0 else ''; continue
            if d == 0: flat += ch
        for decl in flat.split(';'):
            decl = decl.strip()
            if not decl or (re.match(r'^[^(]*\w\s*\(', decl) and not re.match(r'^[^(]*\(\s*\*', decl)) or decl.startswith(('typedef', 'static', 'enum', 'friend', 'using', 'public', 'private')): continue
            if re.search(r'\*\s*\w+\s*(\[[^\]]*\])?\s*$', decl) or re.search(r'\(\s*\*\s*\w+\s*\)', decl):
                rows.append((fn, m.group(1), re.sub(r'\s+', ' ', decl)[:80], 'enabled' if fn in en else ('verified' if fn in ver else '-')))
with open(R + '/build/port/rawptr_audit.tsv', 'w') as f:
    for r in rows: f.write('\t'.join(r) + '\n')
from collections import Counter
c = Counter(st for _, st in {(r[0], r[3]) for r in rows})
print('units with raw pointer members: %d (enabled %d, verified %d)' % (len({r[0] for r in rows}), c['enabled'], c['verified']))
for r in rows[:15]: print('  ' + '  '.join(r))
