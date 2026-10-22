#!/usr/bin/env python3
"""portfix.py [--apply] FN...: finish the portable-type conversion of units that already include port/types.h but keep plain scalar pointers /
plain globals / plain struct members for guest data (the port's portify.py skips them as 'already portable').
Uses the port's portify engine, then restores casts applied to the address of a plain local (`*(int*)&f` reads the bits of a HOST local).
Prints: FN status score_before score_after host_before host_after. Applies only when the score is unchanged and the host differential does not get worse."""
import sys, os, re, subprocess
R = os.getcwd()
sys.path.insert(0, R + '/tools/port'); sys.path.insert(0, R + '/tools/port/gmtest')
import portify as P
BACK = {'S32': 'int', 'U32': 'unsigned', 'F32': 'float', 'S16': 'short', 'U16': 'unsigned short', 'F64': 'double'}
def convert(s):
    body = s.replace('#include "port/types.h"\n', '', 1)
    t, why = P.portify(body)
    if t is None: return None, why
    # casts on the address of a plain local variable keep the native type
    t = re.sub(r'\((const\s+)?(S32|U32|F32|S16|U16|F64)(\s*\*\s*)\)(\s*&\s*\w+\b)(?!\s*(?:->|\.|\[))', lambda m: '(%s%s%s)%s' % (m.group(1) or '', BACK[m.group(2)], m.group(3), m.group(4)), t)
    # keep the include where it was
    if s.startswith('#include "port/types.h"\n'): pass
    else:
        t = t.replace('#include "port/types.h"\n', '', 1)
        i = s.index('#include "port/types.h"\n'); pre = s[:i]
        if t.startswith(pre): t = pre + '#include "port/types.h"\n' + t[len(pre):]
        else: t = '#include "port/types.h"\n' + t
    return t, None
def score(path, fn):
    env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math', OBJTAG='pf_' + fn)
    o = subprocess.run(['python3', 'tools/match/score.py', path, fn, '-q'], capture_output=True, text=True, env=env).stdout
    m = re.search(r'(\d+\.\d+)%', o); return m.group(1) if m else 'ERR'
def host(fn, path=None):
    cmd = ['python3', 'tools/match/hostdiff.py', '--trials', '16'] + (['--src', path] if path else []) + [fn]
    try: o = subprocess.run(cmd, capture_output=True, text=True, timeout=300).stdout
    except subprocess.TimeoutExpired: return 'TIMEOUT'
    m = re.search(r'HOSTDIFF \S+ (\w+)(?: trials=(\d+))?', o)
    if not m: return 'NONE'
    f = re.search(r'(\d+) trials, (\d+) failed', o)
    return m.group(1) + (':%s/%s' % (f.group(2), f.group(1)) if f else '')
RANK = {'notrun': -1, 'PASS': 3, 'NOTRIALS': 2, 'FAIL': 1, 'ERROR': 0, 'HANG': 0, 'TIMEOUT': 0, 'NONE': 0}
if __name__ == '__main__':
    apply = '--apply' in sys.argv
    for fn in [a for a in sys.argv[1:] if a.startswith('fn_')]:
        p = 'src/game/%s.cpp' % fn; s = open(p).read()
        if 'port/types.h' not in s: print(fn, 'NOHEADER'); continue
        t, why = convert(s)
        if t is None: print(fn, 'SKIP', why); continue
        if t == s: print(fn, 'UNCHANGED'); continue
        tmp = 'build/match/pf/%s.cpp' % fn; os.makedirs('build/match/pf', exist_ok=True); open(tmp, 'w').write(t)
        sb, sa = score(p, fn), score(tmp, fn)
        ha = host(fn, tmp)
        hb = host(fn) if RANK[ha.split(':')[0]] < 2 or ':0/' not in ha + ':0/' * (ha == 'NOTRIALS') else 'notrun'
        def frac(h):
            m = re.search(r':(\d+)/(\d+)', h); return (int(m.group(1)) / max(1, int(m.group(2)))) if m else 0
        ok = sb == sa and sa != 'ERR' and (RANK[ha.split(':')[0]] > RANK[hb.split(':')[0]] or (ha.split(':')[0] == hb.split(':')[0] and frac(ha) <= frac(hb)))
        if ok and apply: open(p, 'w').write(t)
        print(fn, 'APPLIED' if ok and apply else 'OK' if ok else 'REJECT', sb, sa, hb, ha, flush=True)
