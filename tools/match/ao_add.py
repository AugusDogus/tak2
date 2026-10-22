# usage: ao_add.py FN SRC (match|equiv) ATTEMPTS "note"
# Registers a unit from the address-order pass (Matching or Equivalent) and logs it in
# docs/address_order_log.tsv. For Equivalent units the scorer's strict score is recorded;
# objdiff's fuzzy score is filled in from check.sh output at commit time.
# Equivalent units must first pass tools/match/ppcdiff.py (differential execution against the
# original asm): any "different" trial refuses the unit; the ppcdiff summary goes into the log.
# PPC_ACCEPT="reason" accepts differences shown to be harness artifacts (e.g. the original reading
# uninitialised stack); the counts and the reason are written to the log.
import sys, re, subprocess, os
fn, src, kind, attempts, note = sys.argv[1:6]
size = None
for l in open('config/G2FE78/symbols.txt'):
    if l.startswith(fn + ' '):
        size = int(re.search(r'size:0x([0-9A-F]+)', l).group(1), 16)
env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math')
out = subprocess.run(['python3', 'tools/match/score.py', src, fn, '-q'], capture_output=True, text=True, env=env).stdout
m = re.search(r'([\d.]+)%', out)
score = float(m.group(1)) if m else -1.0
if kind == 'match' and re.search(r'^\s*static (?!inline)', open(src).read(), re.M):
    sys.exit(f'{fn}: defines its own static data; the original lives in the TU\'s .bss/.sbss, so it cannot link byte-identically as a single-function unit')
if kind == 'match' and score != 100.0:
    sys.exit(f'{fn}: scorer says {score}, not 100%')
ppc = ''
if kind == 'equiv':
    r = subprocess.run(['python3', 'tools/match/ppcdiff.py', fn, src] + (['--trials', os.environ['PPC_TRIALS']] if os.environ.get('PPC_TRIALS') else []), capture_output=True, text=True)
    lines = (r.stdout + r.stderr).strip().split('\n')
    m = re.search(r'(\d+) trials: (\d+) identical, (\d+) different, (\d+) skipped', lines[0])
    if not m:
        sys.exit(f'{fn}: ppcdiff did not run:\n' + '\n'.join(lines[-10:]))
    t, ok, bad, skip = map(int, m.groups())
    accept = os.environ.get('PPC_ACCEPT', '')   # explained harness artifacts only; reason is logged
    if (bad and not accept) or ok == 0:
        sys.exit(f'{fn}: ppcdiff found differences; fix them before logging:\n' + '\n'.join(lines))
    ppc = f'ppcdiff {ok}/{t} identical, {bad} different, {skip} skipped; '
    if bad: ppc = ppc[:-2] + f' (differences accepted: {accept}); '
    cov = re.search(r'coverage: orig (\d+/\d+)', '\n'.join(lines))
    if cov: ppc = ppc[:-2] + f', coverage {cov.group(1)}; '
args = ['python3', 'tools/match/add_unit.py', fn, f'{size:x}', src] + (['--equivalent'] if kind == 'equiv' else [])
subprocess.run(args, check=True)
status = 'Matching' if kind == 'match' else 'Equivalent'
with open('docs/address_order_log.tsv', 'a') as f:
    tag = 'low-confidence; ' if kind == 'equiv' and score < 70 else ''   # strict < 70%
    f.write(f'{fn}\t{size // 4}\t{status}\t{"100" if kind == "match" else "objdiff ?"}\t{attempts}\t{tag}strict {score}%; {ppc}{note}\n')
print(fn, status, score)
