# dolemu.py - whole-program PowerPC (Gekko, no paired singles yet) interpreter that runs main.dol itself.
# Used by the port work to trace the boot path (every function reached, direct and virtual) with the
# Dolphin SDK replaced by high-level stubs (HLE). Not a Dolphin replacement: no interrupts, no MMU, no threads.
#
#   Emu(dol_path)           load sections, zero bss
#   emu.hle[addr] = fn(emu) replace a function: fn reads r3.. and sets r3; the emulator then returns to LR
#   emu.run(entry, max_steps, stop=callable)
#   emu.calls               ordered list of Call(target, caller_pc, kind) records (every call/tail jump)
import struct, math, re, bisect, os, sys

M32 = 0xffffffff
MEM_BASE = 0x80000000
MEM_SIZE = 0x01800000   # 24 MB MEM1
VM_BASE = 0x7E000000    # the game maps a 12 MB virtual-memory heap here (Dolphin SDK VM library, ARAM-backed)
VM_SIZE = 0x00C00000


def f32(x):
    try:
        return struct.unpack('>f', struct.pack('>f', x))[0]
    except OverflowError:
        return math.copysign(float('inf'), x)


def s16(v): return v - 0x10000 if v & 0x8000 else v
def s32(v): return v - 0x100000000 if v & 0x80000000 else v


def rotl(v, n):
    n &= 31
    return ((v << n) | (v >> (32 - n))) & M32 if n else v


def mask(mb, me):
    if mb <= me:
        return ((M32 >> mb) & (M32 << (31 - me))) & M32
    return ((M32 >> mb) | (M32 << (31 - me))) & M32


class Halt(Exception):
    pass


class Call:
    __slots__ = ('target', 'caller', 'kind', 'step', 'depth')

    def __init__(self, target, caller, kind, step, depth):
        self.target, self.caller, self.kind, self.step, self.depth = target, caller, kind, step, depth


