# usage: ab_upd.py FN SRC ATTEMPTS "note"  -> replace the source of an existing Equivalent unit and update its log row
# (strict score recomputed, low-confidence tag follows the 70% rule). Matching units are not touched.
import sys, re, os, subprocess, shutil
fn, src, attempts, note = sys.argv[1:5]
env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math')
out = subprocess.run(['python3', 'tools/match/score.py', src, fn, '-q'], capture_output=True, text=True, env=env).stdout
m = re.search(r'([\d.]+)%', out)
score = float(m.group(1)) if m else -1.0
rows = open('docs/address_order_log_b.tsv').read().split('\n')
for i, l in enumerate(rows):
    c = l.split('\t')
    if c[0] == fn:
        old = re.search(r'strict ([\d.]+)%', c[5])
        if old and float(old.group(1)) > score and '--force' not in sys.argv:
            print(f'{fn}: new {score} is worse than old {old.group(1)}; not updated'); sys.exit(0)
        tag = 'low-confidence; ' if score < 70 else ''
        c[4] = attempts
        c[3] = 'objdiff ?'
        c[5] = f'{tag}strict {score}%; {note}'
        rows[i] = '\t'.join(c)
        break
else:
    sys.exit(f'{fn} not in log')
shutil.copyfile(src, f'src/game/{fn}.cpp')
open('docs/address_order_log_b.tsv', 'w').write('\n'.join(rows))
print(fn, score)
