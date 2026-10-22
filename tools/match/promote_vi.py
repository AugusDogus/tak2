#!/usr/bin/env python3
"""usage: promote_vi.py FN...  (after voidint.py wrote build/match/vi_best_FN.cpp)
Promote Equivalent units whose `void` -> `int` prototype variant scores 100%: copy the variant to src/game, flip Object(Equivalent) to
Object(Matching) in configure.py, update the log row. Skips units whose object has data/rodata sections (they would need an owned range).
Runs under the enq lock; builds and checks the DOL hash; on a hash failure reverts everything and bisects."""
import sys, re, os, subprocess, fcntl, shutil, glob
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math', PATH=os.getcwd() + '/.venv/bin:' + os.environ['PATH'])
OBJDUMP = 'build/binutils/powerpc-eabi-objdump'
def datasecs(fn):
    o = f'build/match/m/{fn}vi.o'
    if not os.path.exists(o): return None
    out = subprocess.run([OBJDUMP, '-h', o], capture_output=True, text=True).stdout
    bad = []
    for l in out.splitlines():
        m = re.match(r'\s*\d+\s+(\.\S+)\s+([0-9a-f]+)', l)
        if m and m.group(1) in ('.data', '.rodata', '.sdata', '.sdata2', '.bss', '.sbss', '.rodata.str1.1') and int(m.group(2), 16) > 0: bad.append(m.group(1))
    return bad
def apply(fns):
    cfg = open('configure.py').read()
    for fn in fns:
        shutil.copy(f'src/game/{fn}.cpp', f'build/match/vi_backup_{fn}.cpp')
        shutil.copy(f'build/match/vi_best_{fn}.cpp', f'src/game/{fn}.cpp')
        cfg = cfg.replace(f'Object(Equivalent, "game/{fn}.cpp")', f'Object(Matching, "game/{fn}.cpp")')
    open('configure.py', 'w').write(cfg)
def revert(fns):
    cfg = open('configure.py').read()
    for fn in fns:
        shutil.copy(f'build/match/vi_backup_{fn}.cpp', f'src/game/{fn}.cpp')
        cfg = cfg.replace(f'Object(Matching, "game/{fn}.cpp")', f'Object(Equivalent, "game/{fn}.cpp")')
    open('configure.py', 'w').write(cfg)
def hash_ok():
    subprocess.run(['bash', 'tools/match/check.sh'], capture_output=True, text=True, env=env)
    h = subprocess.run('shasum build/G2FE78/main.dol | cut -c1-40', shell=True, capture_output=True, text=True).stdout.strip()
    return h == 'ef623a8ce7bbc1e320bacae8ea62be4664ec92c6'
def log(fns, why):
    for lf in glob.glob('docs/address_order_log*.tsv'):
        rows = open(lf).read().split('\n'); ch = False
        for i, l in enumerate(rows):
            c = l.split('\t')
            if c[0] in fns and len(c) > 5:
                c[2] = 'Matching'; c[3] = '100'; c[5] = 'strict 100.0%; ' + why + '; was: ' + c[5][:200]
                rows[i] = '\t'.join(c); ch = True
        if ch: open(lf, 'w').write('\n'.join(rows))
fns = [f for f in sys.argv[1:] if os.path.exists(f'build/match/vi_best_{f}.cpp')]
cand = []
for f in fns:
    d = datasecs(f)
    if d: print(f, 'skipped: data sections', d); continue
    cand.append(f)
lk = open('build/match/c/.enq.lock', 'a'); fcntl.flock(lk, fcntl.LOCK_EX)
def attempt(group):
    apply(group)
    if hash_ok(): return group
    revert(group)
    if len(group) == 1: print(group[0], 'hash broken, reverted'); return []
    h = len(group) // 2
    return attempt(group[:h]) + attempt(group[h:])
done = attempt(cand) if cand else []
if done:
    log(set(done), 'int return type for void prototypes (voidint.py)')
    hash_ok()
    print('promoted', len(done), ' '.join(done))
    subprocess.run(['git', 'add', '-A', '.', ':!build'])
    subprocess.run(['git', 'commit', '-qm', f'{len(done)} Equivalent units promoted to Matching: int return type for void prototypes\n\nCo-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>'])