class Emu:
    def __init__(self, dol, symbols=None):
        d = open(dol, 'rb').read()
        self.mem = bytearray(MEM_SIZE + VM_SIZE)
        self.lc = bytearray(0x4000)       # locked cache at 0xE0000000
        t = struct.unpack('>18I', d[0:72]); a = struct.unpack('>18I', d[72:144]); s = struct.unpack('>18I', d[144:216])
        self.sections = []
        for i in range(18):
            if s[i]:
                self.mem[a[i] - MEM_BASE:a[i] - MEM_BASE + s[i]] = d[t[i]:t[i] + s[i]]
                self.sections.append((a[i], s[i], i < 7))
        self.bss = struct.unpack('>2I', d[0xd8:0xe0])
        self.entry = struct.unpack('>I', d[0xe0:0xe4])[0]
        self.text = [(a, a + n) for a, n, code in self.sections if code]
        self.r = [0] * 32
        self.f = [0.0] * 32
        self.f1 = [0.0] * 32     # second paired-single slot (ps1)
        self.cr = 0
        self.xer = 0
        self.lr = 0
        self.ctr = 0
        self.msr = 0x2000
        self.spr = {}
        self.fpscr = 0
        self.pc = 0
        self.steps = 0
        self.hle = {}
        self.calls = []
        self.pc_override = None
        self.mw = set()
        self.mmio_hook = None
        self.wr_hook = None
        self.call_hook = None
        self.stack = []
        self.depth = 0
        self.fstarts = []
        self.fname = {}
        self.fsize = {}
        self.record_calls = True
        self.hwlog = []
        self.mmio = {}
        if symbols:
            self.load_symbols(symbols)
        self.trace_pc = None

    # ---- symbols ----
    def load_symbols(self, path):
        starts = []
        for l in open(path):
            m = re.match(r'(\S+) = \.[A-Za-z0-9.]+:0x([0-9A-Fa-f]+);(.*)', l)
            if not m: continue
            nm, ad, rest = m.group(1), int(m.group(2), 16), m.group(3)
            self.fname.setdefault(ad, nm)
            if 'type:function' in rest:
                starts.append(ad)
                sz = re.search(r'size:0x([0-9A-Fa-f]+)', rest)
                self.fsize[ad] = int(sz.group(1), 16) if sz else 0
        self.fstarts = sorted(set(starts))
        self.fset = set(self.fstarts)
        self.sym_by_name = {v: k for k, v in self.fname.items()}

    def func_of(self, pc):
        i = bisect.bisect_right(self.fstarts, pc) - 1
        return self.fstarts[i] if i >= 0 else 0

    def name(self, a):
        return self.fname.get(a, 'fn_%08X' % a)

    # ---- memory ----
    def _idx(self, a):
        a &= M32
        top = a >> 28
        if top == 0x8 or top == 0xC:
            i = a & 0x0fffffff
            if i < MEM_SIZE: return i
            return None
        if VM_BASE <= a < VM_BASE + VM_SIZE:
            return MEM_SIZE + a - VM_BASE
        if a < MEM_SIZE: return a
        return None

    def rb(self, a):
        i = self._idx(a)
        if i is None:
            if (a & M32) >= 0xE0000000 and (a & M32) < 0xE0004000: return self.lc[a & 0x3fff]
            return self.mmio_rd(a, 1)
        return self.mem[i]

    def rh(self, a):
        i = self._idx(a)
        if i is None: return self.mmio_rd(a, 2)
        return (self.mem[i] << 8) | self.mem[i + 1]

    def rw(self, a):
        i = self._idx(a)
        if i is None:
            if (a & M32) >= 0xE0000000 and (a & M32) < 0xE0004000:
                j = a & 0x3fff
                return struct.unpack('>I', self.lc[j:j + 4])[0]
            return self.mmio_rd(a, 4)
        return (self.mem[i] << 24) | (self.mem[i + 1] << 16) | (self.mem[i + 2] << 8) | self.mem[i + 3]

    def wb(self, a, v):
        if self.wr_hook: self.wr_hook(a, 1, v)
        i = self._idx(a)
        if i is None:
            if (a & M32) >= 0xE0000000 and (a & M32) < 0xE0004000: self.lc[a & 0x3fff] = v & 0xff; return
            return self.mmio_wr(a, 1, v)
        self.mem[i] = v & 0xff

    def wh(self, a, v):
        if self.wr_hook: self.wr_hook(a, 2, v)
        i = self._idx(a)
        if i is None: return self.mmio_wr(a, 2, v)
        self.mem[i] = (v >> 8) & 0xff; self.mem[i + 1] = v & 0xff

    def ww(self, a, v):
        if self.wr_hook: self.wr_hook(a, 4, v)
        if self.mw and (a & M32 & ~3) in self.mw:
            print('MEMWATCH write %08X <- %08X at pc %08X (fn %s) lr %08X' % (a & M32, v & M32, self.pc, self.name(self.func_of(self.pc)), self.lr))
        i = self._idx(a)
        if i is None:
            if (a & M32) >= 0xE0000000 and (a & M32) < 0xE0004000:
                j = a & 0x3fff; self.lc[j:j + 4] = struct.pack('>I', v & M32); return
            return self.mmio_wr(a, 4, v)
        self.mem[i:i + 4] = struct.pack('>I', v & M32)

    def mmio_rd(self, a, n):
        a &= M32
        if a >= 0xCC000000 or 0x0C000000 <= a < 0x0D000000:
            v = self.mmio.get(a, 0)
            return v
        raise Halt('bad read %08X at pc %08X' % (a, self.pc))

    def mmio_wr(self, a, n, v):
        a &= M32
        if a >= 0xCC000000 or 0x0C000000 <= a < 0x0D000000:
            self.mmio[a] = v
            if self.mmio_hook: self.mmio_hook(self.pc, a, n, v)
            return
        raise Halt('bad write %08X at pc %08X' % (a, self.pc))

    def rd(self, a, n):
        return {1: self.rb, 2: self.rh, 4: self.rw}[n](a)

    def rdf32(self, a): return struct.unpack('>f', struct.pack('>I', self.rw(a)))[0]
    def rdf64(self, a): return struct.unpack('>d', struct.pack('>II', self.rw(a), self.rw(a + 4)))[0]

    def wrf32(self, a, x): self.ww(a, struct.unpack('>I', struct.pack('>f', f32(x)))[0])

    def wrf64(self, a, x):
        hi, lo = struct.unpack('>II', struct.pack('>d', x))
        self.ww(a, hi); self.ww(a + 4, lo)

    def cstr(self, a, n=256):
        o = bytearray()
        while len(o) < n:
            b = self.rb(a + len(o))
            if b == 0: break
            o.append(b)
        return o.decode('latin1')

    def read_bytes(self, a, n):
        i = self._idx(a)
        return bytes(self.mem[i:i + n])

    def write_bytes(self, a, b):
        i = self._idx(a)
        self.mem[i:i + len(b)] = b

    # ---- cr helpers ----
    def crget(self, bit): return (self.cr >> (31 - bit)) & 1

    def crset(self, bit, v):
        m = 1 << (31 - bit)
        self.cr = (self.cr | m) if v else (self.cr & ~m)

    def setcr0(self, v):
        v &= M32
        c = 0
        sv = s32(v)
        c = 8 if sv < 0 else (4 if sv > 0 else 2)
        if self.xer & 0x80000000: c |= 1
        self.cr = (self.cr & 0x0fffffff) | (c << 28)

    def setcrf(self, f, lt, gt, eq, so=0):
        c = (8 if lt else 0) | (4 if gt else 0) | (2 if eq else 0) | (1 if so else 0)
        sh = (7 - f) * 4
        self.cr = (self.cr & ~(0xf << sh)) | (c << sh)

    # ---- calls ----
    def note_call(self, target, kind):
        if self.call_hook: self.call_hook(target, self.pc, kind)
        if self.record_calls:
            self.calls.append(Call(target, self.pc, kind, self.steps, self.depth))

    def do_hle(self, target):
        """Execute an HLE replacement for `target` as if called: returns when done (pc <- LR)."""
        fn = self.hle[target]
        r = fn(self)
        if r is not None:
            self.r[3] = r & M32
        return self.lr

    # ---- thread contexts ----
    def save_ctx(self):
        return {'r': list(self.r), 'f': list(self.f), 'f1': list(self.f1), 'cr': self.cr, 'xer': self.xer, 'lr': self.lr,
                'ctr': self.ctr, 'stack': list(self.stack), 'depth': self.depth}

    def load_ctx(self, c):
        self.r[:] = c['r']; self.f[:] = c['f']; self.f1[:] = c['f1']; self.cr = c['cr']; self.xer = c['xer']; self.lr = c['lr']
        self.ctr = c['ctr']; self.stack = c['stack']; self.depth = c['depth']

    def call_func(self, addr, args=(), max_steps=2000000):
        """Run addr(args) to completion on the current context (nested), return r3. Used for callbacks."""
        sv = self.save_ctx(); svpc = self.pc
        sentinel = 0x80000004   # never executed: we stop when pc reaches it
        for k, a in enumerate(args): self.r[3 + k] = a & M32
        self.r[1] = (self.r[1] - 0x100) & ~15
        self.lr = sentinel
        self.stack = []
        start = self.steps
        self.pc = addr
        self.run(None, self.steps + max_steps, stop=lambda e: e.pc == sentinel)
        ret = self.r[3]
        self.load_ctx(sv); self.pc = svpc
        return ret

    # ---- execution ----
    def run(self, entry=None, max_steps=10 ** 8, stop=None):
        if entry is not None:
            self.pc = entry
        r = self.r
        f = self.f
        hle = self.hle
        fset = self.fset
        rw = self.rw
        while self.steps < max_steps:
            pc = self.pc
            if pc in hle:
                # reached by bl / b / bctr: act as the callee
                self.pc = self.do_hle_at(pc)
                if stop is not None and stop(self): return 'stop'
                continue
            i = rw(pc)
            self.steps += 1
            op = i >> 26
            npc = (pc + 4) & M32
            if op == 14:  # addi
                ra = (i >> 16) & 31
                r[(i >> 21) & 31] = ((r[ra] if ra else 0) + s16(i & 0xffff)) & M32
            elif op == 15:  # addis
                ra = (i >> 16) & 31
                r[(i >> 21) & 31] = ((r[ra] if ra else 0) + ((i & 0xffff) << 16)) & M32
            elif op == 32:  # lwz
                ra = (i >> 16) & 31
                r[(i >> 21) & 31] = rw(((r[ra] if ra else 0) + s16(i & 0xffff)) & M32)
            elif op == 36:  # stw
                ra = (i >> 16) & 31
                self.ww(((r[ra] if ra else 0) + s16(i & 0xffff)) & M32, r[(i >> 21) & 31])
            elif op == 18:  # b/bl
                li = i & 0x03fffffc
                if li & 0x02000000: li -= 0x04000000
                tgt = ((0 if i & 2 else pc) + li) & M32
                if i & 1:
                    self.lr = npc
                    self.note_call(tgt, 'bl')
                    self.depth += 1
                    self.stack.append((tgt, npc))
                else:
                    if tgt in fset and self.func_of(pc) != tgt and not (self.func_of(pc) <= tgt < self.func_of(pc) + self.fsize.get(self.func_of(pc), 0)):
                        self.note_call(tgt, 'tail')
                npc = tgt
            elif op == 16:  # bc
                bo = (i >> 21) & 31; bi = (i >> 16) & 31
                if not (bo & 4):
                    self.ctr = (self.ctr - 1) & M32
                ok = (bo & 4 or ((self.ctr != 0) ^ ((bo >> 1) & 1))) and (bo & 16 or (self.crget(bi) == ((bo >> 3) & 1)))
                if i & 1: self.lr = npc
                if ok:
                    d = i & 0xfffc
                    if d & 0x8000: d -= 0x10000
                    npc = ((0 if i & 2 else pc) + d) & M32
            elif op == 19:
                xo = (i >> 1) & 0x3ff
                if xo == 16 or xo == 528:  # bclr / bcctr
                    bo = (i >> 21) & 31; bi = (i >> 16) & 31
                    if xo == 16 and not (bo & 4):
                        self.ctr = (self.ctr - 1) & M32
                    ok = (bo & 4 or ((self.ctr != 0) ^ ((bo >> 1) & 1))) and (bo & 16 or (self.crget(bi) == ((bo >> 3) & 1)))
                    if ok:
                        tgt = (self.lr if xo == 16 else self.ctr) & ~3
                        if i & 1:
                            self.lr = npc
                            self.note_call(tgt, 'blrl' if xo == 16 else 'bctrl')
                            self.depth += 1
                            self.stack.append((tgt, npc))
                        elif xo == 16:
                            self.depth -= 1
                            while self.stack and self.stack[-1][1] != tgt: self.stack.pop()
                            if self.stack: self.stack.pop()
                        else:
                            if tgt in fset:
                                self.note_call(tgt, 'tail-ind')
                        npc = tgt
                elif xo == 150 or xo == 0x96: pass  # isync
                elif xo == 33 or xo in (129, 193, 225, 257, 289, 417, 449):  # cr logic
                    d = (i >> 21) & 31; a = (i >> 16) & 31; b = (i >> 11) & 31
                    x, y = self.crget(a), self.crget(b)
                    v = {33: 1 - (x | y), 129: x & (1 - y), 193: x ^ y, 225: 1 - (x & y), 257: x & y,
                         289: 1 - (x ^ y), 417: x | (1 - y), 449: x | y}[xo]
                    self.crset(d, v)
                elif xo == 0:  # mcrf
                    d = (i >> 23) & 7; s = (i >> 18) & 7
                    v = (self.cr >> ((7 - s) * 4)) & 0xf
                    self.cr = (self.cr & ~(0xf << ((7 - d) * 4))) | (v << ((7 - d) * 4))
                elif xo == 50:
                    raise Halt('rfi at %08X' % pc)
                else:
                    raise Halt('op19 xo %d at %08X' % (xo, pc))
            else:
                npc = self.step_rest(i, op, pc, npc)
            self.pc = npc
            if self.depth < 0: self.depth = 0
            if stop is not None and stop(self):
                return 'stop'
        return 'steps'

    def do_hle_at(self, tgt):
        fn = self.hle[tgt]
        self.pc_override = None
        r = fn(self)
        if self.pc_override is not None:
            p = self.pc_override; self.pc_override = None
            return p
        if r is not None:
            self.r[3] = r & M32
        self.depth = max(0, self.depth - 1)
        while self.stack and self.stack[-1][1] != (self.lr & ~3): self.stack.pop()
        if self.stack: self.stack.pop()
        return self.lr & ~3

    def step_rest(self, i, op, pc, npc):
        r = self.r; f = self.f
        rd = (i >> 21) & 31; ra = (i >> 16) & 31; rb = (i >> 11) & 31
        if op == 24: r[ra] = r[rd] | (i & 0xffff)
        elif op == 25: r[ra] = r[rd] | ((i & 0xffff) << 16)
        elif op == 26: r[ra] = r[rd] ^ (i & 0xffff)
        elif op == 27: r[ra] = r[rd] ^ ((i & 0xffff) << 16)
        elif op == 28: r[ra] = r[rd] & (i & 0xffff); self.setcr0(r[ra])
        elif op == 29: r[ra] = r[rd] & ((i & 0xffff) << 16); self.setcr0(r[ra])
        elif op == 21:  # rlwinm
            sh = (i >> 11) & 31; mb = (i >> 6) & 31; me = (i >> 1) & 31
            r[ra] = rotl(r[rd], sh) & mask(mb, me)
            if i & 1: self.setcr0(r[ra])
        elif op == 20:  # rlwimi
            sh = (i >> 11) & 31; mb = (i >> 6) & 31; me = (i >> 1) & 31
            m = mask(mb, me)
            r[ra] = (rotl(r[rd], sh) & m) | (r[ra] & ~m & M32)
            if i & 1: self.setcr0(r[ra])
        elif op == 23:  # rlwnm
            mb = (i >> 6) & 31; me = (i >> 1) & 31
            r[ra] = rotl(r[rd], r[rb] & 31) & mask(mb, me)
            if i & 1: self.setcr0(r[ra])
        elif op == 11:  # cmpi
            a = s32(r[ra]); b = s16(i & 0xffff); fld = (i >> 23) & 7
            self.setcrf(fld, a < b, a > b, a == b, self.xer >> 31)
        elif op == 10:  # cmpli
            a = r[ra]; b = i & 0xffff; fld = (i >> 23) & 7
            self.setcrf(fld, a < b, a > b, a == b, self.xer >> 31)
        elif op == 7: r[rd] = (s32(r[ra]) * s16(i & 0xffff)) & M32
        elif op == 8:  # subfic
            v = (s16(i & 0xffff) & M32) + ((~r[ra]) & M32) + 1
            self.xer = (self.xer & ~0x20000000) | (0x20000000 if v > M32 else 0)
            r[rd] = v & M32
        elif op == 12 or op == 13:  # addic(.)
            v = r[ra] + (s16(i & 0xffff) & M32)
            self.xer = (self.xer & ~0x20000000) | (0x20000000 if v > M32 else 0)
            r[rd] = v & M32
            if op == 13: self.setcr0(r[rd])
        elif op in (33, 35, 37, 39, 41, 43, 45, 49, 51, 53, 55):  # update forms
            ea = (r[ra] + s16(i & 0xffff)) & M32
            self.ldst(op - 1, rd, ea)
            r[ra] = ea
        elif op in (34, 38, 40, 42, 44, 48, 50, 52, 54):
            ea = ((r[ra] if ra else 0) + s16(i & 0xffff)) & M32
            self.ldst(op, rd, ea)
        elif op == 46:  # lmw
            ea = ((r[ra] if ra else 0) + s16(i & 0xffff)) & M32
            for k in range(rd, 32):
                r[k] = self.rw(ea); ea += 4
        elif op == 47:  # stmw
            ea = ((r[ra] if ra else 0) + s16(i & 0xffff)) & M32
            for k in range(rd, 32):
                self.ww(ea, r[k]); ea += 4
        elif op == 31:
            self.op31(i, rd, ra, rb, pc)
        elif op == 59 or op == 63:
            self.fp(i, op, rd, ra, rb)
        elif op == 17:
            raise Halt('sc at %08X' % pc)
        elif op in (56, 57, 60, 61, 4):
            self.ps_op(i, op, pc)
        else:
            raise Halt('unimplemented opcode %d at %08X (%08X)' % (op, pc, i))
        return npc

    # ---- paired singles (Gekko) ----
    def _qload(self, ea, gqr, w):
        ty = (gqr >> 16) & 7
        sc = (gqr >> 24) & 63
        if sc & 32: sc -= 64
        n = 1 if w else 2
        out = []
        for k in range(n):
            if ty == 0: v = self.rdf32(ea + 4 * k)
            else:
                size = 1 if ty in (4, 6) else 2
                raw = self.rd(ea + size * k, size)
                if ty in (6, 7):
                    bits = 8 * size
                    if raw & (1 << (bits - 1)): raw -= 1 << bits
                v = raw * (2.0 ** -sc)
            out.append(v)
        if w: out.append(1.0)
        return out

    def _qstore(self, ea, gqr, w, vals):
        ty = gqr & 7
        sc = (gqr >> 8) & 63
        if sc & 32: sc -= 64
        n = 1 if w else 2
        for k in range(n):
            v = vals[k]
            if ty == 0: self.wrf32(ea + 4 * k, v)
            else:
                size = 1 if ty in (4, 6) else 2
                x = v * (2.0 ** sc)
                if ty in (4, 5): lo, hi = 0, (1 << 8 * size) - 1
                else: lo, hi = -(1 << (8 * size - 1)), (1 << (8 * size - 1)) - 1
                try: xi = int(x)
                except (ValueError, OverflowError): xi = hi
                xi = max(lo, min(hi, xi))
                if size == 1: self.wb(ea + k, xi & 0xff)
                else: self.wh(ea + 2 * k, xi & 0xffff)

    def ps_op(self, i, op, pc):
        r = self.r; f = self.f; f1 = self.f1
        frd = (i >> 21) & 31; ra = (i >> 16) & 31; rb = (i >> 11) & 31; frc = (i >> 6) & 31
        if op in (56, 57, 60, 61):
            w = (i >> 15) & 1; idx = (i >> 12) & 7; d = i & 0xfff
            if d & 0x800: d -= 0x1000
            ea = ((r[ra] if (ra or op in (57, 61)) else 0) + d) & M32
            gqr = self.spr.get(912 + idx, 0)
            if op in (56, 57):
                v = self._qload(ea, gqr, w); f[frd], f1[frd] = v[0], v[1]
            else:
                self._qstore(ea, gqr, w, (f[frd], f1[frd]))
            if op in (57, 61): r[ra] = ea
            return
        xo10 = (i >> 1) & 0x3ff; xo5 = (i >> 1) & 31
        fa0, fa1, fb0, fb1, fc0, fc1 = f[ra], f1[ra], f[rb], f1[rb], f[frc], f1[frc]
        F32 = f32
        def put(a, b): f[frd] = F32(a); f1[frd] = F32(b)
        if xo10 in (6, 7, 38, 39):   # psq_lx psq_stx psq_lux psq_stux
            w = (i >> 10) & 1; idx = (i >> 7) & 7
            ea = ((r[ra] if (ra or xo10 in (38, 39)) else 0) + r[rb]) & M32
            gqr = self.spr.get(912 + idx, 0)
            if xo10 in (6, 38):
                v = self._qload(ea, gqr, w); f[frd], f1[frd] = v[0], v[1]
            else: self._qstore(ea, gqr, w, (f[frd], f1[frd]))
            if xo10 in (38, 39): r[ra] = ea
        elif xo10 == 528: put(fa0, fb0)
        elif xo10 == 560: put(fa0, fb1)
        elif xo10 == 592: put(fa1, fb0)
        elif xo10 == 624: put(fa1, fb1)
        elif xo10 == 72: put(fb0, fb1)
        elif xo10 == 40: put(-fb0, -fb1)
        elif xo10 == 264: put(abs(fb0), abs(fb1))
        elif xo10 == 136: put(-abs(fb0), -abs(fb1))
        elif xo10 in (0, 32, 64, 96):
            fld = (i >> 23) & 7
            a, b = (fa0, fb0) if xo10 in (0, 32) else (fa1, fb1)
            un = math.isnan(a) or math.isnan(b)
            self.setcrf(fld, (not un) and a < b, (not un) and a > b, (not un) and a == b, un)
        elif xo5 == 21: put(fa0 + fb0, fa1 + fb1)
        elif xo5 == 20: put(fa0 - fb0, fa1 - fb1)
        elif xo5 == 25: put(fa0 * fc0, fa1 * fc1)
        elif xo5 == 18: put(fa0 / fb0 if fb0 else math.copysign(float('inf'), fa0), fa1 / fb1 if fb1 else math.copysign(float('inf'), fa1))
        elif xo5 == 29: put(fa0 * fc0 + fb0, fa1 * fc1 + fb1)
        elif xo5 == 28: put(fa0 * fc0 - fb0, fa1 * fc1 - fb1)
        elif xo5 == 31: put(-(fa0 * fc0 + fb0), -(fa1 * fc1 + fb1))
        elif xo5 == 30: put(-(fa0 * fc0 - fb0), -(fa1 * fc1 - fb1))
        elif xo5 == 23: put(fc0 if fa0 >= 0 else fb0, fc1 if fa1 >= 0 else fb1)
        elif xo5 == 24: put(1.0 / fb0 if fb0 else float('inf'), 1.0 / fb1 if fb1 else float('inf'))
        elif xo5 == 26: put(1.0 / math.sqrt(fb0) if fb0 > 0 else float('inf'), 1.0 / math.sqrt(fb1) if fb1 > 0 else float('inf'))
        elif xo5 == 10: put(fa0 + fb1, fc1)
        elif xo5 == 11: put(fc0, fa1 + fb1)
        elif xo5 == 12: put(fa0 * fc0, fa1 * fc0)
        elif xo5 == 13: put(fa0 * fc1, fa1 * fc1)
        elif xo5 == 14: put(fa0 * fc0 + fb0, fa1 * fc0 + fb1)
        elif xo5 == 15: put(fa0 * fc1 + fb0, fa1 * fc1 + fb1)
        elif xo10 == 1014:   # dcbz_l
            base = ((r[ra] if ra else 0) + r[rb]) & ~31 & M32
            for k in range(0, 32, 4): self.ww(base + k, 0)
        else:
            raise Halt('paired-single op4 xo %d at %08X (%08X)' % (xo10, pc, i))

    def ldst(self, op, rd, ea):
        r = self.r
        if op == 32: r[rd] = self.rw(ea)
        elif op == 34: r[rd] = self.rb(ea)
        elif op == 36: self.ww(ea, r[rd])
        elif op == 38: self.wb(ea, r[rd])
        elif op == 40: r[rd] = self.rh(ea)
        elif op == 42: r[rd] = s16(self.rh(ea)) & M32
        elif op == 44: self.wh(ea, r[rd])
        elif op == 48: self.f[rd] = self.rdf32(ea)
        elif op == 50: self.f[rd] = self.rdf64(ea)
        elif op == 52: self.wrf32(ea, self.f[rd])
        elif op == 54: self.wrf64(ea, self.f[rd])

    def op31(self, i, rd, ra, rb, pc):
        r = self.r
        xo = (i >> 1) & 0x3ff
        rc = i & 1
        a = r[ra]; b = r[rb]
        xo9 = xo & 0x1ff
        res = None
        if xo == 0 or xo == 32:  # cmp / cmpl
            fld = (i >> 23) & 7
            if xo == 0: x, y = s32(a), s32(b)
            else: x, y = a, b
            self.setcrf(fld, x < y, x > y, x == y, self.xer >> 31)
            return
        if xo9 == 266: res = (a + b) & M32
        elif xo9 == 40: res = (b - a) & M32
        elif xo9 == 235: res = (s32(a) * s32(b)) & M32
        elif xo9 == 75: res = ((s32(a) * s32(b)) >> 32) & M32
        elif xo9 == 11: res = ((a * b) >> 32) & M32
        elif xo9 == 491:
            res = (int(s32(a) / s32(b)) & M32) if s32(b) else 0
        elif xo9 == 459: res = (a // b) if b else 0
        elif xo9 == 104: res = (-a) & M32
        elif xo9 == 10 or xo9 == 8 or xo9 == 138 or xo9 == 136 or xo9 == 202 or xo9 == 200 or xo9 == 234 or xo9 == 232:
            ca = (self.xer >> 29) & 1
            if xo9 == 10: v = a + b
            elif xo9 == 8: v = b + ((~a) & M32) + 1
            elif xo9 == 138: v = a + b + ca
            elif xo9 == 136: v = b + ((~a) & M32) + ca
            elif xo9 == 202: v = a + ca
            elif xo9 == 200: v = ((~a) & M32) + ca
            elif xo9 == 234: v = a + M32 + ca
            else: v = ((~a) & M32) + M32 + ca
            self.xer = (self.xer & ~0x20000000) | (0x20000000 if v > M32 else 0)
            res = v & M32
        if res is not None:
            r[rd] = res
            if rc: self.setcr0(res)
            return
        # logical / shift forms: rd field is rS, destination is ra
        s = r[rd]
        b = r[rb]
        if xo == 28: v = s & b
        elif xo == 60: v = s & ~b & M32
        elif xo == 124: v = ~(s | b) & M32
        elif xo == 284: v = ~(s ^ b) & M32
        elif xo == 316: v = s ^ b
        elif xo == 412: v = (s | ~b) & M32
        elif xo == 444: v = s | b
        elif xo == 476: v = ~(s & b) & M32
        elif xo == 24: v = (s << (b & 63)) & M32 if (b & 63) < 32 else 0
        elif xo == 536: v = (s >> (b & 63)) if (b & 63) < 32 else 0
        elif xo == 792:
            n = b & 63
            sv = s32(s)
            if n >= 32:
                v = M32 if sv < 0 else 0
                self.xer = (self.xer & ~0x20000000) | (0x20000000 if sv < 0 else 0)
            else:
                v = (sv >> n) & M32
                self.xer = (self.xer & ~0x20000000) | (0x20000000 if sv < 0 and (s & ((1 << n) - 1)) else 0)
        elif xo == 824:
            n = rb
            sv = s32(s)
            v = (sv >> n) & M32
            self.xer = (self.xer & ~0x20000000) | (0x20000000 if sv < 0 and (s & ((1 << n) - 1)) else 0)
        elif xo == 26:
            v = 32 if s == 0 else 32 - s.bit_length()
        elif xo == 922: v = s16(s & 0xffff) & M32
        elif xo == 954: v = (s & 0xff) | (0xffffff00 if s & 0x80 else 0)
        else:
            return self.op31_misc(i, xo, rd, ra, rb, pc)
        r[ra] = v
        if rc: self.setcr0(v)

    def _rc(self, rc, v):
        if rc: self.setcr0(v)

    def op31_misc(self, i, xo, rd, ra, rb, pc):
        r = self.r; f = self.f
        ea = ((r[ra] if ra else 0) + r[rb]) & M32
        if xo == 23: r[rd] = self.rw(ea)
        elif xo == 55: ea = (r[ra] + r[rb]) & M32; r[rd] = self.rw(ea); r[ra] = ea
        elif xo == 87: r[rd] = self.rb(ea)
        elif xo == 119: ea = (r[ra] + r[rb]) & M32; r[rd] = self.rb(ea); r[ra] = ea
        elif xo == 279: r[rd] = self.rh(ea)
        elif xo == 311: ea = (r[ra] + r[rb]) & M32; r[rd] = self.rh(ea); r[ra] = ea
        elif xo == 343: r[rd] = s16(self.rh(ea)) & M32
        elif xo == 375: ea = (r[ra] + r[rb]) & M32; r[rd] = s16(self.rh(ea)) & M32; r[ra] = ea
        elif xo == 151: self.ww(ea, r[rd])
        elif xo == 183: ea = (r[ra] + r[rb]) & M32; self.ww(ea, r[rd]); r[ra] = ea
        elif xo == 215: self.wb(ea, r[rd])
        elif xo == 247: ea = (r[ra] + r[rb]) & M32; self.wb(ea, r[rd]); r[ra] = ea
        elif xo == 407: self.wh(ea, r[rd])
        elif xo == 439: ea = (r[ra] + r[rb]) & M32; self.wh(ea, r[rd]); r[ra] = ea
        elif xo == 534: r[rd] = struct.unpack('<I', struct.pack('>I', self.rw(ea)))[0]
        elif xo == 662: self.ww(ea, struct.unpack('<I', struct.pack('>I', r[rd] & M32))[0])
        elif xo == 790: v = self.rh(ea); r[rd] = ((v & 0xff) << 8) | (v >> 8)
        elif xo == 918: v = r[rd] & 0xffff; self.wh(ea, ((v & 0xff) << 8) | (v >> 8))
        elif xo == 535: f[rd] = self.rdf32(ea)
        elif xo == 567: ea = (r[ra] + r[rb]) & M32; f[rd] = self.rdf32(ea); r[ra] = ea
        elif xo == 599: f[rd] = self.rdf64(ea)
        elif xo == 631: ea = (r[ra] + r[rb]) & M32; f[rd] = self.rdf64(ea); r[ra] = ea
        elif xo == 663: self.wrf32(ea, f[rd])
        elif xo == 695: ea = (r[ra] + r[rb]) & M32; self.wrf32(ea, f[rd]); r[ra] = ea
        elif xo == 727: self.wrf64(ea, f[rd])
        elif xo == 759: ea = (r[ra] + r[rb]) & M32; self.wrf64(ea, f[rd]); r[ra] = ea
        elif xo == 983:  # stfiwx
            self.ww(ea, struct.unpack('>Q', struct.pack('>d', f[rd]))[0] & M32)
        elif xo == 1014:  # dcbz
            base = ea & ~31
            for k in range(0, 32, 4): self.ww(base + k, 0)
        elif xo in (54, 86, 246, 278, 470, 982, 598, 854, 566, 306, 370, 342, 211, 595):  # cache/sync/eieio no-ops
            pass
        elif xo == 19: r[rd] = self.cr
        elif xo == 144:
            m = (i >> 12) & 0xff
            mk = 0
            for k in range(8):
                if m & (0x80 >> k): mk |= 0xf << ((7 - k) * 4)
            self.cr = (self.cr & ~mk) | (r[rd] & mk)
        elif xo == 83: r[rd] = self.msr
        elif xo == 146: self.msr = r[rd]
        elif xo == 339 or xo == 467:
            n = ((i >> 16) & 31) | (((i >> 11) & 31) << 5)
            if xo == 339:
                if n == 8: v = self.lr
                elif n == 9: v = self.ctr
                elif n == 1: v = self.xer
                else: v = self.spr.get(n, 0)
                r[rd] = v
            else:
                v = r[rd]
                if n == 8: self.lr = v
                elif n == 9: self.ctr = v
                elif n == 1: self.xer = v
                else: self.spr[n] = v
        elif xo == 371:  # mftb
            n = ((i >> 16) & 31) | (((i >> 11) & 31) << 5)
            t = self.steps * 4
            r[rd] = (t >> 32 if n == 269 else t) & M32
        elif xo == 4: pass
        elif xo == 20: r[rd] = self.rw(ea)
        elif xo == 150: self.ww(ea, r[rd]); self.setcrf(0, 0, 0, 1)
        elif xo == 512: self.xer &= 0x0fffffff
        else:
            raise Halt('op31 xo %d at %08X (%08X)' % (xo, pc, i))

    def fp(self, i, op, frd, fra, frb):
        f = self.f
        frc = (i >> 6) & 31
        single = (op == 59)
        xo5 = (i >> 1) & 31
        xo10 = (i >> 1) & 0x3ff

        def fin(x):
            return f32(x) if single else x
        a = f[fra]; b = f[frb]; c = f[frc]
        try:
            if xo5 == 21: f[frd] = fin(a + b)
            elif xo5 == 20: f[frd] = fin(a - b)
            elif xo5 == 25: f[frd] = fin(a * c)
            elif xo5 == 18:
                f[frd] = fin(a / b) if b != 0 else (math.copysign(float('inf'), a) if a != 0 else float('nan'))
            elif xo5 == 29: f[frd] = fin(a * c + b)
            elif xo5 == 28: f[frd] = fin(a * c - b)
            elif xo5 == 31: f[frd] = fin(-(a * c + b))
            elif xo5 == 30: f[frd] = fin(-(a * c - b))
            elif xo5 == 23 and op == 63: f[frd] = c if a >= 0 else b
            elif xo5 == 24 and op == 59: f[frd] = f32(1.0 / b) if b else float('inf')
            elif xo5 == 26 and op == 63: f[frd] = 1.0 / math.sqrt(b) if b > 0 else float('inf')
            elif op == 63 and xo10 in (0, 32):
                fld = (i >> 23) & 7
                un = math.isnan(a) or math.isnan(b)
                self.setcrf(fld, (not un) and a < b, (not un) and a > b, (not un) and a == b, un)
            elif op == 63 and xo10 == 12: f[frd] = f32(b)
            elif op == 63 and xo10 == 14:
                f[frd] = struct.unpack('>d', struct.pack('>Q', int(round(b)) & M32))[0]
            elif op == 63 and xo10 == 15:
                try: v = int(b)
                except (ValueError, OverflowError): v = 0x7fffffff
                v = max(-0x80000000, min(0x7fffffff, v))
                f[frd] = struct.unpack('>d', struct.pack('>Q', v & M32))[0]
            elif op == 63 and xo10 == 40: f[frd] = -b
            elif op == 63 and xo10 == 72: f[frd] = b
            elif op == 63 and xo10 == 136: f[frd] = -abs(b)
            elif op == 63 and xo10 == 264: f[frd] = abs(b)
            elif op == 63 and xo10 == 583: f[frd] = 0.0
            elif op == 63 and xo10 in (711, 134, 38, 70, 64): pass
            else:
                raise Halt('fp op %d xo %d at %08X' % (op, xo10, self.pc))
        except OverflowError:
            f[frd] = float('inf')
