#!/usr/bin/env python3
# probe_map.py: build/port/cov/probes.tsv (trigger<TAB>target) for the verifier's probe mode (TAK2_VERIFY_PROBES).
# target = a converted function with no verdict that no run called; trigger = a converted function that runs DO call:
#   vtable siblings: function pointers in data at stride 8 (GCC 2.95 vtable entries: s16 delta + u32 pfn) form a table; a reached
#     member of the same table is entered with `this` of the same class in r3
#   direct callers that were reached (the call site's condition was never true): the caller's entry registers
# Up to 3 triggers per target, siblings first.
import json, os, collections
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
g = json.load(open(R + '/build/port/cov/callgraph.json'))
st = {}
for l in open(R + '/build/port/verify_state.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 4: st[p[0]] = (int(p[1]), int(p[2]), int(p[3]))
scan_ok = set(l.split('\t')[0][3:] for l in open(R + '/build/port/hybrid_scan.tsv') if l.split('\t')[1:2] == ['ok'])
reached = set(a for a, r in st.items() if r[1] > 0) & scan_ok
targets = set(a for a, r in st.items() if r[2] == 0 and r[0] < 12) & scan_ok   # never called AND partial (called, < 12 passes): both need more calls
# tables: runs of function pointers at stride 8 (gaps of 8 bytes allowed between entries)
locs = sorted((int(a, 16), w) for a, w in g['data_locs'])
tables = []; cur = []
for a, w in locs:
    if cur and a - cur[-1][0] == 8: cur.append((a, w))
    else:
        if len(cur) >= 2: tables.append(cur)
        cur = [(a, w)]
if len(cur) >= 2: tables.append(cur)
sib = collections.defaultdict(set)
for t in tables:
    members = set(w for a, w in t)
    for w in members: sib[w] |= members - {w}
out = collections.defaultdict(list)
for t in sorted(targets):
    trig = [x for x in sorted(sib.get(t, ())) if x in reached][:3]
    if len(trig) < 3: trig += [c for c in g['callers'].get(t, []) if c in reached and c not in trig][:3 - len(trig)]
    if len(trig) < 3: trig += [c for c in g.get('code_ref_sites', {}).get(t, []) if c in reached and c not in trig][:3 - len(trig)]   # callbacks: the function that takes their address
    for x in trig: out[t].append(x)
with open(R + '/build/port/cov/probes.tsv', 'w') as f:
    for t, trs in sorted(out.items()):
        for x in trs: f.write('%s\t%s\n' % (x, t))
print('vtable-like tables', len(tables), '; targets', len(targets), '; with a trigger', len(out), '; trigger functions', len(set(x for v in out.values() for x in v)))
