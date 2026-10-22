# usage: calltrace.py FN [START [END]]  -> block/call outline of a straight-line-ish function
# Prints labels, compare+branch lines, stores to non-stack memory and every call with its arguments
# resolved (symbols, constants, float constants named by their symbol).  Registers other than
# callee-saved ones are forgotten at labels.  Agent C helper for big UI/script functions.
import re, sys, subprocess
fn = sys.argv[1]
lo = int(sys.argv[2]) if len(sys.argv) > 2 else 0
hi = int(sys.argv[3]) if len(sys.argv) > 3 else 10**9
txt = subprocess.run(['python3', 'tools/match/fn.py', fn.replace('fn_', '')], capture_output=True, text=True).stdout
lines = []
for l in txt.splitlines():
    l = re.sub(r'^/\* [0-9A-F ]* \*/\t', '', l).strip()
    if l.startswith('##') or not l: continue
    lines.append(l)
class RD(dict):
    def __setitem__(self, k, v):
        FRESH.add(k)
        dict.__setitem__(self, k, v)
FRESH = set()
R = RD()
def reset(all_=False):
    for r in range(32):
        for p in 'rf':
            k = '%s%d' % (p, r)
            if all_ or not ((p == 'r' and r >= 14) or (p == 'f' and r >= 14)):
                R[k] = k + '?'
reset(True)
FRESH.clear()
TC = [0]
def T(expr):
    return '(' + expr + ')'
def val(x): return R.get(x, x)
def mem(a):
    m = re.match(r'(-?0x[0-9a-f]+|-?\d+|[\w@.]+)\((r\d+)\)', a)
    return m.group(1), m.group(2)
cmp_ = ''
for i, l in enumerate(lines):
    ln = i + 1
    show = lo <= ln <= hi
    if re.match(r'\.L_[0-9A-F]+:', l):
        reset()
        if show: print('%5d %s' % (ln, l))
        continue
    op, _, rest = l.partition(' ')
    a = [x.strip() for x in rest.split(',')] if rest else []
    try:
        if op in ('lis',):
            R[a[0]] = 'HI(%s)' % a[1]
        elif op == 'addi':
            if a[0] == a[1] and a[2].endswith('@l'):
                R[a[0]] = a[2][:-2]
            elif a[2].endswith('@l') and R[a[1]].startswith('HI('):
                R[a[0]] = a[2][:-2]
            elif a[1] == 'r1':
                R[a[0]] = '&sp[%s]' % a[2]
            elif a[1] == 'r0':
                R[a[0]] = a[2]
            else:
                R[a[0]] = T('%s + %s' % (val(a[1]), a[2]))
        elif op == 'addis':
            imm = int(a[2], 0) << 16
            R[a[0]] = T('%s + 0x%x' % (val(a[1]), imm))
        elif op == 'subi':
            R[a[0]] = T('%s - %s' % (val(a[1]), a[2]))
        elif op == 'li': R[a[0]] = a[1]
        elif op == 'mr' or op == 'fmr': R[a[0]] = val(a[1])
        elif op in ('lfs', 'lwz', 'lha', 'lhz', 'lbz', 'lfd'):
            off, base = mem(a[1])
            if off.endswith('@l') or '@sda21' in off:
                nm = off.split('@')[0]
                R[a[0]] = nm if op in ('lfs','lfd') or '@sda21' in off else '*' + nm
                if '@sda21' in off: R[a[0]] = nm
                elif op == 'lfs': R[a[0]] = nm
            else:
                R[a[0]] = '%s[%s]' % (val(base), off) if op in ('lfs',) else '%s(%s[%s])' % (op, val(base), off)
        elif op in ('stfs', 'stw', 'sth', 'stb', 'stfd'):
            off, base = mem(a[1])
            if base != 'r1' and show:
                nm = off.split('@')[0] if ('@' in off) else '%s[%s]' % (val(base), off)
                print('%5d      %s = %s' % (ln, nm, val(a[0])))
        elif op in ('fmuls', 'fmul'): R[a[0]] = T('%s * %s' % (val(a[1]), val(a[2])))
        elif op in ('fadds','fadd'): R[a[0]] = T('%s + %s' % (val(a[1]), val(a[2])))
        elif op in ('fsubs','fsub'): R[a[0]] = T('%s - %s' % (val(a[1]), val(a[2])))
        elif op in ('fdivs','fdiv'): R[a[0]] = T('%s / %s' % (val(a[1]), val(a[2])))
        elif op == 'fmadds': R[a[0]] = T('%s * %s + %s' % (val(a[1]), val(a[2]), val(a[3])))
        elif op == 'fmsubs': R[a[0]] = T('%s * %s - %s' % (val(a[1]), val(a[2]), val(a[3])))
        elif op == 'fneg': R[a[0]] = '-' + val(a[1])
        elif op in ('cmpwi', 'cmplwi', 'cmpw', 'cmplw'):
            cmp_ = '%s %s' % (val(a[-2] if len(a)>2 and a[0].startswith('cr') else a[0]), a[-1] if not a[-1].startswith('r') else val(a[-1]))
            if len(a) == 2: cmp_ = '%s ? %s' % (val(a[0]), val(a[1]))
        elif op == 'fcmpu':
            cmp_ = '%s ? %s' % (val(a[-2]), val(a[-1]))
        elif op in ('beq','bne','blt','ble','bgt','bge','bso','bns','b'):
            if show: print('%5d      %s [%s]' % (ln, l, cmp_))
        elif op in ('bl',):
            args = ', '.join(val(x) for x in ['r3','r4','r5','r6','r7','r8'] if x in FRESH)
            fl = ', '.join('%s=%s' % (x, val(x)) for x in ['f1','f2','f3','f4','f5'] if x in FRESH)
            if show: print('%5d  CALL %s(%s) %s' % (ln, a[0], args, fl))
            FRESH.clear()
            R['r3'] = 'ret%d' % ln; R['f1'] = 'fret%d' % ln
            FRESH.clear()
            for k in ('r4','r5','r6','r7','r8','r9','r10','f2','f3','f4','f5'): dict.__setitem__(R, k, k+'?')
        elif op == 'blrl':
            args = ', '.join(val(x) for x in ['r4','r5','r6','r7','r8'] if x in FRESH)
            fl = ', '.join('%s=%s' % (x, val(x)) for x in ['f1','f2','f3','f4','f5'] if x in FRESH)
            if show: print('%5d  VCALL (this=%s) args(%s) %s' % (ln, val('r3'), args, fl))
            FRESH.clear()
            R['r3'] = 'ret%d' % ln; R['f1'] = 'fret%d' % ln
            FRESH.clear()
            for k in ('r4','r5','r6','r7','r8','r9','r10','f2','f3','f4','f5'): dict.__setitem__(R, k, k+'?')
        elif op in ('add','slwi','clrlwi','mulli','subf','ori','or','and','xori','extsh','srawi','rlwinm'):
            R[a[0]] = '%s(%s)' % (op, ','.join(val(x) for x in a[1:]))
    except Exception as e:
        if show: print('%5d  !! %s (%s)' % (ln, l, e))
