#!/usr/bin/env python3
"""retlive.py [--all] [FN...]: find decompiled units whose declared return type hides a value the callers use.

Whole-program analysis of the dtk asm (build/G2FE78/asm):
  * live_out(f, reg): some caller reads r3 (or f1) after `bl f` before writing it (through later calls whose
    callee reads the register on entry, and through the caller's own return when its result is live);
  * exit kinds of the register at every blr of f: ARG (never written: the first argument flows out),
    CALL:g (result of the last call), SET (computed).
A unit declared `void` whose r3/f1 is live in a direct caller is reported: the host build of that unit returns
nothing, so the caller continues with garbage (port: fn_801C02A8, fn_80273668, fn_802EE134).
Indirect callers (vtables, callbacks) cannot be seen; functions with no direct caller are listed with --all as 'indirect'.
--args: the mirror image for parameters - units whose original reads an argument register (r3..r10, f1..f8) on entry that the definition does
not declare, typically a forwarder that lets r4 / f1 pass through to its callee (`void f(char* p) { g(p + 0x410); }` for g(q, a, dt)).
"""
import re, sys, glob, os

REG = re.compile(r'\b(r\d+|f\d+)\b')
NODEF = {'dcbf', 'dcbz', 'dcbst', 'dcbi', 'dcbt', 'dcbtst', 'icbi', 'tw', 'twi', 'mtmsr', 'nop', 'sync', 'isync', 'sc', 'rfi',
         'crxor', 'cror', 'crclr', 'crset', 'crand', 'crnor', 'creqv', 'crnot', 'crmove', 'crandc', 'crorc', 'crnand', 'mcrf', 'mtfsb0', 'mtfsb1',
         'mtfsfi', 'mcrfs', 'mcrxr'}
DESTUSE = {'rlwimi', 'insrwi', 'inslwi'}
CLOB = ['r0'] + ['r%d' % i for i in range(3, 13)] + ['f%d' % i for i in range(0, 14)]


def parse():
    fns = {}
    files = sorted(glob.glob('build/G2FE78/asm/game/*.s')) + sorted(glob.glob('build/G2FE78/asm/*.s')) + \
        sorted(glob.glob('build/G2FE78/asm/*/*.s'))
    for f in files:
        cur = None
        for line in open(f, errors='replace'):
            m = re.match(r'\.fn (\S+),', line)
            if m:
                cur = None if m.group(1) in fns else m.group(1)
                if cur: fns[cur] = []
                continue
            if cur is None: continue
            if line.startswith('.endfn'):
                cur = None; continue
            s = line.strip()
            m = re.match(r'(\.L_[0-9A-F]+):', s)
            if m:
                fns[cur].append(('label', m.group(1))); continue
            m = re.match(r'/\*.*?\*/\s*(\S+)\s*(.*)', s)
            if m:
                fns[cur].append((m.group(1), m.group(2).strip()))
    return fns


def defuse(op, args):
    """-> (defs, uses) register name sets"""
    base = op.rstrip('.+-')
    regs = REG.findall(re.sub(r'cr\d', '', args))
    if base in NODEF: return set(), set(regs)
    if base.startswith('st') and base not in ('stwcx',):
        d = set()
        if base.endswith('u') or base.endswith('ux'):
            m = re.search(r'\((r\d+)\)', args)
            if m: d.add(m.group(1))
            elif len(regs) > 1: d.add(regs[1])
        if base == 'stmw':
            n = int(regs[0][1:]); return d, set('r%d' % i for i in range(n, 32)) | set(regs[1:])
        return d, set(regs)
    if base.startswith('cmp') or base.startswith('fcmp') or base.startswith('mt'): return set(), set(regs)
    if base == 'lmw':
        n = int(regs[0][1:]); return set('r%d' % i for i in range(n, 32)), set(regs[1:])
    if not regs: return set(), set()
    d = {regs[0]}; u = set(regs[1:])
    if base in DESTUSE: u.add(regs[0])
    if (base.startswith('l') and (base.endswith('u') or base.endswith('ux'))) and base not in ('lmw',):
        m = re.search(r'\((r\d+)\)', args)
        if m: d.add(m.group(1))
    return d, u


