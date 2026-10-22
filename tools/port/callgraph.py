#!/usr/bin/env python3
# callgraph.py: static call graph of main.dol -> build/port/cov/callgraph.json
#   calls[f] = direct bl targets of f; callers[g]; data_refs[g] = number of 4-byte words in data sections equal to g's address (vtables,
#   function-pointer tables); code_refs[g] = lis/addi (or lis/ori) pairs in code that form g's address (callbacks passed as values).
import struct, re, json, os, bisect, collections
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
dol = open(R + '/orig/G2FE78/sys/main.dol', 'rb').read()
offs = struct.unpack('>18I', dol[0:72]); addrs = struct.unpack('>18I', dol[72:144]); sizes = struct.unpack('>18I', dol[144:216])
segs = [(i < 7, addrs[i], dol[offs[i]:offs[i] + sizes[i]]) for i in range(18) if sizes[i]]
fns = []
for l in open(R + '/config/G2FE78/symbols.txt'):
    m = re.match(r'^(\S+) = \.text:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)', l)
    if m: fns.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
fns.sort(); starts = [f[0] for f in fns]; fset = set(starts); name = {a: n for a, s, n in fns}
def owner(a):
    i = bisect.bisect_right(starts, a) - 1
    return starts[i] if i >= 0 and a < starts[i] + fns[i][1] else None
data_locs = []
code_ref_sites = collections.defaultdict(set)
calls = collections.defaultdict(set); callers = collections.defaultdict(set); data_refs = collections.Counter(); code_refs = collections.Counter()
for is_text, base, b in segs:
    n = len(b) // 4
    words = struct.unpack('>%dI' % n, b[:n * 4])
    if is_text:
        hi = {}
        for k, w in enumerate(words):
            pc = base + 4 * k; op = w >> 26
            if op == 18 and (w & 3) == 1:   # bl
                li = w & 0x03FFFFFC
                if li & 0x02000000: li -= 0x04000000
                t = (pc + li) & 0xFFFFFFFF
                f = owner(pc)
                if f is not None and t in fset: calls[f].add(t); callers[t].add(f)
            elif op == 15 and ((w >> 16) & 31) == 0:   # lis rD, imm
                hi[(w >> 21) & 31] = (w & 0xFFFF) << 16
            elif op in (14, 24) and ((w >> 16) & 31) in hi:   # addi / ori rD, rA, imm
                v = hi[(w >> 16) & 31] + ((w & 0xFFFF) - (0x10000 if op == 14 and w & 0x8000 else 0))
                v &= 0xFFFFFFFF
                if v in fset and owner(base + 4 * k) != v:
                    code_refs[v] += 1
                    o_ = owner(base + 4 * k)
                    if o_ is not None: code_ref_sites[v].add(o_)
    else:
        for k, w in enumerate(words):
            if w in fset: data_refs[w] += 1; data_locs.append((base + 4 * k, w))
out = {'calls': {'%08X' % k: sorted('%08X' % x for x in v) for k, v in calls.items()},
       'callers': {'%08X' % k: sorted('%08X' % x for x in v) for k, v in callers.items()},
       'data_refs': {'%08X' % k: v for k, v in data_refs.items()}, 'code_refs': {'%08X' % k: v for k, v in code_refs.items()},
       'code_ref_sites': {'%08X' % k: sorted('%08X' % x for x in v) for k, v in code_ref_sites.items()},
       'data_locs': [['%08X' % a, '%08X' % w] for a, w in data_locs],
       'names': {'%08X' % a: n for a, s, n in fns}}
os.makedirs(R + '/build/port/cov', exist_ok=True)
json.dump(out, open(R + '/build/port/cov/callgraph.json', 'w'))
print('functions', len(fns), 'with callers', len(callers), 'data-referenced', len(data_refs), 'code-referenced', len(code_refs))
