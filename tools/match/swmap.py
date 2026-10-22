# swmap.py ASM LABEL: case value -> target label for the compare tree starting at LABEL (or the
# instruction after LABEL's own load). Follows cmpwi/cmplwi rX, imm and conditional branches on
# cr0 for every compare constant +-1, stopping at the first instruction that is not a compare or
# a branch; prints the case groups and the default target. ASM is fn.py or annot.py output.
import re, sys
lines = [re.sub(r'^/\* [0-9A-F ]+ \*/\t', '', l).strip() for l in open(sys.argv[1])]
lines = [l for l in lines if l and not l.startswith('##')]
lab = {}
for i, l in enumerate(lines):
    if l.startswith('.L'): lab[l.rstrip(':')] = i
start = lab[sys.argv[2]]
consts = set()
def body(i):
    while lines[i].startswith('.L'): i += 1
    return i
def walk(v):
    i = start + 1; cr = None; steps = 0
    while steps < 200:
        steps += 1
        l = lines[i]
        if l.startswith('.L'): i += 1; continue
        if re.match(r'l(wz|hz|ha|bz) ', l) and cr is None: i += 1; continue   # the switch value load(s)
        m = re.match(r'cmp(l?)wi (?:cr0, )?r\d+, (-?0x[0-9a-f]+|-?\d+)$', l)
        if m:
            k = int(m.group(2), 0); consts.add(k)
            a, b = (v & 0xffffffff, k & 0xffffffff) if m.group(1) else (v, k)
            cr = (a < b, a > b, a == b); i += 1; continue
        m = re.match(r'(b|beq|bne|bgt|blt|bge|ble) (\.L_\w+)$', l)
        if m:
            op, t = m.groups(); lt, gt, eq = cr if cr else (0, 0, 0)
            take = {'b': 1, 'beq': eq, 'bne': not eq, 'bgt': gt, 'blt': lt, 'bge': not lt, 'ble': not gt}[op]
            i = lab[t] if take else i + 1; continue
        # first non-compare instruction: report the label of this block
        j = i
        while j >= 0 and not lines[j].startswith('.L'): j -= 1
        return lines[j].rstrip(':') if j >= 0 else '?', i
    return '?', i
walk(0)   # collect constants
for _ in range(3):
    for k in list(consts):
        for d in (-1, 0, 1): walk(k + d)
res = {}
for k in sorted({c + d for c in consts for d in (-1, 0, 1)}):
    res.setdefault(walk(k)[0], []).append(k)
dflt = walk(-0x7fffffff)[0]
for t, ks in sorted(res.items(), key=lambda x: x[1][0]):
    print('%-14s %s%s' % (t, ' '.join(hex(k) if k >= 0 else str(k) for k in ks), '   (default)' if t == dflt else ''))
