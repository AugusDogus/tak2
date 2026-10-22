# symfp.py ASMFILE [--in rN] [--out rN]: turn straight-line float code (lfs/stfs/fmuls/fmadds/fmsubs/
# fnmadds/fnmsubs/fadds/fsubs/fdivs/fmr) into C statements, one per instruction, in the original
# order. Loads through the input base register become `m[i]`, stores through the output base
# `d[i]`, labels lbl_X are read as extern constants (lbl_X[0]). Feed it the asm with the branches
# and prologue removed and add the control flow by hand. Used for fn_8020E088 (4x4 inverse): an
# Equivalent unit written this way rounds every fused operation like the original and keeps
# the load/store order (in-place calls).
import re, sys
args = sys.argv[1:]
src = args[0]
inb = args[args.index('--in') + 1] if '--in' in args else 'r11'
outb = args[args.index('--out') + 1] if '--out' in args else 'r4'
lines = [l.strip() for l in open(src) if l.strip() and not l.startswith('.')]
reg = {}; out = []; n = [0]
def new(expr):
    n[0] += 1; v = 't%d' % n[0]; out.append('    float %s = %s;' % (v, expr)); return v
for l in lines:
    m = re.match(r'(\w+)\.?\s*(.*)', l)
    op = m.group(1); a = [x.strip() for x in m.group(2).split(',')] if m.group(2) else []
    if op == 'lfs':
        mm = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', a[1])
        if mm and mm.group(2) == inb: reg[a[0]] = new('m[%d]' % (int(mm.group(1), 0) // 4))
        else:
            c = re.match(r'(lbl_\w+)@l', a[1]); reg[a[0]] = (c.group(1) + '[0]') if c else '/*%s*/' % a[1]
    elif op == 'stfs':
        mm = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', a[1])
        out.append('    %s[%d] = %s;' % ('d' if mm.group(2) == outb else mm.group(2), int(mm.group(1), 0) // 4, reg[a[0]]))
    elif op == 'fmuls': reg[a[0]] = new('%s * %s' % (reg[a[1]], reg[a[2]]))
    elif op == 'fmadds': reg[a[0]] = new('%s * %s + %s' % (reg[a[1]], reg[a[2]], reg[a[3]]))
    elif op == 'fmsubs': reg[a[0]] = new('%s * %s - %s' % (reg[a[1]], reg[a[2]], reg[a[3]]))
    elif op == 'fnmadds': reg[a[0]] = new('-(%s * %s + %s)' % (reg[a[1]], reg[a[2]], reg[a[3]]))
    elif op == 'fnmsubs': reg[a[0]] = new('-(%s * %s - %s)' % (reg[a[1]], reg[a[2]], reg[a[3]]))
    elif op == 'fsubs': reg[a[0]] = new('%s - %s' % (reg[a[1]], reg[a[2]]))
    elif op == 'fadds': reg[a[0]] = new('%s + %s' % (reg[a[1]], reg[a[2]]))
    elif op == 'fdivs': reg[a[0]] = new('%s / %s' % (reg[a[1]], reg[a[2]]))
    elif op == 'fneg': reg[a[0]] = new('-%s' % reg[a[1]])
    elif op == 'fmr': reg[a[0]] = reg[a[1]]
    elif op == 'fcmpu': out.append('    // compare %s, %s' % (reg[a[1]], reg[a[2]]))
    else: out.append('    // %s' % l)
print('\n'.join(out))