class Fn:
    def __init__(self, name, items):
        self.name = name
        self.ins = []; lab = {}
        for it in items:
            if it[0] == 'label': lab[it[1]] = len(self.ins)
            else: self.ins.append(it)
        n = len(self.ins)
        self.succ = [[] for _ in range(n)]; self.call = [None] * n; self.ret = [False] * n; self.du = [None] * n
        alll = sorted(set(lab.values()))
        for i, (op, args) in enumerate(self.ins):
            b = op.rstrip('+-')
            nxt = [i + 1] if i + 1 < n else []
            tgt = args.split(',')[-1].strip() if args else ''
            self.du[i] = (set(), set())
            if b in ('bl', 'bla'):
                self.call[i] = tgt; self.succ[i] = nxt
            elif b in ('blrl', 'bctrl'):
                self.call[i] = '?'; self.succ[i] = nxt
            elif b == 'blr':
                self.ret[i] = True
            elif b == 'b':
                if tgt in lab: self.succ[i] = [lab[tgt]]
                else: self.call[i] = tgt; self.ret[i] = True          # tail call
            elif b == 'bctr':
                self.succ[i] = [x for x in alll if x < n]
            elif re.match(r'b(d?n?z?)?(eq|ne|lt|gt|le|ge|so|ns|un|nu)?lr$', b) and b.endswith('lr'):
                self.ret[i] = True; self.succ[i] = nxt
            elif b.endswith('ctr') and b.startswith('b'):
                self.succ[i] = nxt + [x for x in alll if x < n]
            elif b.startswith('b') and tgt in lab:
                self.succ[i] = nxt + [lab[tgt]]
            else:
                self.du[i] = defuse(op, args); self.succ[i] = nxt
        # variadic (va_start saves every argument register near the entry): its entry reads say nothing about what the caller passes
        self.variadic = len(set(re.findall(r'stfd f([1-8]),', ' '.join('%s %s' % x for x in self.ins[:40])))) >= 6
        self.pred = [[] for _ in range(n)]
        for i in range(n):
            for s in self.succ[i]: self.pred[s].append(i)
        self.callsites = [i for i in range(n) if self.call[i]]

    def live_before(self, reg, live_in, live_out_self):
        """backward liveness of reg; returns list L where L[i] = reg live before instruction i"""
        n = len(self.ins); after = [False] * n; before = [False] * n
        changed = True
        while changed:
            changed = False
            for i in range(n - 1, -1, -1):
                a = any(before[s] for s in self.succ[i])
                if self.ret[i] and self.call[i] is None: a = a or live_out_self
                c = self.call[i]
                if c:
                    # unknown (indirect) callee: assume it takes r3 (this / first argument) but no float argument
                    bfr = live_in.get(c, reg == 'r3' and SOFT)
                    if c in VARIADIC and reg != 'r3': bfr = False
                else:
                    d, u = self.du[i]
                    bfr = (reg in u) or (a and reg not in d)
                if a != after[i] or bfr != before[i]:
                    after[i] = a; before[i] = bfr; changed = True
        return before, after

    def exit_kinds(self, reg):
        n = len(self.ins); st = [set() for _ in range(n)]; out = [set() for _ in range(n)]
        kinds = set(); work = list(range(n))
        if n: st[0] = {'ARG'}
        changed = True
        while changed:
            changed = False
            for i in range(n):
                s = set(st[i]) if i == 0 else set()
                for p in self.pred[i]: s |= out[p]
                c = self.call[i]
                if c: o = {'CALL:' + c}
                elif reg in self.du[i][0]: o = {'SET'}
                else: o = s
                if s != st[i] or o != out[i]:
                    st[i] = s; out[i] = o; changed = True
        for i in range(n):
            if self.ret[i]: kinds |= (out[i] if self.call[i] else st[i])
        return kinds


SOFT = '--soft' in sys.argv   # --soft: also count an indirect call as a reader of r3 (false positives: argument-less hooks)


_FNS = None
VARIADIC = set()
def all_fns():
    global _FNS
    if _FNS is None:
        _FNS = {k: Fn(k, v) for k, v in parse().items()}
        VARIADIC.update(k for k, f in _FNS.items() if f.variadic)
    return _FNS


def analyse(reg):
    fns = all_fns()
    live_in = {k: False for k in fns}; live_out = {k: False for k in fns}
    callers = {}
    for f in fns.values():
        for i in f.callsites:
            callers.setdefault(f.call[i], []).append((f.name, i))
    for _ in range(60):
        ch = False
        res = {}
        for f in fns.values():
            # f1: no propagation through returns (too many int functions leave f1 untouched); direct reads only
            before, after = f.live_before(reg, live_in, live_out[f.name] and reg == 'r3')
            res[f.name] = after
            v = bool(before and before[0])
            if v != live_in[f.name]: live_in[f.name] = v; ch = True
        for f in fns.values():
            v = False
            for (cn, i) in callers.get(f.name, []):
                cf = fns[cn]
                if cf.ret[i]: v = v or (live_out[cn] and reg == 'r3')
                else: v = v or res[cn][i]
            if v != live_out[f.name]: live_out[f.name] = v; ch = True
        if not ch: break
    return fns, live_in, live_out, callers


