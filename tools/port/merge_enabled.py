#!/usr/bin/env python3
# merge_enabled.py: runtime/overrides_enabled.txt = (previous committed list + build/port/verify_enabled.txt) - failed (hybrid_verify.tsv FAILED rows) - runtime/overrides_disabled.txt
import subprocess
old = {l.strip() for l in subprocess.check_output(['git', 'show', 'HEAD:runtime/overrides_enabled.txt']).decode().split('\n') if l.strip()}
cur = set()
new = {l.strip() for l in open('build/port/verify_enabled.txt') if l.strip()}
bad = {l.split('\t')[0] for l in open('build/port/hybrid_verify.tsv') if l.split('\t')[1] == 'FAILED'}
dis = {l.strip() for l in open('runtime/overrides_disabled.txt') if l.strip() and l[0] != '#'}
out = sorted((old | cur | new) - bad - dis)
open('build/port/enabled_candidates.txt', 'w').write(''.join(a + '\n' for a in out))   # smoke_par.py turns the candidates into runtime/overrides_enabled.txt
print('merged enabled list: committed %d, current %d, new passes %d, failed %d -> %d' % (len(old), len(cur), len(new), len(bad), len(out)))
