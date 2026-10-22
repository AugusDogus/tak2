# usage: symeval.py FN [START_LINE [END_LINE]]
# Symbolic evaluator for straight-line PPC float code (agent C helper for big math functions).
# Follows the fall-through path only; counter loops (subic./bne) are executed N times; every other
# branch is reported and NOT taken. Prints stores to the stack frame as expressions over loads
# from other bases (named by register + offset) and earlier stack values.
import re, sys, subprocess

fn = sys.argv[1]
lo = int(sys.argv[2]) if len(sys.argv) > 2 else 0
hi = int(sys.argv[3]) if len(sys.argv) > 3 else 10**9
txt = subprocess.run(['python3', 'tools/match/fn.py', fn.replace('fn_', '')], capture_output=True, text=True).stdout
lines = []
for l in txt.splitlines():
    l = re.sub(r'^/\* [0-9A-F ]* \*/\t', '', l).strip()
    if l.startswith('##') or not l:
        continue
    lines.append(l)

# label -> line index
labels = {}
for i, l in enumerate(lines):
    m = re.match(r'(\.L_[0-9A-F]+):', l)
    if m:
        labels[m.group(1)] = i

TC = [0]
DEFS = {}
def T(expr, ln):
    TC[0] += 1
    n = 't%d' % TC[0]
    DEFS[n] = expr
    if lo <= ln <= hi:
        print('%5d    %s = %s' % (ln, n, expr))
    return n
R = {}      # register -> expression string
SP = {}     # stack offset -> expression
PTR = {}    # register -> ('sp', off) when it holds a stack address, or ('reg', name, off)
names = {}  # symbolic names for pointers: register at entry
for r in range(32):
    R['r%d' % r] = 'r%d0' % r
    R['f%d' % r] = 'f%d0' % r
PTR['r1'] = ('sp', 0)


def addr_of(reg, off):
    p = PTR.get(reg)
    if p and p[0] == 'sp':
        return ('sp', p[1] + off)
    if p and p[0] == 'sym':
        return ('sym', p[1], p[2] + off)
    return ('sym', R.get(reg, reg), off)


def load(reg, off):
    a = addr_of(reg, off)
    if a[0] == 'sp':
        return SP.get(a[1], 'sp[0x%x]' % a[1])
    return '%s[0x%x]' % (a[1], a[2])


def store(reg, off, val, ln):
    a = addr_of(reg, off)
    if a[0] == 'sp':
        SP[a[1]] = val
        if lo <= ln <= hi:
            print('%5d  sp[0x%x] = %s' % (ln, a[1], val))
    else:
        if lo <= ln <= hi:
            print('%5d  %s[0x%x] = %s' % (ln, a[1], a[2], val))


def par(s):
    return s if re.fullmatch(r'[\w\[\]\.\-x]+|\(.*\)', s) and '(' not in s[1:-1] or re.fullmatch(r'[\w\[\].\-x]+', s) else '(' + s + ')'


def num(x):
    return int(x, 0)

import os
CLOB = {}
for item in os.environ.get('CLOBBER', '').split(';'):
    if not item: continue
    ln_, ranges = item.split(':')
    L = []
    for r in ranges.split(','):
        if '-' in r:
            a, b = r.split('-'); L.append((int(a, 0), int(b, 0)))
        else:
            L.append((int(r, 0), int(r, 0)))
    CLOB[int(ln_)] = L
