# usage: ab_promote.py FN SRC ATTEMPTS "note"  [RODATA=a-b in env]
# Promote an Equivalent unit to Matching after the scorer reports 100%: registers the new source,
# flips Object(Equivalent) to Object(Matching) and rewrites its row in docs/address_order_log_b.tsv.
import sys, re, os, subprocess
fn, src, attempts, note = sys.argv[1:5]
env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math')
out = subprocess.run(['python3', 'tools/match/score.py', src, fn, '-q'], capture_output=True, text=True, env=env).stdout
if '100.0%' not in out or 'mismatch' in out: sys.exit(f'{fn}: scorer says {out.strip()}')
size = None
for l in open('config/G2FE78/symbols.txt'):
    if l.startswith(fn + ' '): size = int(re.search(r'size:0x([0-9A-F]+)', l).group(1), 16)
subprocess.run(['python3', 'tools/match/add_unit.py', fn, f'{size:x}', src], check=True)
ro = os.environ.get('RODATA')
if ro:
    a, b = ro.split('-')
    sp = open('config/G2FE78/splits.txt').read()
    hdr = f'game/{fn}.cpp:\n'
    i = sp.index(hdr) + len(hdr)
    j = sp.index('\n', sp.index('.text', i)) + 1
    if '.rodata' not in sp[i:j + 60].split('\n\n')[0]:
        open('config/G2FE78/splits.txt', 'w').write(sp[:j] + f'\t.rodata     start:0x{a} end:0x{b}\n' + sp[j:])
rows = open('docs/address_order_log_b.tsv').read().split('\n')
for i, l in enumerate(rows):
    c = l.split('\t')
    if c[0] == fn:
        c[2] = 'Matching'; c[3] = '100'; c[4] = attempts; c[5] = f'strict 100.0%; {note}'
        rows[i] = '\t'.join(c)
open('docs/address_order_log_b.tsv', 'w').write('\n'.join(rows))
print(fn, 'promoted to Matching')
