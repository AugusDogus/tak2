#!/usr/bin/env python3
"""bad_report.py: rewrite the auto-generated section of docs/port/bad_overrides.md from build/port/hybrid_verify.tsv (live verification result of the last
`tak2 --verify-overrides` run) and build/port/hybrid_scan.tsv (why a function cannot be generated at all). Hand-written entries above the marker are kept."""
import re, collections, datetime
MARK = '<!-- AUTO-GENERATED BELOW (tools/port/bad_report.py) -->'
doc = open('docs/port/bad_overrides.md').read()
doc = doc.split(MARK)[0].rstrip() + '\n\n' + MARK + '\n'
rows = [l.rstrip('\n').split('\t') for l in open('build/port/hybrid_verify.tsv')]
failed = [r for r in rows if r[1] == 'FAILED']
def klass(why):
    w = re.sub(r'[0-9A-Fa-f]{8}', 'X', why)
    w = re.sub(r'\d+', 'N', w)
    return w.split(';')[0][:70]
by = collections.defaultdict(list)
for r in failed: by[klass(r[4] if len(r) > 4 else '')].append(r)
out = ['', '## Failed live verification (%s): %d functions' % (datetime.date.today(), len(failed)), '',
       'Each host version was run next to the original machine code on the live game (same RAM snapshot) and differed. Grouped by symptom; the first column lists the functions, the detail is in `build/port/hybrid_verify.tsv` (not committed).', '']
for k, rs in sorted(by.items(), key=lambda kv: -len(kv[1])):
    out.append('* **%s** (%d): %s' % (k, len(rs), ' '.join('fn_' + r[0] for r in rs[:60]) + (' ...' if len(rs) > 60 else '')))
scan = [l.rstrip('\n').split('\t') for l in open('build/port/hybrid_scan.tsv')]
cnt = collections.Counter(r[1] for r in scan)
out += ['', '## Not generated at all (scan result): ' + ', '.join('%s %d' % kv for kv in cnt.most_common()), '']
reasons = collections.Counter()
for r in scan:
    if r[1] in ('xform-fail', 'external-symbol', 'unresolved-lbl'): reasons[(r[1], re.sub(r'fn_[0-9A-F]{8}|lbl_[0-9A-F]{8}|\d+', 'N', r[2] if len(r) > 2 else '')[:100])] += 1
for (k, why), n in reasons.most_common(15): out.append('* %s (%d): %s' % (k, n, why))
open('docs/port/bad_overrides.md', 'w').write(doc + '\n'.join(out) + '\n')
print('failed', len(failed), 'groups', len(by))
