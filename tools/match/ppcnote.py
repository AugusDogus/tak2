# ppcnote.py FN RESULTFILE ["extra"]: record a ppcdiff result line in the region B log notes
# (docs/address_order_log_b.tsv), replacing an earlier "ppcdiff ..." clause if present.
import sys, re
fn, res = sys.argv[1], sys.argv[2]
extra = sys.argv[3] if len(sys.argv) > 3 else ''
t = open(res).read()
m = re.search(r'(\d+) trials: (\d+) identical, (\d+) different, (\d+) skipped', t)
c = re.search(r'coverage: orig (\d+)/(\d+)', t)
if not m or not c: sys.exit(fn + ': no ppcdiff summary in ' + res)
note = 'ppcdiff %s/%s identical, %s different, %s skipped, coverage %s/%s' % (m.group(2), m.group(1), m.group(3), m.group(4), c.group(1), c.group(2))
if extra: note += ' (' + extra + ')'
p = 'docs/address_order_log_b.tsv'
L = open(p).read().split('\n')
for i, l in enumerate(L):
    f = l.split('\t')
    if f[0] == fn and len(f) >= 6:
        n = re.sub(r'; ppcdiff [^;]*', '', f[5])
        parts = n.split('; ')
        k = 2 if parts[0].startswith('low-confidence') else 1   # after the strict score
        parts.insert(k, note)
        f[5] = '; '.join(parts)
        L[i] = '\t'.join(f)
        break
else:
    sys.exit(fn + ' not in log')
open(p, 'w').write('\n'.join(L))
print(fn, note)
