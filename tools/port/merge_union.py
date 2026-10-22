#!/usr/bin/env python3
# merge_union.py FILE...: resolve git conflict hunks in list-like files (splits.txt, configure.py) by keeping BOTH sides (ours then theirs, exact duplicate lines dropped)
import sys, re
for p in sys.argv[1:]:
    out = []; mode = 0; ours = []; theirs = []
    for l in open(p):
        if l.startswith('<<<<<<<'): mode = 1; ours = []; theirs = []; continue
        if l.startswith('=======') and mode == 1: mode = 2; continue
        if l.startswith('>>>>>>>') and mode == 2:
            seen = set(); 
            for x in ours + theirs:
                if x.strip() and x in seen: continue
                seen.add(x); out.append(x)
            mode = 0; continue
        (out if mode == 0 else (ours if mode == 1 else theirs)).append(l)
    # whole-file dedupe: a unit both sides added (one inside a conflict hunk, one outside) must appear once
    if p.endswith('configure.py'):
        seen = set(); res = []
        for l in out:
            m = re.search(r'Object\((?:Matching|Equivalent|NonMatching), "([^"]+)"', l)
            if m:
                if m.group(1) in seen: continue
                seen.add(m.group(1))
            res.append(l)
        out = res
    elif p.endswith('splits.txt'):
        seen = set(); res = []; skip = False
        for l in out:
            m = re.match(r'^(\S+\.cpp):\s*$', l)
            if m:
                skip = m.group(1) in seen; seen.add(m.group(1))
            if not skip: res.append(l)
        out = res
    open(p, 'w').write(''.join(out)); print('%s: resolved' % p)
