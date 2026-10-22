#!/usr/bin/env python3
"""mutcheck.py FN [--max N] [--trials T]: generic mutation check of an Equivalent unit's declared ppcdiff runs.
Up to N (default 6) single-site mutants of src/game/FN.cpp are generated (a relational operator negated, a field offset moved by 4,
`return 0` <-> `return 1`, `+=` <-> `-=`, `&&` <-> `||`), spread over the function body; each mutant that still compiles is run through
ppcrun (strict environment inherited: PPC_FEQ/PPC_EXACTINT) and counts as CAUGHT when some run reports a difference.
Prints one line per mutant and `MUTATION FN k/n caught` (n = mutants that compiled). A mutant that is not caught marks code the
declared runs never compare: steer it, or accept it when the site is provably dead/equivalent (say so in the log)."""
import sys, os, re, subprocess
fn = sys.argv[1]
MAXM = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 6
TRIALS = sys.argv[sys.argv.index('--trials') + 1] if '--trials' in sys.argv else '8'
src = 'src/game/%s.cpp' % fn
text = open(src).read()
# body of the unit's own definition (last `FN(` followed by a block)
m = None
for m in re.finditer(r'\b%s\s*\([^;{]*\)\s*(?://[^\n]*\n\s*)?\{' % fn, text): pass
start = m.end() if m else 0
body = text[start:]
clean = re.sub(r'//[^\n]*', lambda x: ' ' * len(x.group(0)), body)          # keep offsets, blank out comments
clean = re.sub(r'/\*.*?\*/', lambda x: ' ' * len(x.group(0)), clean, flags=re.S)
clean = re.sub(r'"(?:[^"\\]|\\.)*"', lambda x: ' ' * len(x.group(0)), clean)
sites = []
for mm in re.finditer(r'(?<![<>=!])(<=|>=|==|!=|<|>)(?![<>=])', clean):
    op = mm.group(1); flip = {'<=': '>', '<': '>=', '>=': '<', '>': '<=', '==': '!=', '!=': '=='}[op]   # negations: `<` -> `<=` would only differ on equal operands
    # skip template-ish / shift / pointer-to-member contexts
    pre = clean[max(0, mm.start() - 2):mm.start()]; post = clean[mm.end():mm.end() + 2]
    if op in ('<', '>') and (pre.endswith('-') or post.startswith('-') or post.startswith('*')): continue
    sites.append((mm.start(), op, flip, 'cmp'))
for mm in re.finditer(r'(0x[0-9A-Fa-f]+)\s*\)', clean):
    v = int(mm.group(1), 16)
    if 4 <= v < 0x10000 and v % 4 == 0 and re.search(r'\b(F|PORT_F|PF)\s*\(', clean[max(0, mm.start() - 60):mm.start()]):
        sites.append((mm.start(), mm.group(1), '0x%x' % (v + 4), 'off'))
for mm in re.finditer(r'\breturn\s+(0|1)\s*;', clean):
    sites.append((mm.start(), mm.group(0), 'return %d;' % (1 - int(mm.group(1))), 'ret'))
for mm in re.finditer(r'(\+=|-=)', clean):
    sites.append((mm.start(), mm.group(1), '-=' if mm.group(1) == '+=' else '+=', 'arith'))
for mm in re.finditer(r'(&&|\|\|)', clean):
    sites.append((mm.start(), mm.group(1), '||' if mm.group(1) == '&&' else '&&', 'logic'))
sites.sort()
if not sites:
    print('MUTATION %s 0/0 caught (no mutation site)' % fn); sys.exit(0)
# spread the picks over the body
picks = []
if len(sites) <= MAXM: picks = sites
else:
    for k in range(MAXM): picks.append(sites[(k * len(sites)) // MAXM])
caught = 0; n = 0
for i, (pos, old, new, kind) in enumerate(picks):
    a = start + pos
    mut = text[:a] + new + text[a + len(old):]
    path = 'build/match/mut/%s_m%d.cpp' % (fn, i); os.makedirs('build/match/mut', exist_ok=True); open(path, 'w').write(mut)
    env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math', OBJTAG='mut%d_%s' % (i, fn))
    sc = subprocess.run(['python3', 'tools/match/score.py', path, fn, '-q'], capture_output=True, text=True, env=env).stdout
    if not re.search(r'\d+\.\d+%', sc):
        print('mutant %d (%s %r -> %r): does not compile, skipped' % (i, kind, old, new)); continue
    n += 1
    env['PPCJOBS'] = env.get('PPCJOBS', '2')
    o = subprocess.run(['python3', 'tools/match/ppcrun.py', fn, path, '--trials', TRIALS], capture_output=True, text=True, env=env).stdout
    last = [l for l in o.splitlines() if l.startswith('PPCRUN')]
    d = re.search(r'different=(\d+)', last[-1]) if last else None
    ok = bool(d) and int(d.group(1)) > 0
    caught += ok
    print('mutant %d (%s %r -> %r at +%d): %s' % (i, kind, old, new, pos, 'caught' if ok else 'NOT CAUGHT'), flush=True)
    os.remove(path)
print('MUTATION %s %d/%d caught' % (fn, caught, n))
