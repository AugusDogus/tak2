# usage: sym2cpp.py SYMFILE FIRST_LINE LAST_LINE  -> C++ statements for the straight-line arithmetic
# in a symeval.py dump (agent C, fn_801B3174). Stack slots become S[offset/4]; tN temporaries become
# `float tN`; `r60[...]` -> n[...], `r50[...]` -> p0[...]. CALL lines become `// CALL <line>` markers.
import re, sys
f, lo, hi = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
KNOWN = {'t32': 'vt0', 't33': 'vt1', 't34': 'vt2'}   # defined by hand before the generated part
def slot(base, off):
    return 'S[%d]' % ((base + off) // 4)
def conv(e):
    e = re.sub(r'sp\+(0x[0-9a-f]+)\[(0x[0-9a-f]+)\]', lambda m: slot(int(m.group(1), 16), int(m.group(2), 16)), e)
    e = re.sub(r'sp\[(0x[0-9a-f]+)\]', lambda m: slot(0, int(m.group(1), 16)), e)
    e = re.sub(r'r60\[(0x[0-9a-f]+)\]', lambda m: 'N[%d]' % (int(m.group(1), 16) // 4), e)
    e = re.sub(r'r50\[(0x[0-9a-f]+)\]', lambda m: 'P[%d]' % (int(m.group(1), 16) // 4), e)
    e = re.sub(r'\bt(\d+)\b', lambda m: KNOWN.get('t' + m.group(1), 't' + m.group(1)), e)
    e = re.sub(r'\blbl_(\w+)\b', lambda m: 'lbl_%s[0]' % m.group(1), e)
    return e
out = []
for l in open(f):
    m = re.match(r'\s*(\d+)\s+(.*)$', l.rstrip())
    if not m: continue
    ln = int(m.group(1)); body = m.group(2)
    if ln < lo or ln > hi: continue
    if body.startswith('-- CALL'):
        out.append('    // CALL %d' % ln); continue
    if body.startswith('--') or body.startswith('??') or body.startswith('!!'):
        continue
    mm = re.match(r't(\d+) = (.*)$', body)
    if mm:
        out.append('    float t%s = %s;' % (mm.group(1), conv(mm.group(2)))); continue
    mm = re.match(r'(sp\+0x[0-9a-f]+\[0x[0-9a-f]+\]|sp\[0x[0-9a-f]+\]) = (.*)$', body)
    if mm:
        rhs = mm.group(2)
        if rhs.startswith('sp+') and '[' not in rhs: continue    # pointer spill
        if re.match(r'r\d', rhs): continue
        out.append('    %s = %s;' % (conv(mm.group(1)), conv(rhs))); continue
    out.append('    // ?? ' + body)
print('\n'.join(out))
