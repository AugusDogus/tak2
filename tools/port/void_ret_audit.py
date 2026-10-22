#!/usr/bin/env python3
# void_ret_audit.py: units DEFINED void whose original returns a value. Reaching definitions of r3 (and f1) at every return (blr / b?lr) over the
# original asm's control flow:
#   VALUE     a non-call instruction (li/mr/lwz/addi/...) defines r3 on some path to a return: the original returns something deliberately
#   CALLVAL   the last definition is a call to a function whose own unit returns a value (a tail value: `return g(...)`)
#   (entry)   only the incoming r3 reaches: harmless, the native version leaves r3 as it was on entry too
# The native void version returns with r3 = its entry value, so a caller that uses the result gets the wrong pointer. retlive.py checks the
# callers it can see (direct calls); functions reached through vtables or callbacks were invisible to it: fn_802599D8 (a pool allocator called
# virtually) returns the new node, its unit was void, and the experimental opening jumped to 0 at f862 (2026-10-06).
# Output build/port/void_ret.tsv and, for VALUE/CALLVAL rows whose unit is verified or enabled, docs/port/for_port_extra/void_returns.md.
import os, re, sys, glob, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from proto_asm_lib import asm, writes, R
BR = re.compile(r'^b(?:c|eq|ne|lt|gt|le|ge|so|ns|un|nu|dnz|dz)?[+-]?$')
RET = re.compile(r'^b(?:eq|ne|lt|gt|le|ge|so|ns|un|nu|dnz|dz)?lr[+-]?$')
def cfg(ins_lab):
    """ins_lab: list of (label or None, op, args) -> successors per index"""
    lab = {l: i for i, (l, op, a) in enumerate(ins_lab) if l}
    succ = []
    for i, (l, op, a) in enumerate(ins_lab):
        s = []
        tgt = re.search(r'(\.L_[0-9A-F]+)', a or '')
        if RET.match(op):
            if op != 'blr': s.append(i + 1)   # conditional return falls through
        elif op in ('b',) and tgt: s = [lab.get(tgt.group(1), -1)]
        elif BR.match(op) and tgt: s = [lab.get(tgt.group(1), -1), i + 1]
        elif op in ('bctr',): s = []   # jump table / tail call: give up on this path
        elif op == 'b': s = []   # tail call to another function: r3 = that function's result; treated as CALL below
        else: s = [i + 1]
        succ.append([x for x in s if 0 <= x < len(ins_lab)])
    return succ
def load_with_labels():
    out = {}
    for p in glob.glob(R + '/build/G2FE78/asm/**/*.s', recursive=True):
        cur = None; pend = None
        for l in open(p, errors='replace'):
            m = re.match(r'^\.fn (fn_[0-9A-F]{8})', l)
            if m: cur = m.group(1); out[cur] = []; pend = None; continue
            if l.startswith('.endfn'): cur = None; continue
            if not cur: continue
            m = re.match(r'^(\.L_[0-9A-F]+):', l)
            if m: pend = m.group(1); continue
            m = re.match(r'^/\* [0-9A-F]{8} [0-9A-F]{8}\s+[0-9A-F ]{11} \*/\s+(\S+)\s*(.*)$', l)
            if m: out[cur].append((pend, m.group(1), m.group(2))); pend = None
    return out
def defs_at_returns(ins, reg):
    """reaching definitions of reg at every return: set of ('entry'|'call:X'|'op:i')"""
    succ = cfg(ins); n = len(ins)
    IN = [set() for _ in range(n)]; IN[0] = {'entry'} if n else set()
    work = list(range(n)); res = set()
    while work:
        i = work.pop()
        l, op, a = ins[i]
        cur = set(IN[i])
        if RET.match(op): res |= cur
        if op in ('bl', 'blrl', 'bctrl') or (op == 'b' and not re.search(r'\.L_', a)):
            out = {'call:' + (a.split()[0] if op in ('bl', 'b') else op)}
            if op == 'b': res |= out   # tail call: its result is ours
        elif reg in writes(op, a): out = {'op:%d' % i}
        else: out = cur
        for s in succ[i]:
            if not out <= IN[s]: IN[s] |= out; work.append(s)
    return res
def main():
    al = load_with_labels()
    nonvoid = set()   # units whose definition returns a value
    void_units = {}
    for p in glob.glob(R + '/src/game/fn_*.cpp'):
        fn = os.path.basename(p)[:-4]; s = open(p, errors='replace').read()
        m = re.search(r'(?:extern\s+"C"\s+)?([\w:<>\*\s&]+?)\s*\b' + fn + r'\s*\(', s)
        if not m: continue
        ret = m.group(1).split()[-1] if m.group(1).split() else ''
        if ret == 'void' and '*' not in m.group(1): void_units[fn] = p
        else: nonvoid.add(fn)
    en = set(l.strip() for l in open(R + '/build/port/experimental/runtime/overrides_enabled.txt')) if os.path.exists(R + '/build/port/experimental/runtime/overrides_enabled.txt') else set()
    ver = set(l.strip() for l in open(R + '/docs/port/verified_list.txt')) if os.path.exists(R + '/docs/port/verified_list.txt') else set()
    rows = []
    for fn, p in sorted(void_units.items()):
        ins = al.get(fn)
        if not ins: continue
        d3 = defs_at_returns(ins, 'r3'); d1 = defs_at_returns(ins, 'f1')
        kind = None; why = ''
        ops = sorted(int(x[3:]) for x in d3 if x.startswith('op:'))
        calls = sorted(x[5:] for x in d3 if x.startswith('call:') and x[5:] in nonvoid)
        if ops: kind = 'VALUE'; why = 'r3 set by ' + '; '.join('%s %s' % (ins[i][1], ins[i][2]) for i in ops[:3])
        elif calls: kind = 'CALLVAL'; why = 'r3 = result of ' + ', '.join(calls[:3])
        fops = sorted(int(x[3:]) for x in d1 if x.startswith('op:'))
        if not kind and fops: kind = 'FVALUE'; why = 'f1 set by ' + '; '.join('%s %s' % (ins[i][1], ins[i][2]) for i in fops[:3])
        if kind:
            a = fn[3:]; st = 'enabled' if a in en else ('verified' if a in ver else '-')
            rows.append((kind, a, st, why))
    rows.sort(key=lambda r: ({'enabled': 0, 'verified': 1}.get(r[2], 2), r[0], r[1]))
    with open(R + '/build/port/void_ret.tsv', 'w') as f:
        f.write('kind\tfunction\tstate\twhy\n')
        for r in rows: f.write('\t'.join(r) + '\n')
    from collections import Counter
    c = Counter((r[0], r[2]) for r in rows)
    print('void units %d; returning a value in the original: %d' % (len(void_units), len(rows)))
    for k in ('VALUE', 'CALLVAL', 'FVALUE'):
        print('  %-8s %4d (enabled %d, verified %d)' % (k, sum(v for (kk, _), v in c.items() if kk == k), c[(k, 'enabled')], c[(k, 'verified')]))
    return rows
if __name__ == '__main__':
    rows = main()
    for r in rows[:int(sys.argv[sys.argv.index('--show') + 1]) if '--show' in sys.argv else 20]: print('  ' + '  '.join(r)[:200])
