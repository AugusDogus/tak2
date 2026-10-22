#!/usr/bin/env python3
# native_gap.py: where do the decompiled functions go between "has a unit" and "runs natively"? Prints markdown (docs/port/native_gap.md embeds the output).
import re, os, collections
R = os.getcwd()
scan = {}
for l in open(R + '/build/port/hybrid_scan.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 2: scan[p[0][3:]] = (p[1], p[2] if len(p) > 2 else '')
ver = {}
for l in open(R + '/build/port/hybrid_verify.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 2: ver[p[0]] = (p[1], p[2] if len(p) > 2 else '', p[3] if len(p) > 3 else '', p[4] if len(p) > 4 else '')
en = {l.strip() for l in open(R + '/runtime/overrides_enabled.txt') if l.strip()}
dis = {l.strip() for l in open(R + '/runtime/overrides_disabled.txt') if l.strip() and l[0] != '#'}
units = len([f for f in os.listdir(R + '/src/game') if re.match(r'fn_[0-9A-F]{8}\.cpp$', f)])
def reason(s):
    s = re.sub(r'fn_[0-9A-F]{8}', 'FN', s); s = re.sub(r'lbl_[0-9A-F]{8}', 'LBL', s); s = re.sub(r'0x[0-9a-fA-F]+|\d+', 'N', s)
    m = re.search(r'error: (.{0,70})', s); return (m.group(1) if m else s[:80]).strip()
print('| stage | functions |\n|---|---|')
print('| units in src/game (decompiled, matching or equivalent) | %d |' % units)
cnt = collections.Counter(v[0] for v in scan.values())
print('| scanned | %d |' % len(scan))
for k in ('ok', 'typed-memory', 'xform-fail', 'compile-fail', 'external-symbol', 'unresolved-lbl'):
    print('| &nbsp;&nbsp;scan: %s | %d |' % (k, cnt.get(k, 0)))
ok = [a for a, v in scan.items() if v[0] == 'ok']
c = collections.Counter()
for a in ok:
    if a in en: c['enabled'] += 1
    elif a in dis: c['disabled by hand / smoke test'] += 1
    else:
        v = ver.get(a)
        c[('verify: ' + v[0]) if v else 'not in the verify run (new since the last generate)'] += 1
for k, n in sorted(c.items(), key=lambda x: -x[1]): print('| &nbsp;&nbsp;scan ok -> %s | %d |' % (k, n))
print('| enabled (all) | %d |' % len(en))
print('\n### Tooling rejections: top reasons\n\n| reason | n |\n|---|---|')
rc = collections.Counter(reason(v[1]) for a, v in scan.items() if v[0] != 'ok')
for k, n in rc.most_common(14): print('| %s | %d |' % (k.replace('|', '/'), n))
print('\n### Failed verification: top reasons\n\n| reason | n |\n|---|---|')
fc = collections.Counter(re.sub(r'\(first [0-9A-F]+\)|[0-9A-F]{8}|\d+', 'N', v[3])[:90] for a, v in ver.items() if v[0] == 'FAILED')
for k, n in fc.most_common(10): print('| %s | %d |' % (k.replace('|', '/'), n))
