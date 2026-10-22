#!/usr/bin/env python3
# coverage_map.py: why are never-called functions never called? Uses build/port/cov/callgraph.json (tools/port/callgraph.py), the cumulative
# verify state (calls > 0 = reached in some run) and the per-run reach files (build/port/vsout/*.reach) for the route map.
# Classes for each never-called converted function:
#   orphan-direct: no bl callers, no code refs, only data refs (vtable / table entry: reached through a virtual call or a table)
#   callback: referenced as a value in code (lis/addi): registered callback, reached when the event happens
#   no-refs: no callers and no references at all (dead code, or a pointer computed some other way)
#   caller-reached: at least one direct caller WAS reached (the call site's condition was never true): needs different inputs
#   caller-unreached: callers exist but none reached (a whole feature not visited): needs a route
# Writes build/port/cov/never_called.tsv (fn, class, callers, nearest reached ancestor depth) and prints the tally + the top unreached subtrees.
import json, os, collections, glob
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
g = json.load(open(R + '/build/port/cov/callgraph.json'))
callers = g['callers']; data_refs = g['data_refs']; code_refs = g['code_refs']
st = {}
for l in open(R + '/build/port/verify_state.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 4: st[p[0]] = (int(p[1]), int(p[2]), int(p[3]))
reached = set(a for a, r in st.items() if r[1] > 0)
for f in glob.glob(R + '/build/port/vsout/*.reach'):
    for l in open(f): reached.add(l.split()[0])
never = sorted(a for a, r in st.items() if r[1] == 0 and r[2] == 0)
def depth_to_reached(a, lim=6):
    seen = {a}; frontier = [a]
    for d in range(1, lim + 1):
        nxt = []
        for x in frontier:
            for c in callers.get(x, []):
                if c in reached: return d, c
                if c not in seen: seen.add(c); nxt.append(c)
        frontier = nxt
        if not frontier: break
    return None, None
rows = []; tally = collections.Counter(); unreached_roots = collections.Counter()
for a in never:
    cs = callers.get(a, [])
    if cs:
        d, anc = depth_to_reached(a)
        if any(c in reached for c in cs): k = 'caller-reached'
        else: k = 'caller-unreached'
    elif code_refs.get(a): k = 'callback'; d, anc = None, None
    elif data_refs.get(a): k = 'orphan-direct (vtable/table entry)'; d, anc = None, None
    else: k = 'no-refs'; d, anc = None, None
    tally[k] += 1
    if k == 'caller-unreached': unreached_roots[anc or '-'] += 1
    rows.append((a, k, ','.join(cs[:6]), '' if d is None else str(d), anc or ''))
os.makedirs(R + '/build/port/cov', exist_ok=True)
open(R + '/build/port/cov/never_called.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in rows))
print('never called (converted, no verdict):', len(never))
for k, v in tally.most_common(): print('%6d %s' % (v, k))
print('caller-unreached: nearest reached ancestor (top 15):', unreached_roots.most_common(15))