def decl(fn):
    p = 'src/game/%s.cpp' % fn
    if not os.path.exists(p): return None
    t = open(p).read()
    m = re.search(r'(?m)^(?:extern\s+"C"\s+)?([A-Za-z_][\w \*]*?)\s*\b%s\s*\(' % fn, re.sub(r'(?s)extern\s+"C"\s*\{.*?\n\}', '', t))
    if not m:
        m = re.search(r'([A-Za-z_][\w \*]*?)\s*\b%s\s*\([^;{]*\)\s*(?://[^\n]*)?\s*\{' % fn, t)
    return m.group(1).strip() if m else '?'


def params(fn):
    """(int register count, float register count) of the unit's definition, or None (variadic / not found)"""
    p = 'src/game/%s.cpp' % fn
    if not os.path.exists(p): return None
    t = re.sub(r'//[^\n]*', '', open(p).read())
    m = None
    for m in re.finditer(r'([A-Za-z_][\w \*]*?)\s*\b%s\s*\(((?:[^()]|\([^()]*\))*)\)\s*\{' % fn, t): pass
    if not m: return None
    ret, args = m.group(1), m.group(2).strip()
    BUILTIN = {'void', 'int', 'char', 'short', 'long', 'unsigned', 'signed', 'float', 'double', 'bool', 'S8', 'U8', 'S16', 'U16', 'S32', 'U32', 'F32', 'F64', 'const', 'static', 'inline', 'extern'}
    ni = nf = 0
    rt = re.sub(r'\b(static|inline|extern|const)\b', '', ret).strip()
    if rt and '*' not in rt and not (set(rt.split()) <= BUILTIN): ni += 1          # struct returned by value: hidden result pointer in r3
    if args in ('', 'void'): return ni, nf
    if '...' in args: return None
    for a in args.split(','):
        a = a.strip()
        if '(' in a or '*' in a or '&' in a or '[' in a: ni += 1; continue
        ty = [w for w in re.findall(r'[A-Za-z_]\w*', a)]
        if 'float' in ty or 'double' in ty or 'F32' in ty or 'F64' in ty: nf += 1
        else: ni += 1
    return ni, nf


def arg_audit(want):
    """units whose original reads an argument register the definition does not declare (the value passes through to a callee, or is used)"""
    global SOFT
    SOFT = False
    fns = all_fns()
    cands = [n for n in sorted(fns) if (not want or n in want) and os.path.exists('src/game/%s.cpp' % n)]
    live = {}
    for reg in ['r%d' % i for i in range(3, 11)] + ['f%d' % i for i in range(1, 9)]:
        live[reg] = analyse(reg)[1]
    for n in cands:
        pr = params(n)
        if pr is None or fns[n].variadic: continue
        ni, nf = pr
        xi = [r for i, r in enumerate('r%d' % k for k in range(3, 11)) if i >= ni and live[r][n]]
        xf = [r for i, r in enumerate('f%d' % k for k in range(1, 9)) if i >= nf and live['f%d' % (i + 1)][n]]
        if xi or xf: print('%s\tUNDECLARED-ARG\tdeclared %d int %d float\tlive-in %s' % (n, ni, nf, ' '.join(xi + xf)))


if __name__ == '__main__':
    a = sys.argv[1:]; show_all = '--all' in a; want = [x for x in a if x.startswith('fn_')]
    if '--args' in a:
        arg_audit(want); sys.exit(0)
    fr, li_r, lo_r, callers = analyse('r3')
    ff, li_f, lo_f, _ = analyse('f1')
    for name in sorted(fr):
        if want and name not in want: continue
        d = decl(name)
        if d is None: continue
        rk = sorted(fr[name].exit_kinds('r3')); fk = sorted(ff[name].exit_kinds('f1'))
        nc = len(callers.get(name, []))
        isvoid = re.sub(r'\b(static|inline|extern)\b', '', d).strip() == 'void'
        flag = ''
        if isvoid and lo_r[name]: flag = 'VOID-R3-LIVE'
        elif isvoid and lo_f[name]: flag = 'VOID-F1-LIVE'
        elif not isvoid and lo_f[name] and not re.search(r'\b(float|double|F32|F64)\b', d): flag = 'INT-F1-LIVE'   # declared int/pointer, callers read f1
        elif isvoid and nc == 0 and show_all: flag = 'indirect'
        if flag or want:
            print('%s\t%s\t%s\tcallers=%d\tr3=%s\tf1=%s\tlive r3=%s f1=%s' % (name, flag, d, nc, ','.join(rk), ','.join(fk), lo_r[name], lo_f[name]))
