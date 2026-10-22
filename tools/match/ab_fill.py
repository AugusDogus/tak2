# usage: ab_fill.py  -> fill "objdiff ?" scores in docs/address_order_log_b.tsv from build/G2FE78/report.json
import json
r = json.load(open('build/G2FE78/report.json'))
sc = {f['name']: f.get('fuzzy_match_percent') for u in r['units'] if u['name'].startswith('main/game/') for f in u.get('functions', [])}
p = 'docs/address_order_log_b.tsv'
out = []
for l in open(p).read().split('\n'):
    c = l.split('\t')
    if len(c) > 3 and c[3] == 'objdiff ?' and sc.get(c[0]) is not None:
        c[3] = f'{sc[c[0]]:.1f}'
    out.append('\t'.join(c))
open(p, 'w').write('\n'.join(out))
