# Fill objdiff fuzzy scores for Equivalent units into docs/address_order_log.tsv (after a build)
# and print the matched / equivalent counts of the address-order pass.
import json
r = json.load(open('build/G2FE78/report.json'))
sc = {f['name']: f.get('fuzzy_match_percent') or 0.0
      for u in r['units'] if u['name'].startswith('main/game/') for f in u.get('functions', [])}
rows = [l.rstrip('\n').split('\t') for l in open('docs/address_order_log.tsv')]
for row in rows[1:]:
    if row[2] == 'Equivalent' and row[0] in sc:
        row[3] = f'{sc[row[0]]:.1f}'
open('docs/address_order_log.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in rows))
m = sum(1 for r in rows[1:] if r[2] == 'Matching'); e = sum(1 for r in rows[1:] if r[2] == 'Equivalent')
print(f'address-order pass: {len(rows) - 1} functions, {m} matching, {e} equivalent')
