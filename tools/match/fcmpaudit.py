#!/usr/bin/env python3
"""fcmpaudit.py [FN...]: static audit of Equivalent units - float compare polarity. For every fcmpu/fcmpo the following cror/branch
decides the test (`cror un,eq,gt` + bso = skip when a >= b, `cror un,eq,lt` + bso = skip when a <= b, plain bgt/blt/bge/ble/beq/bne).
The multiset of these forms in the original and in our object should agree; a mismatch such as orig {ge-skip:2, le-skip:1} vs ours
{ge-skip:3} is the signature of an inverted test (fn_8009DD10, fn_801FE1C4). Operand swaps and if/else layout changes also move counts,
so this is a hint; confirm with a steered ppcdiff run."""
import re, sys, os, subprocess, collections
OBJDUMP = 'build/binutils/powerpc-eabi-objdump'
def forms(lines):
    out = collections.Counter(); n = len(lines)
    for i, (op, a) in enumerate(lines):
        if op not in ('fcmpu', 'fcmpo'): continue
        kind = None
        for j in range(i + 1, min(i + 6, n)):
            o2, a2 = lines[j]
            if o2 == 'cror':
                k = re.sub(r'\s', '', a2).replace('cr0', '').replace('4*cr0+', '')
                kind = 'ge-skip' if ('gt' in k) else 'le-skip' if ('lt' in k) else 'cror:' + k
                for jj in range(j + 1, min(j + 4, n)):
                    if lines[jj][0] in ('bso', 'bns', 'bso+', 'bso-', 'bns+', 'bns-'): kind += '/' + lines[jj][0].rstrip('+-'); break
                break
            if o2.rstrip('+-') in ('bgt', 'blt', 'bge', 'ble', 'beq', 'bne', 'bso', 'bns', 'bnl', 'bng'):
                kind = o2.rstrip('+-'); break
            if o2 in ('fcmpu', 'fcmpo') or o2.startswith('b'): break
        out[kind or '?'] += 1
    return out
def orig(fn):
    p = 'build/G2FE78/asm/game/%s.s' % fn
    if not os.path.exists(p): return None
    return [(m.group(1), m.group(2)) for m in re.finditer(r'\*/\s+(\S+)\s+(.*)', open(p).read())]
def ours(fn):
    p = 'build/G2FE78/src/game/%s.o' % fn
    if not os.path.exists(p): return None
    o = subprocess.run([OBJDUMP, '-d', p], capture_output=True, text=True).stdout
    return [(m.group(1), m.group(2)) for m in re.finditer(r'^\s*[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s+(\S+)\s*(.*)$', o, re.M)]
if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if a.startswith('fn_')]
    fns = args or re.findall(r'Object\((?:Equivalent|NonMatching), "game/(fn_[0-9A-F]{8})\.cpp"\)', open('configure.py').read())
    for fn in fns:
        a, b = orig(fn), ours(fn)
        if a is None or b is None: continue
        fa, fb = forms(a), forms(b)
        if fa != fb:
            d = {k: (fa[k], fb[k]) for k in set(fa) | set(fb) if fa[k] != fb[k]}
            print('%s FCMP orig/ours %s' % (fn, ' '.join('%s:%d/%d' % (k, v[0], v[1]) for k, v in sorted(d.items()))))
