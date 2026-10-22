# Minimal PPC (text asm) interpreter for straight-line float code, agent C verification helper.
# usage as module: Emu(lines).run(handlers, regs) ; handlers: {call_line: fn(emu)}.
import re, struct, math

def f32(x):
    try:
        return struct.unpack('>f', struct.pack('>f', x))[0]
    except OverflowError:
        return math.copysign(float('inf'), x)

def f2b(x): return struct.unpack('>I', struct.pack('>f', x))[0]
def b2f(b): return struct.unpack('>f', struct.pack('>I', b & 0xffffffff))[0]

class Emu:
    def __init__(self, lines):
        self.lines = lines
        self.labels = {}
        for i, l in enumerate(lines):
            m = re.match(r'(\.L_[0-9A-F]+):', l)
            if m: self.labels[m.group(1)] = i
        self.r = [0] * 32
        self.f = [0.0] * 32
        self.mem = {}
        self.cr = {'lt': 0, 'gt': 0, 'eq': 0, 'un': 0}
        self.ca = 0
    # memory (byte addressed words, aligned 4)
    def rd(self, a):
        return self.mem.get(a & ~3, 0)
    def wr(self, a, v):
        self.mem[a & ~3] = v & 0xffffffff
    def rdf(self, a): return b2f(self.rd(a))
    def wrf(self, a, x): self.wr(a, f2b(f32(x)))
    syms = {}
    def ea(self, s):
        m2 = re.match(r'(\w+)@l\(r(\d+)\)', s)
        if m2: return self.r[int(m2.group(2))]
        m = re.match(r'(-?0x[0-9a-f]+|-?\d+)\(r(\d+)\)', s)
        off = int(m.group(1), 0); reg = int(m.group(2))
        return (self.r[reg] if reg else 0) + off if reg != 0 else off
    def run(self, handlers, maxsteps=1000000):
        i = 0; steps = 0
        L = self.lines
        while i < len(L) and steps < maxsteps:
            steps += 1
            l = L[i]; ln = i + 1
            if re.match(r'\.L_[0-9A-F]+:', l): i += 1; continue
            op, _, rest = l.partition(' ')
            a = [x.strip() for x in rest.split(',')] if rest else []
            R = self.r; Fr = self.f
            def reg(x): return int(x[1:])
            if op == 'stwu':
                m = re.match(r'(-?0x[0-9a-f]+)\(r(\d+)\)', a[1]); off = int(m.group(1), 0)
                R[1] = (R[1] + off) & 0xffffffff; self.wr(R[1], R[reg(a[0])])
            elif op in ('mflr', 'mtlr', 'stmw', 'lmw', 'cmpwi', 'cror', 'mtctr'):
                if op == 'cmpwi':
                    v = R[reg(a[0])]; v = v - (1 << 32) if v >= 1 << 31 else v; imm = int(a[1], 0)
                    self.cr = {'lt': int(v < imm), 'gt': int(v > imm), 'eq': int(v == imm), 'un': 0}
            elif op == 'stfd':
                ea = self.ea(a[1]); x = Fr[reg(a[0])]; b = struct.unpack('>Q', struct.pack('>d', x))[0]
                self.wr(ea, b >> 32); self.wr(ea + 4, b & 0xffffffff)
            elif op == 'lfd':
                ea = self.ea(a[1]); b = (self.rd(ea) << 32) | self.rd(ea + 4)
                Fr[reg(a[0])] = struct.unpack('>d', struct.pack('>Q', b))[0]
            elif op == 'lfs': Fr[reg(a[0])] = self.rdf(self.ea(a[1]))
            elif op == 'stfs': self.wrf(self.ea(a[1]), Fr[reg(a[0])])
            elif op == 'lwz': R[reg(a[0])] = self.rd(self.ea(a[1]))
            elif op == 'stw': self.wr(self.ea(a[1]), R[reg(a[0])])
            elif op == 'lha':
                v = (self.rd(self.ea(a[1])) >> 16) & 0xffff; R[reg(a[0])] = v - 0x10000 if v & 0x8000 else v
            elif op == 'fmuls': Fr[reg(a[0])] = f32(Fr[reg(a[1])] * Fr[reg(a[2])])
            elif op == 'fadds': Fr[reg(a[0])] = f32(Fr[reg(a[1])] + Fr[reg(a[2])])
            elif op == 'fsubs': Fr[reg(a[0])] = f32(Fr[reg(a[1])] - Fr[reg(a[2])])
            elif op == 'fdivs': Fr[reg(a[0])] = f32(Fr[reg(a[1])] / Fr[reg(a[2])])
            elif op == 'fmadds': Fr[reg(a[0])] = f32(Fr[reg(a[1])] * Fr[reg(a[2])] + Fr[reg(a[3])])
            elif op == 'fmsubs': Fr[reg(a[0])] = f32(Fr[reg(a[1])] * Fr[reg(a[2])] - Fr[reg(a[3])])
            elif op == 'fneg': Fr[reg(a[0])] = -Fr[reg(a[1])]
            elif op == 'fmr': Fr[reg(a[0])] = Fr[reg(a[1])]
            elif op == 'fcmpu':
                x, y = Fr[reg(a[1])], Fr[reg(a[2])]
                self.cr = {'lt': int(x < y), 'gt': int(x > y), 'eq': int(x == y), 'un': 0}
            elif op == 'addi':
                imm = 0 if a[2].endswith('@l') else int(a[2], 0)
                R[reg(a[0])] = ((R[reg(a[1])] if reg(a[1]) else 0) + imm) & 0xffffffff
            elif op == 'subi': R[reg(a[0])] = (R[reg(a[1])] - int(a[2], 0)) & 0xffffffff
            elif op == 'li': R[reg(a[0])] = int(a[1], 0) & 0xffffffff
            elif op == 'lis':
                if a[1].startswith(('lbl_', 'fn_')): R[reg(a[0])] = self.syms.get(re.sub(r'@ha$', '', a[1]), 0)
                else: R[reg(a[0])] = (int(a[1], 0) << 16) & 0xffffffff
            elif op == 'mr': R[reg(a[0])] = R[reg(a[1])]
            elif op == 'add': R[reg(a[0])] = (R[reg(a[1])] + R[reg(a[2])]) & 0xffffffff
            elif op == 'clrlwi': R[reg(a[0])] = R[reg(a[1])] & ((1 << (32 - int(a[2]))) - 1)
            elif op == 'subic.':
                v = R[reg(a[1])]; res = (v - int(a[2], 0)) & 0xffffffff; R[reg(a[0])] = res
                self.cr = {'lt': int(res >> 31), 'gt': int(res != 0 and not res >> 31), 'eq': int(res == 0), 'un': 0}
            elif op == 'bne':
                if not self.cr['eq']: i = self.labels[a[0]]; continue
            elif op == 'bso':
                if self.cr['un']: i = self.labels[a[0]]; continue
            elif op == 'blr': return 'ret'
            elif op in ('bl', 'blrl'):
                h = handlers.get(ln)
                if h is None: raise RuntimeError('no handler for call at line %d (%s)' % (ln, l))
                h(self)
            else:
                raise RuntimeError('unhandled %s' % l)
            # cror un,eq,gt  (the only use): handled below by peeking
            if op == 'fcmpu' and i + 1 < len(L) and L[i + 1].startswith('cror'):
                self.cr['un'] = int(self.cr['eq'] or self.cr['gt']); i += 1
            i += 1
        return 'end'