counters = {}
i = 0
steps = 0
while i < len(lines) and steps < 200000:
    l = lines[i]
    steps += 1
    ln = i + 1
    if re.match(r'\.L_[0-9A-F]+:', l):
        i += 1
        continue
    op, _, rest = l.partition(' ')
    args = [a.strip() for a in rest.split(',')] if rest else []
    show = lo <= ln <= hi
    def mem(a):
        m = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', a)
        if not m:
            m2 = re.match(r'([\w]+)@l\((r\d+)\)', a)
            return m2.group(1) + '@sym', m2.group(2)
        return num(m.group(1)), m.group(2)
    try:
        if op in ('lfs', 'lwz', 'lha', 'lhz', 'lbz'):
            off, base = mem(args[1])
            if isinstance(off, str) and off.endswith('@sym'):
                R[args[0]] = off[:-4]
                i += 1
                continue
            R[args[0]] = load(base, off)
            PTR.pop(args[0], None)
            mm_ = re.fullmatch(r'sp\+0x([0-9a-f]+)', R[args[0]])
            if mm_: PTR[args[0]] = ('sp', int(mm_.group(1), 16))
            if op != 'lfs' and op != 'lwz':
                R[args[0]] = '%s%s' % (op, '(' + R[args[0]] + ')')
        elif op in ('lfsu', 'lwzu'):   # update forms: load from base+off, then base += off
            off, base = mem(args[1])
            R[args[0]] = load(base, off)
            PTR.pop(args[0], None)
            p_ = PTR.get(base)
            if p_ and p_[0] == 'sp':
                PTR[base] = ('sp', p_[1] + off); R[base] = 'sp+0x%x' % (p_[1] + off)
            elif p_ and p_[0] == 'sym':
                PTR[base] = ('sym', p_[1], p_[2] + off); R[base] = '%s+0x%x' % (p_[1], p_[2] + off)
            else:
                PTR[base] = ('sym', R[base], off); R[base] = '%s+0x%x' % (R[base], off)
        elif op in ('stfs', 'stw', 'sth', 'stb'):
            off, base = mem(args[1])
            v = R[args[0]]
            store(base, off, v if op in ('stfs', 'stw') else '%s(%s)' % (op, v), ln)
        elif op == 'addi' and args[2].endswith('@l'):
            R[args[0]] = args[2][:-2]; PTR.pop(args[0], None)
        elif op == 'addi':
            rd, ra, imm = args[0], args[1], num(args[2])
            p = PTR.get(ra)
            if ra == 'r0':
                R[rd] = str(imm); PTR.pop(rd, None)
            elif p and p[0] == 'sp':
                PTR[rd] = ('sp', p[1] + imm); R[rd] = 'sp+0x%x' % (p[1] + imm)
            elif p and p[0] == 'sym':
                PTR[rd] = ('sym', p[1], p[2] + imm); R[rd] = '%s+0x%x' % (p[1], p[2] + imm)
            else:
                PTR[rd] = ('sym', R[ra], imm); R[rd] = '%s+0x%x' % (R[ra], imm)
        elif op == 'subi':
            rd, ra, imm = args[0], args[1], num(args[2])
            R[rd] = '(%s-%d)' % (R[ra], imm); PTR.pop(rd, None)
        elif op == 'mr':
            R[args[0]] = R[args[1]]
            if args[1] in PTR: PTR[args[0]] = PTR[args[1]]
            else: PTR.pop(args[0], None)
        elif op == 'li':
            R[args[0]] = str(num(args[1])); PTR.pop(args[0], None)
        elif op == 'fmr':
            R[args[0]] = R[args[1]]
        elif op == 'fneg':
            R[args[0]] = T('-' + R[args[1]], ln)
        elif op == 'fabs':
            R[args[0]] = T('abs(%s)' % R[args[1]], ln)
        elif op in ('fmuls', 'fmul'):
            R[args[0]] = T('%s * %s' % (R[args[1]], R[args[2]]), ln)
        elif op in ('fadds', 'fadd'):
            R[args[0]] = T('%s + %s' % (R[args[1]], R[args[2]]), ln)
        elif op in ('fsubs', 'fsub'):
            R[args[0]] = T('%s - %s' % (R[args[1]], R[args[2]]), ln)
        elif op in ('fdivs', 'fdiv'):
            R[args[0]] = T('%s / %s' % (R[args[1]], R[args[2]]), ln)
        elif op == 'fmadds':
            R[args[0]] = T('%s * %s + %s' % (R[args[1]], R[args[2]], R[args[3]]), ln)
        elif op == 'fmsubs':
            R[args[0]] = T('%s * %s - %s' % (R[args[1]], R[args[2]], R[args[3]]), ln)
        elif op == 'fnmsubs':
            R[args[0]] = T('-(%s * %s - %s)' % (R[args[1]], R[args[2]], R[args[3]]), ln)
        elif op == 'lis':
            R[args[0]] = args[1]; PTR.pop(args[0], None)
        elif op == 'subic.':
            R[args[0]] = '(%s-%d)' % (R[args[1]], num(args[2]))
            if re.fullmatch(r'-?\d+', R[args[1]]):
                R[args[0]] = str(int(R[args[1]]) - num(args[2]))
        elif op == 'bne':
            tgt = args[-1]
            if tgt in labels and labels[tgt] < i and re.fullmatch(r'-?\d+', R.get('r10', '')) is None:
                pass
            # counter loop: decided by the value of the register used by the previous subic.
            prev = lines[i - 1] if i else ''
            # find the subic. in the loop body
            body = lines[labels[tgt]:i] if tgt in labels and labels[tgt] < i else None
            if body is not None:
                sub = [b for b in body if b.startswith('subic.')]
                if sub:
                    reg = sub[0].split()[1].rstrip(',')
                    v = R[reg]
                    if re.fullmatch(r'-?\d+', v) and int(v) != 0:
                        i = labels[tgt]
                        continue
        elif op in ('beq', 'bne', 'ble', 'blt', 'bgt', 'bge', 'bso', 'bns', 'b'):
            if show:
                print('%5d  -- %s (not taken/analysed)' % (ln, l))
        elif op in ('bl', 'blrl'):
            if show:
                print('%5d  -- CALL %s  args r3=%s r4=%s r5=%s r6=%s r7=%s f1=%s f2=%s' % (ln, args[0] if args else '(virt)', R.get('r3'), R.get('r4'), R.get('r5'), R.get('r6'), R.get('r7'), R.get('f1'), R.get('f2')))
            R['r3'] = 'ret%d' % ln; R['f1'] = 'fret%d' % ln
            for a_, b_ in CLOB.get(ln, []):
                for k_ in list(SP):
                    if a_ <= k_ <= b_: del SP[k_]
            PTR.pop('r3', None)
        elif op in ('fcmpu', 'cmpwi', 'cmplwi', 'cmpw', 'cror', 'mtlr', 'mflr', 'stmw', 'lmw', 'stfd', 'lfd', 'nop', 'crclr'):
            if show and op in ('fcmpu',):
                print('%5d  -- %s' % (ln, l))
        elif op in ('add', 'slwi', 'clrlwi', 'lbzx', 'lwzx', 'stwx', 'and', 'or', 'ori', 'nor', 'subf', 'mulli', 'lhz'):
            R[args[0]] = '%s(%s)' % (op, ','.join(R.get(a, a) for a in args[1:]))
            PTR.pop(args[0], None)
        else:
            if show:
                print('%5d  ?? %s' % (ln, l))
    except Exception as e:
        if show:
            print('%5d  !! %s  (%s)' % (ln, l, e))
    i += 1
