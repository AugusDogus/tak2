# ppcdiff.py FN [SRC] [--trials N] [--seed S] [--sig "ret(int a, float b, char* c)"]   (agent C)
# Differential test of a port against the ORIGINAL asm: both the original instruction stream and the
# compiled port (ProDG object, objdump) are executed by the same small PowerPC interpreter on identical
# random inputs, with lazily random memory (deterministic per address, DOL .data/.rodata where it exists),
# stubbed callees (return values depend only on (callee, call number)), and compared on:
#   - the sequence of calls (target, arguments by arity), virtual calls by target value,
#   - the final value of every non-stack memory location that was written,
#   - the return value (r3 / f1).
# Stack contents are compared only through pointers passed to calls (first 64 bytes at call time).
# Float comparisons use a relative tolerance (the two versions fuse/associate differently).
# Environment switches (all optional): PPC_SEEDSTUB, PPC_CMPVALS, PPC_FEWVALS=N, PPC_RANDDATA (see
# below), PPCUNCOV (list never-executed original instructions), PPC_EXAMPLES=N (example trials shown),
# PPC_POKE=ADDR=VAL,... (preset memory words; aN+OFF=VAL relative to argument N), PPC_VRET=VAL
# (virtual calls return VAL), PPC_RET=NAME=VAL,..., PPC_RETF=NAME=X,... (that stubbed callee returns the float X) (that stubbed callee returns VAL), PPC_ARGS=aN=VAL,fN=X,... (pin argument
# registers; aN is 1-based, a1 = r3, also in PPC_POKE's aN+OFF; fN pins float register fN), PPC_AFTER=NAME:aK+O1>+O2=VAL (or NAME:0xADDR+O=VAL)
# (a stub stores through a pointer chain, see the stub code), OBJTAG (object-name
# suffix, for parallel runs),
# PPCALLPROB (every problem of each differing trial), PPCWATCH (writes around the first differing
# word), PPCWRITES (dump the original's memory writes of the first trial), PPCDUMP (all calls with arguments), PPCTRACE / PPCTRACEF (branch / float-store trace).
# Declaration-comment annotations: `out aN=W`, `in aN=W`, `skip aN`, `returns aN..aM`, `returns &lbl_X`,
# `sets aN+OFF`.
import sys, os, re, struct, subprocess, random, math, collections, hashlib
R = os.getcwd()
SEEDSTUB = os.environ.get('PPC_SEEDSTUB') == '1'
# PPC_CMPVALS=1: one random memory word in eight is a compare constant of the original function
# (cmpwi/cmplwi immediates +-1, float literals x0.9/x1/x1.1) and another one in eight is 0, so switch/type chains with large
# case values and null-pointer branches get covered.
CMPVALS = []
WIDEINT = os.environ.get('PPC_WIDEINT') == '1'   # PPC_WIDEINT=1: integer arguments also take full 32-bit values
FEWVALS = int(os.environ.get('PPC_FEWVALS', '0'))
EXACTINT = os.environ.get('PPC_EXACTINT') == '1'
WATCHR = tuple(int(x, 0) for x in os.environ['PPC_WATCHR'].split('-')) if os.environ.get('PPC_WATCHR') else None   # PPC_WATCHR=LO-HI: print every load from the range
WATCH = tuple(int(x, 0) for x in os.environ['PPC_WATCH'].split('-')) if os.environ.get('PPC_WATCH') else None   # PPC_WATCH=LO-HI: print every store into the range
args = sys.argv[1:]
trials = 200; seed0 = 1; sig = None; pos = []
i = 0
while i < len(args):
    if args[i] == '--trials': trials = int(args[i + 1]); i += 2
    elif args[i] == '--seed': seed0 = int(args[i + 1]); i += 2
    elif args[i] == '--only': ONLY = int(args[i + 1]); i += 2
    elif args[i] == '--sig': sig = args[i + 1]; i += 2
    elif args[i] == '--verbose': VERB = True; i += 1
    elif args[i] == '--sane': SANE = True; i += 1
    elif args[i] == '--zerobss': ZEROBSS = True; i += 1
    else: pos.append(args[i]); i += 1
FN = pos[0]
SRC = pos[1] if len(pos) > 1 else R + '/build/match/c/' + FN + '.cpp'
VERB = globals().get('VERB', False)
SANE = globals().get('SANE', False)
ZEROSTACK = os.environ.get('PPC_ZEROSTACK', '0') != '0'
MMIO_CLR = {int(x.split(':')[0], 0): int(x.split(':')[1], 0) for x in os.environ.get('PPC_MMIO_CLR', '').split(',') if x}
ZEROBSS = globals().get('ZEROBSS', False)   # --zerobss: .bss/.sbss read 0 until written (function-local statics, guards)
VSKIP = set()   # 'ppcdiff: vskip=r10[,r9]': registers never compared at virtual calls (a dead copy the arity scan takes for an argument)
VARGS_OVR = None   # 'ppcdiff: vargs=N' in the unit: every virtual call takes this + N argument registers (r4..); overrides the caller scan
STOPLBL = os.environ.get('PPC_STOP')
VFORCE = os.environ.get('PPC_VFORCE') == '1'   # PPC_VFORCE=1: vfill also overwrites output words the function had already written (pre-zeroed result slots)
VFILL = None   # 'ppcdiff: vfill=N': a virtual call fills exactly N words behind each stack-pointer argument (r4..), not the layout-dependent round robin
VSTKW = 3   # words compared behind a stack pointer passed to a virtual call (size unknown; Vec3f-sized)   # --sane: random memory words of the 'raw bits' kind become floats in [-8, 8)
ONLY = globals().get('ONLY', None)
M32 = 0xffffffff

# ---------- symbols, DOL image ----------
SYM = {}
BSSR = {}
DATAR = {}   # writable initialised data (.data/.sdata)
# PPC_RANDDATA=1: .data/.sdata globals read lazily random values (like the heap) instead of their
# DOL initial values, so flags that start 0 (`if (lbl_X)`) are exercised both ways
RANDDATA = os.environ.get('PPC_RANDDATA') == '1'
WRITELOG = os.environ.get('PPCWRITES') == 'seq'   # PPCWRITES=seq: ordered log of writes and calls
for l in open(R + '/config/G2FE78/symbols.txt'):
    m = re.match(r'(\S+) = \.[A-Za-z0-9.]+:0x([0-9A-Fa-f]+);', l)
    if m: SYM[m.group(1)] = int(m.group(2), 16)
    m = re.match(r'\S+ = (\.s?bss):0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)', l)
    if m:
        a_, z_ = int(m.group(2), 16), int(m.group(2), 16) + int(m.group(3), 16)
        lo_, hi_ = BSSR.get(m.group(1), (a_, z_)); BSSR[m.group(1)] = (min(lo_, a_), max(hi_, z_))
    m = re.match(r'\S+ = (\.s?data):0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)', l)
    if m:
        a_, z_ = int(m.group(2), 16), int(m.group(2), 16) + int(m.group(3), 16)
        lo_, hi_ = DATAR.get(m.group(1), (a_, z_)); DATAR[m.group(1)] = (min(lo_, a_), max(hi_, z_))
dol = open(R + '/orig/G2FE78/sys/main.dol', 'rb').read()
_o = struct.unpack('>18I', dol[0:72]); _a = struct.unpack('>18I', dol[72:144]); _s = struct.unpack('>18I', dol[144:216])
def dol_byte(va):
    for k in range(18):
        if _s[k] and _a[k] <= va < _a[k] + _s[k]: return dol[_o[k] + va - _a[k]]
    return None
def symaddr(name):
    if name in SYM: return SYM[name]
    m = re.match(r'(?:lbl|fn)_([0-9A-Fa-f]{8})$', name)
    if m: return int(m.group(1), 16)
    return None
ALIAS = {'__builtin_new': 'fn_801BB8D8', '__builtin_vec_new': 'fn_801BB95C', '__builtin_delete': 'fn_801BB9E0', '__builtin_vec_delete': 'fn_801BBA44'}

# ---------- instruction streams ----------
class Ins:
    __slots__ = ('op', 'a', 'sym', 'idx', 'line')
def num(x):
    x = x.strip()
    # dtk sometimes prints a plain constant as symbol+offset@h / @l (e.g. fn_80302F64+0xCC@h)
    m = re.match(r'(\w+)(?:\+(0x[0-9A-Fa-f]+|\d+))?@(h|l)$', x)
    if m and symaddr(m.group(1)) is not None:
        v = (symaddr(m.group(1)) + (int(m.group(2), 0) if m.group(2) else 0)) & 0xffffffff
        return (v >> 16) & 0xffff if m.group(3) == 'h' else v & 0xffff
    return int(x, 0)
def load_orig(fn):
    txt = subprocess.run(['python3', 'tools/match/fn.py', fn[3:]], capture_output=True, text=True).stdout
    lines = []
    for l in txt.splitlines():
        if not l.strip():
            if lines: break
            continue
        if l.startswith('##'): continue
        l = re.sub(r'^/\* [0-9A-F ]* \*/\t', '', l).strip()
        if l: lines.append(l)
    if not lines:
        for l in open(R + '/build/G2FE78/asm/game/' + fn + '.s'):
            l = re.sub(r'^/\* [0-9A-F ]* \*/\t', '', l.rstrip()).strip()
            if not l or (l.startswith('.') and not l.startswith('.L_')) or l.startswith('#'): continue
            lines.append(l)
    labels = {}; out = []
    for l in lines:
        m = re.match(r'(\.L_[0-9A-F]+):', l)
        if m: labels[m.group(1)] = len(out); continue
        op, _, rest = l.partition(' ')
        a = [x.strip() for x in rest.split(',')] if rest else []
        out.append((op, a, None, l))
    return out, labels
RODATA = {}   # filled for our object
LOCALSYM = {}  # our object's local data symbols (function-local statics): name -> fake address
def load_ours(src, fn):
    env = dict(os.environ, SN_NGC_PATH=R + '/build/compilers/ProDG/3.9.3')
    obj = R + '/build/match/m/diff_' + fn + os.environ.get('OBJTAG', '') + '.o'   # OBJTAG: parallel runs
    if os.path.exists(obj): os.remove(obj)
    p = subprocess.run([R + '/build/tools/wibo', R + '/build/compilers/ProDG/3.9.3/ngccc.exe', '-O2', '-ffast-math', '-I', R + '/include', '-c', src, '-o', obj], capture_output=True, text=True, env=env)
    if not os.path.exists(obj): print(p.stderr[-1500:]); sys.exit(1)
    raw = subprocess.run([R + '/build/binutils/powerpc-eabi-objdump', '-dr', obj], capture_output=True, text=True).stdout
    # section contents for local data
    sec = subprocess.run([R + '/build/binutils/powerpc-eabi-objdump', '-s', obj], capture_output=True, text=True).stdout
    cursec = None
    for l in sec.splitlines():
        m = re.match(r'Contents of section (\S+):', l)
        if m: cursec = m.group(1); continue
        m = re.match(r' ([0-9a-f]+) ((?:[0-9a-f]{2,8} ?)+)', l)
        if m and cursec:
            off = int(m.group(1), 16); hexs = m.group(2).replace(' ', '')
            for k in range(0, len(hexs) - 1, 2): RODATA[(cursec, off + k // 2)] = int(hexs[k:k + 2], 16)
    symt = subprocess.run([R + '/build/binutils/powerpc-eabi-objdump', '-t', obj], capture_output=True, text=True).stdout
    for l in symt.splitlines():
        m = re.match(r'([0-9a-f]{8}) l\s+(?:O\s+)?(\.\w+)\s+[0-9a-f]{8} (\S+)$', l)
        if m and local_base(m.group(2)) is not None:
            LOCALSYM[m.group(3)] = local_base(m.group(2)) + int(m.group(1), 16)
    # 'ppcdiff: static name=lbl_X ...' in the source: run our function-local statics (and g++'s
    # guard variables _.tmp_N) at the original's addresses, so both start from the same state
    for mm in re.finditer(r'ppcdiff: static ((?:[\w.]+=\w+[ ,]*)+)', open(src).read()):
        for nm_, ad_ in re.findall(r'([\w.]+)=(\w+)', mm.group(1)):
            for k_ in list(LOCALSYM):
                if k_ == nm_ or k_.rsplit('.', 1)[0] == nm_:
                    LOCALSYM[k_] = symaddr(ad_) if not ad_.startswith('0x') else int(ad_, 16)
    cur = False; ins = []; addr_of = []; relocs = {}
    for line in raw.splitlines():
        m = re.match(r'[0-9a-f]+ <(.+)>:', line)
        if m: cur = (m.group(1) == fn); continue
        if not cur: continue
        m = re.match(r'\s+([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(.*)$', line)
        if m:
            ad = int(m.group(1), 16); t = m.group(2).replace('\t', ' ').strip()
            op, _, rest = t.partition(' ')
            rest = re.sub(r'\s*<.*>$', '', rest.strip())
            a = [x.strip() for x in rest.split(',')] if rest else []
            ins.append([op, a, None, t, ad]); addr_of.append(ad); continue
        m = re.match(r'\s+[0-9a-f]+: (R_PPC_\w+)\s+(\S+)', line)
        if m and ins: ins[-1][2] = (m.group(1), m.group(2))
    amap = {ad: k for k, ad in enumerate(addr_of)}
    out = []
    for op, a, rel, t, ad in ins: out.append((op, a, rel, t))
    return out, amap
def parse_sym(s):
    m = re.match(r'(.+?)([+-]0x[0-9a-fA-F]+)?$', s)
    return m.group(1), (int(m.group(2), 0) if m.group(2) else 0)
def local_base(name):
    # section-relative local symbols of our object get fake high bases
    return {'.rodata': 0xA0000000, '.data': 0xA1000000, '.sdata': 0xA2000000, '.sdata2': 0xA3000000, '.bss': 0xA4000000, '.sbss': 0xA5000000, '.text': 0xA6000000}.get(name)

# ---------- machine ----------
class Halt(Exception): pass
class StopRun(Exception): pass   # PPC_STOPCALL: both sides end their run at the N-th call of a stub
STOPCALL = os.environ.get('PPC_STOPCALL')   # PPC_STOPCALL=NAME:N: the run ends (as a return of 0) after the N-th call of stub NAME, on both sides (never-returning loops)
class Machine:
    def __init__(self, ins, labels=None, amap=None, ours=False, seed=0):
        self.ins = ins; self.labels = labels; self.amap = amap; self.ours = ours
        self.r = [0] * 32; self.f = [0.0] * 32; self.cr = [0] * 32
        if os.environ.get('PPC_CR1EQ'): self.cr[6] = 1   # PPC_CR1EQ=1: the caller set cr1.eq (variadic call passing float arguments)
        self.lr = 0; self.ctr = 0; self.ca = 0
        self.mem = {}; self.written = {}; self.seed = seed; self.events = []; self.fstored = set()   # word addresses last written by a float store
        self.fbits = set()   # GPRs holding a word loaded from a float-marked address (lwz/stw struct copies keep the mark)
        # PPC_POKE=ADDR=VAL[,ADDR=VAL...]: preset memory words in every trial (e.g. a state field of
        # the this-object, 0x91000000 for the first pointer argument) to reach a guarded path
        # (an address aN+OFF is relative to the N-th argument register's value, applied after the
        # arguments are set; see poke_args)
        for pk in filter(None, os.environ.get('PPC_POKE', '').split(',')):
            if pk.startswith('a'): continue
            ad_, vl_ = (int(x, 0) for x in pk.split('='))
            for z in range(4): self.mem[(ad_ + z) & M32] = ((vl_ & M32) >> (8 * (3 - z))) & 0xff
        self.calls = []; self.callcount = collections.Counter()
        self.sp0 = 0x7ff00000
        self.dirty = set(); self.steps = 0
        self.proto = {}
        self.fdirty = set()
        self.stackw = set()
        self.saves = set()   # callee-saved register spills (prologue), not data
        self.exec = set()
    def poke_args(self):
        for pk in filter(None, os.environ.get('PPC_POKE', '').split(',')):
            m_ = re.match(r'a(\d+)\+(\w+)=(\S+)$', pk)
            if not m_: continue
            ad_ = self.r[2 + int(m_.group(1))] + int(m_.group(2), 0); vl_ = int(m_.group(3), 0)
            for z in range(4): self.mem[(ad_ + z) & M32] = ((vl_ & M32) >> (8 * (3 - z))) & 0xff
    # --- memory
    def hbyte(self, a):
        h = hashlib.md5(struct.pack('>II', a & ~3, self.seed)).digest()
        w = struct.unpack('>I', h[:4])[0]
        k = (w >> 30)
        if FEWVALS:
            # PPC_FEWVALS=N: every random word comes from a small per-trial set (0, 1, 9, 1.0f, 0.1f,
            # and pointers into a few random blocks), so equal fields, flag patterns and linked
            # structures (lists that end) occur often.
            fv = [0, 1, 9, 0x3f800000, 0x3dcccccd] + [0x92000000 + 0x1000 * ((self.seed * 7 + q) % 61) for q in range(FEWVALS)]
            if CMPVALS:   # with PPC_CMPVALS: four of the compare constants, chosen per trial
                fv = fv + [CMPVALS[(self.seed * 13 + 7 * q) % len(CMPVALS)] & M32 for q in range(4)]
            w = fv[h[7] % len(fv)]
        elif CMPVALS and (h[5] & 7) == 0: w = CMPVALS[h[6] % len(CMPVALS)] & M32
        elif CMPVALS and (h[5] & 7) == 1: w = 0   # null pointers / zero flags
        elif k == 0: w = h[4] % 5
        elif k == 1: w = h[4] % 40
        elif k == 2: w = (w >> 8) & 0xfffff
        elif SANE: w = struct.unpack('>I', struct.pack('>f', ((w & 0xffff) - 0x8000) / 4096.0))[0]
        return (w >> (8 * (3 - (a & 3)))) & 0xff
    def rb(self, a):
        a &= M32
        if a in self.mem: return self.mem[a]
        for (sec, off) in ((None, None),): pass
        if a >= 0xA0000000:
            for base, name in ((0xA0000000, '.rodata'), (0xA1000000, '.data'), (0xA2000000, '.sdata'), (0xA3000000, '.sdata2'), (0xA4000000, '.bss'), (0xA5000000, '.sbss'), (0xA6000000, '.text')):
                if base <= a < base + 0x1000000:
                    return RODATA.get((name, a - base), 0)
        if RANDDATA and any(lo_ <= a < hi_ for lo_, hi_ in DATAR.values()): return self.hbyte(a)
        d = dol_byte(a)
        if d is not None: return d
        if ZEROBSS and any(lo_ <= a < hi_ for lo_, hi_ in BSSR.values()): return 0
        # PPC_ZEROSTACK=1: the function's own frame reads 0 until written (for originals that copy uninitialised locals: the
        # stale words then agree on both sides; the caller's frame at and above the entry sp stays random)
        if ZEROSTACK and self.sp0 - 0x4000 <= a < getattr(self, 'spent', self.sp0): return 0
        return self.hbyte(a)
    def wb(self, a, v):
        a &= M32; self.mem[a] = v & 0xff
    def rd(self, a, n):
        v = 0
        for k in range(n): v = (v << 8) | self.rb(a + k)
        # PPC_MMIO_CLR=ADDR:MASK[,..]: a hardware status word whose MASK bits read as cleared (a transfer that completes
        # at once), so busy-wait loops on it end; the word otherwise behaves like memory
        if MMIO_CLR and n == 4 and (a & M32) in MMIO_CLR: v &= ~MMIO_CLR[a & M32]
        if WATCHR and WATCHR[0] <= (a & M32) < WATCHR[1]: print(('ours' if self.ours else 'orig'), 'WATCH load', hex(a & M32), n, hex(v))
        return v
    def wr(self, a, n, v):
        if n == 4 and hasattr(self, 'fstored'): self.fstored.discard(a & M32)   # an integer store overrides a float mark (wrf32 re-adds it)
        if WATCH and WATCH[0] <= (a & M32) < WATCH[1]: print(('ours' if self.ours else 'orig'), 'WATCH store', hex(a & M32), n, hex(v), getattr(self, 'cur', None))   # PPC_WATCH=LO-HI
        for k in range(n): self.wb(a + k, (v >> (8 * (n - 1 - k))) & 0xff)
        if not (self.sp0 - 0x4000 <= a < self.sp0 + 0x1000):
            self.written[(a & M32, n)] = v & ((1 << (8 * n)) - 1)
            if WRITELOG: self.events.append(('W', a & M32, n, v & ((1 << (8 * n)) - 1)))
        else:
            for k in range(n): self.stackw.add((a + k) & M32)
    def rdf32(self, a): return struct.unpack('>f', struct.pack('>I', self.rd(a, 4)))[0]
    def wrf32(self, a, x): self.wr(a, 4, struct.unpack('>I', struct.pack('>f', f32(x)))[0]); self.fstored.add(a & M32)
    def rdf64(self, a): return struct.unpack('>d', struct.pack('>Q', self.rd(a, 8)))[0]
    def wrf64(self, a, x): self.wr(a, 8, struct.unpack('>Q', struct.pack('>d', x))[0])
    # --- registers
    def gr(self, s):
        s = s.strip()
        if s == '0' : return 0
        return self.r[int(s[1:])]
    def sr(self, s, v):
        n = int(s.strip()[1:]); self.r[n] = v & M32; self.dirty.add(n); self.fbits.discard(n)
    def sf(self, s, v):
        n = int(s.strip()[1:]); self.f[n] = v; self.fdirty.add(n)
    def sgn(self, v):
        v &= M32; return v - (1 << 32) if v & 0x80000000 else v
    # --- cr
    def setcr(self, field, lt, gt, eq, so=0):
        self.cr[4 * field + 0] = lt; self.cr[4 * field + 1] = gt; self.cr[4 * field + 2] = eq; self.cr[4 * field + 3] = so
    def crbit(self, name):
        name = name.strip()
        m = re.match(r'(?:cr(\d))?(lt|gt|eq|un|so)$', name)
        if m:
            fld = int(m.group(1)) if m.group(1) else 0
            return 4 * fld + {'lt': 0, 'gt': 1, 'eq': 2, 'un': 3, 'so': 3}[m.group(2)]
        m = re.match(r'4\*cr(\d)\+(lt|gt|eq|un|so)$', name)
        if m: return 4 * int(m.group(1)) + {'lt': 0, 'gt': 1, 'eq': 2, 'un': 3, 'so': 3}[m.group(2)]
        return int(name, 0)
    # --- effective address / immediates (handles relocs)
    def imm(self, s, rel, kind):
        # kind: 'ha','lo' for relocation handling
        return None
    def resolve(self, rel):
        t, s = rel; name, add = parse_sym(s)
        lb = local_base(name)
        if lb is not None: return lb + add
        if name in LOCALSYM: return LOCALSYM[name] + add
        name = ALIAS.get(name, name)
        a = symaddr(name)
        if a is None: raise Halt('unknown symbol ' + name)
        return a + add
    def ea(self, s, rel):
        s = s.strip()
        m = re.match(r'(.*)@(l|sda21|ha)\((r\d+|0)\)$', s)
        if m:
            sym = m.group(1); a = symaddr(sym)
            if a is None: raise Halt('sym ' + sym)
            kind = m.group(2); base = self.gr(m.group(3))
            if kind == 'sda21': return a & M32
            return (base + self.sgn16(a & 0xffff)) & M32
        m = re.match(r'(-?(?:0x)?[0-9a-fA-F]*)\((r\d+|0)\)$', s)
        if m:
            off = int(m.group(1), 0) if m.group(1) not in ('', '-') else 0
            if rel:
                t, sy = rel; a = self.resolve(rel)
                if t == 'R_PPC_EMB_SDA21': return a & M32
                if t == 'R_PPC_ADDR16_LO': return (self.gr(m.group(2)) + self.sgn16(a & 0xffff)) & M32
                if t == 'R_PPC_ADDR16_HA': return a
            return (self.gr(m.group(2)) + off) & M32
        raise Halt('ea ' + s)
    def sgn16(self, v):
        v &= 0xffff; return v - 0x10000 if v & 0x8000 else v
    # --- running
    def target(self, a, rel):
        t = a[-1].strip()
        if t.startswith('.L_'): return self.labels[t]
        if self.ours:
            if rel and rel[1].startswith('.text'):
                return self.amap[parse_sym(rel[1])[1]]
            m = re.match(r'([0-9a-f]+)$', t)
            if m and not rel: return self.amap[int(m.group(1), 16)]
        return None
    def setup_call_regs(self): pass

def f32(x):
    try: return struct.unpack('>f', struct.pack('>f', x))[0]
    except OverflowError: return math.copysign(float('inf'), x)

def hf(*k):
    h = hashlib.md5(repr(k).encode()).digest(); return struct.unpack('>I', h[:4])[0]


STORE_OPS = ('stw', 'stwu', 'stb', 'sth', 'stfs', 'stfd', 'stwx', 'stfsx', 'stfsux', 'stbx', 'sthx', 'stfsu', 'stmw', 'stwux', 'sthux', 'stbux', 'stbu', 'sthu')
NOWRITE_OPS = ('cmpw', 'cmpwi', 'cmplw', 'cmplwi', 'fcmpu', 'fcmpo', 'mtlr', 'mtctr', 'cror', 'crnot', 'crmove', 'crclr', 'crset', 'mtcrf')
def vcall_args(ins):
    """For every blrl: the argument registers (r4-r10, f1-f8) the caller set for it. A register
    written in the block before the call and not read again before it is an argument; one that is
    read again (vtable pointer, temporaries) is not."""
    out = {}
    for idx, (op, a, rel, line) in enumerate(ins):
        if op != 'blrl': continue
        later = set(); args = set(); done = set()
        j = idx - 1
        while j >= 0:
            o, aa, _, ln = ins[j]
            if o in ('bl', 'blrl', 'b', 'blr') or o.startswith('b') and o not in ('bl',) and not o.startswith('blr') and o[1:2] in ('e', 'n', 'g', 'l', 's', 'd'):
                break
            regs = [re.findall(r'\b([rf]\d+)\b', x) for x in aa]
            if o in STORE_OPS or o in NOWRITE_OPS or not aa:
                for rs in regs:
                    later.update(rs)
            else:
                dst = regs[0][0] if regs and regs[0] else None
                if dst and dst not in done:
                    done.add(dst)
                    if dst not in later and (re.match(r'r([4-9]|10)$', dst) or re.match(r'f[1-8]$', dst)):
                        args.add(dst)
                for rs in regs[1:]:
                    later.update(rs)
            j -= 1
        out[idx] = args
    return out

def run(mc, protos, sigi, sigf, max_steps=300000):
    ins = mc.ins; i = 0; r = mc.r; f = mc.f
    SENT = 0xdead0000
    mc.lr = SENT
    def callret(name, argregs, is_virtual=False, vargs=None):
        if name in KNOWN_PURE:
            mc.f[1] = f32(KNOWN_PURE[name](f[1], f[2]))
            if os.environ.get('PPCTRACEF'): print(('O' if not mc.ours else 'U'), 'pure', name, repr(f[1]), repr(f[2]), '->', repr(mc.f[1]))
            for q in range(4, 13): mc.r[q] = 0
            mc.dirty = set(); mc.fdirty = set()
            return
        key = name
        mc.callcount[key] += 1; n = mc.callcount[key]
        oname = ('fn_' + name[2:].upper()) if is_virtual and name.startswith('V@') else name   # a virtual call to a known function (pinned vtable) uses that function's '// out' widths
        # snapshot stack pointer args
        rec = [name]
        proto = protos.get(name)
        if is_virtual or proto is None:
            ni, nf = 1, 0
            pi = None
        else:
            ni = sum(1 for t in proto if t != 'f'); nf = sum(1 for t in proto if t == 'f')
        vals = []
        for k in range(min(ni, 8)):
            v = r[3 + k]
            if mc.sp0 - 0x4000 <= v < mc.sp0 + 0x1000:
                wd = INS.get(name, {}).get(k, 0 if k in OUTS.get(name, {}) else 4)
                if name in KNOWN_SIZEARG and k < KNOWN_SIZEARG[name]:
                    wd = min(64, (r[3 + KNOWN_SIZEARG[name]] + 3) // 4)
                snap = [(mc.rd(v + 4 * q, 4) if all(((v + 4 * q + z) & M32) in mc.stackw and ((v + 4 * q + z) & M32) not in mc.saves for z in range(4)) else None) for q in range(wd)]
                for q_ in IGN.get(name, {}).get(k, ()):
                    if q_ < len(snap): snap[q_] = 0x1D0E1D0E
                # a frame pointer stored inside the record (a query holding the address of a local matrix) is layout-dependent:
                # snapshot 16 words behind it too, so the comparison can match contents instead of addresses
                deep = {}
                for q, w in enumerate(snap):
                    if w is not None and mc.sp0 - 0x4000 <= w < mc.sp0 + 0x1000:
                        deep[q] = tuple((mc.rd(w + 4 * z, 4) if all(((w + 4 * z + y) & M32) in mc.stackw for y in range(4)) else None) for z in range(16))
                vals.append(('stk', tuple(snap), k in INS.get(name, {}), deep))
            else: vals.append(v)
        fv = [f[1 + k] for k in range(min(nf, 8))]
        vstk = {}
        if is_virtual:
            for k in range(0, 8):
                v = r[3 + k]
                if mc.sp0 - 0x4000 <= v < mc.sp0 + 0x1000:
                    if k in OUTS.get(oname, {}) and oname != name: vstk[3 + k] = tuple(None for q in range(16)); continue
                    vstk[3 + k] = tuple((mc.rd(v + 4 * q, 4) if all(((v + 4 * q + z) & M32) in mc.stackw and ((v + 4 * q + z) & M32) not in mc.saves for z in range(4)) else None) for q in range(16))
        if WRITELOG: mc.events.append(('C', name, tuple(r[3 + k] & M32 for k in range(8)), sorted(mc.dirty & set(range(3, 11))), [(k_, f[k_]) for k_ in sorted(mc.fdirty & set(range(1, 9)))]))
        mc.calls.append((name, tuple(vals), tuple(fv), mc.dirty & set(range(3, 11)), mc.fdirty & set(range(1, 9)), tuple(r[3 + k] for k in range(8)), tuple(f[1 + k] for k in range(8)), vstk, vargs))
        # results
        # PPC_SEEDSTUB=1: stub results also vary with the trial seed (by default they depend only on
        # (callee, call number), so a branch on a stub result takes the same path in every trial).
        sk = (mc.seed,) if SEEDSTUB else ()
        rv = hf(name, n, 1, *sk) % 7 if hf(name, n, 9, *sk) % 3 else hf(name, n, 2, *sk) % 100000
        if name in RANGE:
            lo_, hi_ = (struct.unpack('>i', struct.pack('>I', r[3 + q] & M32))[0] for q in RANGE[name])
            rv = (lo_ + hf(name, n, 4) % (hi_ - lo_ + 1)) & M32 if hi_ >= lo_ else lo_ & M32
        for k_, o_ in SETS.get(name, []):
            hv = hf(name, n, 60 + k_, mc.seed)
            mc.wr((r[3 + k_] + o_) & M32, 4, (0x96000000 + 0x1000 * (hv % 61)) if hv % 4 else 0)
        for pr_ in filter(None, os.environ.get('PPC_RET', '').split(',')):   # PPC_RET=NAME=VAL[,...]: that stub returns VAL
            n_, v_ = pr_.split('=')
            if n_ == name: rv = int(v_, 0) & M32
        if name in ('fn_801BB8D8', 'fn_801BB95C') and not any(p_.split('=')[0] == name for p_ in filter(None, os.environ.get('PPC_RET', '').split(','))):
            mc.nalloc = getattr(mc, 'nalloc', 0) + 1
            rv = (0x93000000 + 0x4000 * mc.nalloc) & M32   # operator new / new[] share one counter (aliasing blocks broke array nodes): a distinct valid block per call (small-int stub results are not pointers)
        if is_virtual and os.environ.get('PPC_VRET'):   # PPC_VRET=VAL: every virtual call returns VAL
            rv = int(os.environ['PPC_VRET'], 0) & M32
        if name in RETSYM and hf(name, n, 5, mc.seed) % 3:
            rv = symaddr(RETSYM[name]) & M32
        rf = ((hf(name, n, 3, *sk) % 2000) - 1000) / 500.0
        for pr_ in filter(None, os.environ.get('PPC_RETF', '').split(',')):   # PPC_RETF=NAME=X[,...]: that stub returns the float X in f1
            n_, v_ = pr_.split('=')
            if n_ == name: rf = float(v_)
        # fill memory behind stack pointer args deterministically
        for k in range(9):
            v = r[3 + k] if k < 8 else (mc.rd((r[1] + 8) & M32, 4) if 8 in OUTS.get(oname, {}) else 0)   # k == 8: the 9th integer argument lives at 8(r1)
            if mc.sp0 - 0x4000 <= v < mc.sp0 + 0x1000 and k in OUTS.get(oname, {}):
                for q in range(OUTS[oname][k]):
                    x = f32(((hf(name, n, 50 + k, q) % 4000) - 2000) / 1000.0)
                    mc.wb(v + 4 * q + 0, 0); 
                    w = struct.unpack('>I', struct.pack('>f', x))[0]
                    for z in range(4): mc.mem[(v + 4 * q + z) & M32] = (w >> (8 * (3 - z))) & 0xff
                    for z in range(4): mc.stackw.add((v + 4 * q + z) & M32)
        if is_virtual and os.environ.get('PPC_VZERO'):   # PPC_VZERO=N: a virtual call zero-fills N words behind every stack-pointer argument r4.. (flag/out values read as 0)
            for k in range(1, 8):
                v = r[3 + k]
                if mc.sp0 - 0x4000 <= v < mc.sp0 + 0x1000:
                    for q in range(int(os.environ['PPC_VZERO'])):
                        ad = (v + 4 * q) & M32
                        for z in range(4):
                            mc.mem[(ad + z) & M32] = 0
                            mc.stackw.add((ad + z) & M32)
        elif is_virtual and VFILL is not None:
            for k in range(0, 8):
                v = r[3 + k]
                if mc.sp0 - 0x4000 <= v < mc.sp0 + 0x1000:
                    for q in range(VFILL):
                        ad = (v + 4 * q) & M32
                        if k != 0 and not VFORCE and any(((ad + z) & M32) in mc.stackw or ((ad + z) & M32) in mc.saves for z in range(4)): continue
                        x = f32(((hf(name, n, 50 + k, q) % 4000) - 2000) / 1000.0)
                        w = struct.unpack('>I', struct.pack('>f', x))[0]
                        for z in range(4):
                            mc.mem[(ad + z) & M32] = (w >> (8 * (3 - z))) & 0xff
                            mc.stackw.add((ad + z) & M32)
        elif is_virtual or name not in OUTS:
            # round-robin by word index, so a word is filled for the pointer it is nearest to
            # (independent of how the two versions lay out their locals)
            filled = set()
            # PPC_ARGFILL=1: a direct call with a known prototype only fills behind its real argument registers
            # (otherwise a dead register that happens to hold a stack address in one version fills that memory)
            kmax_ = min(ni, 8) if (os.environ.get('PPC_ARGFILL') and not is_virtual and proto is not None) else 8
            vaf_ = bool(os.environ.get('PPC_VARGFILL')) and is_virtual and vargs is not None   # PPC_VARGFILL=1: a virtual call only fills behind its arity-scanned argument registers
            for q in range(16):
              for k in range(0, kmax_):
                v = r[3 + k]
                if vaf_ and k > 0 and ('r%d' % (3 + k)) not in vargs: continue
                if mc.sp0 - 0x4000 <= v < mc.sp0 + 0x1000:
                    if True:
                        ad = (v + 4 * q) & M32
                        if ad in filled or any(((ad + z) & M32) in mc.stackw or ((ad + z) & M32) in mc.saves for z in range(4)): continue
                        filled.add(ad)
                        x = f32(((hf(name, n, 50 + k, q) % 4000) - 2000) / 1000.0)
                        w = struct.unpack('>I', struct.pack('>f', x))[0]
                        for z in range(4): mc.mem[(ad + z) & M32] = (w >> (8 * (3 - z))) & 0xff
            for ad in filled:
                for z in range(4): mc.stackw.add((ad + z) & M32)
        # real semantics for memset / strncpy-like (fn_80191044) into STACK buffers: the random fill above
        # would otherwise leave layout-dependent garbage that a later struct copy reads back
        if name in ('memset', 'fn_80191044') and mc.sp0 - 0x4000 <= r[3] < mc.sp0 + 0x1000:
            dst_, cnt_ = r[3] & M32, min(r[5] & M32, 0x400)
            if name == 'memset':
                bs_ = [r[4] & 0xff] * cnt_
            else:
                bs_ = []; src_ = r[4] & M32; ended_ = False
                for q_ in range(cnt_):
                    b_ = 0 if ended_ else mc.rb((src_ + q_) & M32)
                    if b_ == 0: ended_ = True
                    bs_.append(b_)
            for q_, b_ in enumerate(bs_):
                mc.mem[(dst_ + q_) & M32] = b_
                mc.stackw.add((dst_ + q_) & M32)
        if name == 'fn_8023DE0C':   # model of the list constructor: head 0, allocator r4 at +4, vptr at +8
            lst_ = r[3] & M32
            mc.wr(lst_, 4, 0); mc.wr((lst_ + 4) & M32, 4, r[4] & M32); mc.wr((lst_ + 8) & M32, 4, 0x803814A8)
        if name == 'fn_8023DEF8':   # model of the intrusive list push: new node (obj, owner list +0xc, prev +0x10, next +0x14) becomes the head
            lst, obj_ = r[3] & M32, r[4] & M32
            nd = (0x92010000 + 0x40 * getattr(mc, 'nodeN', 0)) & M32; mc.nodeN = getattr(mc, 'nodeN', 0) + 1
            old = mc.rd(lst, 4)
            mc.wr(nd, 4, obj_); mc.wr(nd + 0xc, 4, lst); mc.wr(nd + 0x10, 4, 0); mc.wr(nd + 0x14, 4, old); mc.wr(lst, 4, nd)
            if old: mc.wr((old + 0x10) & M32, 4, nd)
        if name == 'fn_8023E5B8':   # model of the node move: unlink from node+0xc's list, link into list r4 (after node r5, or at the head)
            nd, dst, aft = r[3] & M32, r[4] & M32, r[5] & M32
            src, prv, nxt = mc.rd((nd + 0xc) & M32, 4), mc.rd((nd + 0x10) & M32, 4), mc.rd((nd + 0x14) & M32, 4)
            if prv: mc.wr((prv + 0x14) & M32, 4, nxt)
            elif src: mc.wr(src & M32, 4, nxt)
            if nxt: mc.wr((nxt + 0x10) & M32, 4, prv)
            mc.wr((nd + 0xc) & M32, 4, dst)
            if aft:
                an = mc.rd((aft + 0x14) & M32, 4)
                mc.wr((nd + 0x10) & M32, 4, aft); mc.wr((nd + 0x14) & M32, 4, an); mc.wr((aft + 0x14) & M32, 4, nd)
                if an: mc.wr((an + 0x10) & M32, 4, nd)
            else:
                old = mc.rd(dst, 4)
                mc.wr((nd + 0x10) & M32, 4, 0); mc.wr((nd + 0x14) & M32, 4, old); mc.wr(dst, 4, nd)
                if old: mc.wr((old + 0x10) & M32, 4, nd)
        if name == 'fn_8000FBA0':   # real semantics of the callee: copy 16 words (Mtx44) from r4 to r3
            d_, s_ = r[3] & M32, r[4] & M32
            for q in range(16):
                w_ = mc.rd(s_ + 4 * q, 4)
                for z in range(4): mc.mem[(d_ + 4 * q + z) & M32] = (w_ >> (8 * (3 - z))) & 0xff
                for z in range(4): mc.stackw.add((d_ + 4 * q + z) & M32)
                if ((s_ + 4 * q) & M32) in mc.fstored: mc.fstored.add((d_ + 4 * q) & M32)   # a float copied stays a float
        # PPC_AFTER=NAME:aK+O1>+O2=VAL[;...]: after a stubbed call to NAME, store VAL at
        # *(argK + O1) + O2 (each '>+O' dereferences once more), e.g. make an "add element" stub
        # bump the container's count so a following getter terminates. Runs after the stub has
        # filled its stack out-parameters, so a chain may start at an output pointer.
        if not hasattr(mc, 'ncall'): mc.ncall = {}
        mc.ncall[name] = mc.ncall.get(name, 0) + 1
        for pa in filter(None, os.environ.get('PPC_AFTER', '').split(';')):
            m_ = re.match(r'([\w@]+)(?:#(\d+))?:(?:a(\d+)|(0x[0-9a-fA-F]+))((?:[+>]+(?:0x)?[0-9a-fA-F]+)*)=(\S+)$', pa)   # NAME#N: only the N-th call of NAME
            if not m_ or m_.group(1) != name: continue
            if m_.group(2) and int(m_.group(2)) != mc.ncall[name]: continue
            # aK is 1-based (a1 = r3), as in PPC_ARGS; 0xADDR starts the chain at an absolute address (globals, task blocks)
            ad_ = r[2 + int(m_.group(3))] if m_.group(3) else int(m_.group(4), 16)
            m_ = type('M', (), {'group': (lambda self, k, g=m_: g.group(k + 1 if k >= 4 else k))})()
            for op_, off_ in re.findall(r'(>?\+)((?:0x)?[0-9a-fA-F]+)', m_.group(4)):
                if op_.startswith('>'): ad_ = mc.rd(ad_ & M32, 4)
                ad_ = (ad_ + int(off_, 0)) & M32
            mc.wr(ad_, 4, int(m_.group(5), 0) & M32)
        for ps_ in filter(None, os.environ.get('PPC_RETSEQ', '').split(',')):   # PPC_RETSEQ=NAME=V1/V2/..[,...]: the N-th call of NAME returns VN (the last value repeats)
            n_, v_ = ps_.split('=')
            if n_ == name:
                vs_ = v_.split('/'); rv = int(vs_[min(mc.ncall[name], len(vs_)) - 1], 0) & M32
        for ps_ in filter(None, os.environ.get('PPC_RETFSEQ', '').split(',')):   # PPC_RETFSEQ=NAME=X1/X2/..: the N-th call returns the float XN in f1 (0x.. = bit pattern; the last value repeats)
            n_, v_ = ps_.split('=')
            if n_ == name:
                vs_ = v_.split('/'); x_ = vs_[min(mc.ncall[name], len(vs_)) - 1]
                rf = struct.unpack('>f', struct.pack('>I', int(x_, 16) & M32))[0] if x_.startswith('0x') else float(x_)
        if name in KNOWN_COPY:   # plain word copies (matrix copy helpers): performed for real after the stub, dst = r3, src = r4
            for q_ in range(KNOWN_COPY[name]):
                mc.wr((r[3] + 4 * q_) & M32, 4, mc.rd((r[4] + 4 * q_) & M32, 4))
                if ((r[4] + 4 * q_) & M32) in mc.fstored: mc.fstored.add((r[3] + 4 * q_) & M32)   # a float copied stays a float
        if WRITELOG: mc.events.append(('R', rv & M32))
        mc.r[3] = rv; mc.f[1] = f32(rf)
        for q in range(4, 13): mc.r[q] = hf(name, n, 10 + q) & M32
        for q in range(2, 14): mc.f[q] = f32(((hf(name, n, 30 + q) % 2000) - 1000) / 500.0)
        for k in range(3, 11):
            v = ([0] * 3 + list(rec_args))[k] if False else None
        mc.dirty = set(); mc.fdirty = set()
        mc.calls[-1] = mc.calls[-1] + (rv, f32(rf))
        if STOPCALL and STOPCALL.split(':')[0] == name and mc.ncall[name] >= int(STOPCALL.split(':')[1]): raise StopRun()
    steps = 0
    while True:
        steps += 1
        if STOPLBL and not mc.ours and i == mc.labels.get(STOPLBL, -1): return (mc.r[20] & M32 if os.environ.get('PPC_STOPRET') == 'r20' else 0), 0.0   # PPC_STOP=.L_xxx: end the original's run at a region boundary (the unit returns at the same point)
        mc.exec.add(i)
        if steps > max_steps: raise Halt('step limit')
        if i >= len(ins): raise Halt('fell off')
        op, a, rel, line = ins[i]
        nxt = i + 1
        mc.cur = (i, op, a)
        if os.environ.get('PPCTRACE') and op in ('fcmpu','cror','bso','bne','bgt','stw') : print(('O' if not mc.ours else 'U'), i, op, a, ['%g' % mc.f[int(x[1:])] for x in a[-2:]] if op=='fcmpu' else '')
        if os.environ.get('PPCTRACEF') and op == 'stfs':   # float stores outside the stack: value per side
            print(('O' if not mc.ours else 'U'), op, a, repr(mc.f[int(a[0][1:])]))
        def A(k): return a[k]
        try:
            if op in ('mr', 'mr.'):
                v = mc.gr(a[1]); mc.sr(a[0], v)
                if op.endswith('.'): s = mc.sgn(v); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op == 'li': mc.sr(a[0], symaddr(a[1][:-6]) if a[1].endswith('@sda21') else num(a[1]) if not rel else mc.resolve(rel))
            elif op == 'lis':
                if a[1].endswith('@ha'):
                    ad = symaddr(a[1][:-3]); 
                    if ad is None: raise Halt('sym ' + a[1])
                    mc.sr(a[0], (((ad + 0x8000) >> 16) & 0xffff) << 16)
                elif rel and rel[0] == 'R_PPC_ADDR16_HA':
                    ad = mc.resolve(rel); mc.sr(a[0], (((ad + 0x8000) >> 16) & 0xffff) << 16)
                else: mc.sr(a[0], (num(a[1]) & 0xffff) << 16)
            elif op in ('addi', 'subi'):
                x = mc.gr(a[1]); t = a[2]
                if t.endswith('@l'):
                    ad = symaddr(t[:-2]); 
                    if ad is None: raise Halt('sym ' + t)
                    v = x + mc.sgn16(ad & 0xffff)
                elif rel and rel[0] == 'R_PPC_ADDR16_LO':
                    v = x + mc.sgn16(mc.resolve(rel) & 0xffff)
                elif rel and rel[0] == 'R_PPC_EMB_SDA21':
                    v = mc.resolve(rel)
                elif t.endswith('@sda21'):
                    v = symaddr(t[:-6])
                else:
                    v = x + (-num(t) if op == 'subi' else num(t))
                mc.sr(a[0], v)
            elif op in ('addis', 'subis'):   # subis rD, rA, v is addis with the negated immediate
                x = mc.gr(a[1]); t = a[2]
                if t.endswith('@ha'): v = x + ((((symaddr(t[:-3]) + 0x8000) >> 16) & 0xffff) << 16)
                elif rel and rel[0] == 'R_PPC_ADDR16_HA': v = x + ((((mc.resolve(rel) + 0x8000) >> 16) & 0xffff) << 16)
                else: v = x + (((-num(t) if op == 'subis' else num(t)) & 0xffff) << 16)
                mc.sr(a[0], v)
            elif op == 'add': mc.sr(a[0], mc.gr(a[1]) + mc.gr(a[2]))
            elif op == 'add.':
                v = (mc.gr(a[1]) + mc.gr(a[2])) & M32; mc.sr(a[0], v); s = mc.sgn(v); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op in ('subf', 'subf.'):
                v = (mc.gr(a[2]) - mc.gr(a[1])) & M32; mc.sr(a[0], v)
                if op.endswith('.'): s = mc.sgn(v); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op == 'subfc':
                x, y = mc.gr(a[1]), mc.gr(a[2]); v = (y - x) & M32; mc.ca = 1 if y >= x else 0; mc.sr(a[0], v)
            elif op == 'subfe':
                x, y = mc.gr(a[1]), mc.gr(a[2]); t = (~x & M32) + y + mc.ca; mc.ca = 1 if t > M32 else 0; mc.sr(a[0], t)
            elif op in ('adde', 'adde.'):
                x, y = mc.gr(a[1]), mc.gr(a[2]); t = x + y + mc.ca; mc.ca = 1 if t > M32 else 0; mc.sr(a[0], t)
                if op.endswith('.'): s = mc.sgn(t & M32); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op == 'subfic':
                y = num(a[2]) & M32; x = mc.gr(a[1]); mc.sr(a[0], y - x); mc.ca = 1 if y >= x else 0
            elif op in ('addic', 'addic.', 'subic', 'subic.'):
                x = mc.gr(a[1]); k = num(a[2]); k = -k if op.startswith('subic') else k
                t = x + (k & M32); mc.ca = 1 if t > M32 else 0; v = t & M32; mc.sr(a[0], v)
                if op.endswith('.'): s = mc.sgn(v); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op == 'neg': mc.sr(a[0], -mc.gr(a[1]))
            elif op == 'cntlzw': mc.sr(a[0], 32 - (mc.gr(a[1]) & M32).bit_length())
            elif op == 'not': mc.sr(a[0], ~mc.gr(a[1]) & M32)
            elif op == 'mulli': mc.sr(a[0], mc.sgn(mc.gr(a[1])) * num(a[2]))
            elif op in ('mullw', 'mullw.'):
                t = mc.sgn(mc.gr(a[1])) * mc.sgn(mc.gr(a[2])); mc.sr(a[0], t)
                if op.endswith('.'): s = mc.sgn(t & M32); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op == 'mulhw': mc.sr(a[0], (mc.sgn(mc.gr(a[1])) * mc.sgn(mc.gr(a[2]))) >> 32)
            elif op == 'divw':
                y = mc.sgn(mc.gr(a[2])); x = mc.sgn(mc.gr(a[1])); mc.sr(a[0], int(x / y) if y else 0)
            elif op == 'divwu':
                y = mc.gr(a[2]); x = mc.gr(a[1]); mc.sr(a[0], (x // y) if y else 0)
            elif op == 'mulhwu': mc.sr(a[0], (mc.gr(a[1]) * mc.gr(a[2])) >> 32)
            elif op in ('and', 'and.', 'or', 'or.', 'xor', 'xor.', 'andc', 'andc.', 'nor', 'nor.'):
                x, y = mc.gr(a[1]), mc.gr(a[2])
                v = {'and': x & y, 'and.': x & y, 'or': x | y, 'or.': x | y, 'xor': x ^ y, 'xor.': x ^ y, 'andc': x & ~y, 'andc.': x & ~y, 'nor': ~(x | y), 'nor.': ~(x | y)}[op] & M32
                mc.sr(a[0], v)
                if op.endswith('.'): s = mc.sgn(v); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op in ('ori', 'xori', 'oris', 'xoris', 'andi.', 'andis.'):
                x = mc.gr(a[1]); k = num(a[2]) & 0xffff
                if op.endswith('is') or op == 'andis.': k <<= 16
                v = (x | k) if op.startswith('or') else (x ^ k) if op.startswith('xor') else (x & k)
                mc.sr(a[0], v)
                if op.startswith('andi') or op == 'andis.': s = mc.sgn(v); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op in ('slwi', 'srwi', 'slw', 'srw', 'srawi', 'sraw', 'srwi.', 'slwi.', 'srawi.', 'sraw.', 'slw.', 'srw.'):
                x = mc.gr(a[1])
                if op in ('slwi', 'slwi.'): v = x << num(a[2])
                elif op in ('srwi', 'srwi.'): v = x >> num(a[2])
                elif op in ('slw', 'slw.'): k = mc.gr(a[2]) & 0x3f; v = (x << k) if k < 32 else 0
                elif op in ('srw', 'srw.'): k = mc.gr(a[2]) & 0x3f; v = (x >> k) if k < 32 else 0
                elif op in ('srawi', 'srawi.'):
                    k = num(a[2]); s = mc.sgn(x); v = s >> k; mc.ca = 1 if (s < 0 and (x & ((1 << k) - 1))) else 0
                else:
                    k = mc.gr(a[2]) & 0x3f; s = mc.sgn(x); v = s >> min(k, 31); mc.ca = 1 if (s < 0 and k and (x & ((1 << min(k, 32)) - 1))) else 0
                mc.sr(a[0], v)
                if op.endswith('.'): s = mc.sgn(v & M32); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op.rstrip('.') in ('clrlwi', 'clrrwi', 'extrwi', 'rlwinm', 'clrlslwi', 'rotlwi', 'rlwimi', 'extlwi', 'insrwi'):
                bop = op.rstrip('.')
                x = mc.gr(a[1])
                def rot(x, n): n &= 31; return ((x << n) | (x >> (32 - n))) & M32 if n else x
                def mask(mb, me):
                    if mb <= me: return ((M32 >> mb) & (M32 << (31 - me))) & M32
                    return (((M32 >> mb)) | ((M32 << (31 - me)) & M32)) & M32
                if bop == 'clrlwi': v = x & (M32 >> num(a[2]))
                elif bop == 'clrrwi': v = x & (M32 << num(a[2]) & M32)
                elif bop == 'extrwi': n, b = num(a[2]), num(a[3]); v = rot(x, b + n) & mask(32 - n, 31)
                elif bop == 'rlwinm': v = rot(x, num(a[2])) & mask(num(a[3]), num(a[4]))
                elif bop == 'clrlslwi': b, n = num(a[2]), num(a[3]); v = rot(x, n) & mask(b - n, 31 - n)
                elif bop == 'rotlwi': v = rot(x, num(a[2]))
                elif bop == 'extlwi': n, b = num(a[2]), num(a[3]); v = rot(x, b) & mask(0, n - 1)
                elif bop in ('rlwimi', 'insrwi'):
                    if bop == 'rlwimi': sh, mb, me = num(a[2]), num(a[3]), num(a[4])
                    else: n, b = num(a[2]), num(a[3]); sh, mb, me = (32 - b - n) & 31, b, b + n - 1
                    m = mask(mb, me); v = (rot(x, sh) & m) | (mc.gr(a[0]) & ~m & M32)
                else: raise Halt(op)
                mc.sr(a[0], v)
                if op.endswith('.'): s = mc.sgn(v & M32); mc.setcr(0, s < 0, s > 0, s == 0)
            elif op in ('extsb', 'extsh'):
                x = mc.gr(a[1]); k = 8 if op == 'extsb' else 16; x &= (1 << k) - 1
                if x & (1 << (k - 1)): x -= 1 << k
                mc.sr(a[0], x)
            elif op in ('cmpwi', 'cmpw', 'cmplwi', 'cmplw'):
                aa = list(a)
                fld = 0
                if aa[0].startswith('cr') and len(aa) == 3: fld = int(aa[0][2:]); aa = aa[1:]
                x = mc.gr(aa[0]); y = mc.gr(aa[1]) if op in ('cmpw', 'cmplw') else num(aa[1])
                if op in ('cmpw', 'cmpwi'): x, y = mc.sgn(x), mc.sgn(y)
                else: x, y = x & M32, y & M32
                mc.setcr(fld, x < y, x > y, x == y)
            elif op == 'fcmpu':
                aa = list(a); fld = 0
                if aa[0].startswith('cr'): fld = int(aa[0][2:]); aa = aa[1:]
                x, y = mc.f[int(aa[0][1:])], mc.f[int(aa[1][1:])]
                if math.isnan(x) or math.isnan(y): mc.setcr(fld, 0, 0, 0, 1)
                else: mc.setcr(fld, x < y, x > y, x == y, 0)
            elif op in ('cror', 'crand', 'crxor', 'crnor', 'crnot', 'crmove', 'crclr', 'crset', 'mcrf'):
                if op == 'cror': mc.cr[mc.crbit(a[0])] = mc.cr[mc.crbit(a[1])] | mc.cr[mc.crbit(a[2])]
                elif op == 'crclr': mc.cr[mc.crbit(a[0])] = 0
                elif op == 'crset': mc.cr[mc.crbit(a[0])] = 1
                elif op == 'crand': mc.cr[mc.crbit(a[0])] = mc.cr[mc.crbit(a[1])] & mc.cr[mc.crbit(a[2])]
                elif op == 'crxor': mc.cr[mc.crbit(a[0])] = mc.cr[mc.crbit(a[1])] ^ mc.cr[mc.crbit(a[2])]
                elif op == 'crnor': mc.cr[mc.crbit(a[0])] = 1 - (mc.cr[mc.crbit(a[1])] | mc.cr[mc.crbit(a[2])])
                elif op == 'crnot': mc.cr[mc.crbit(a[0])] = 1 - mc.cr[mc.crbit(a[1])]
                elif op == 'crmove': mc.cr[mc.crbit(a[0])] = mc.cr[mc.crbit(a[1])]
                elif op == 'mcrf': 
                    d, s_ = int(a[0][2:]), int(a[1][2:]); mc.cr[4 * d:4 * d + 4] = mc.cr[4 * s_:4 * s_ + 4]
                else: raise Halt(op)
            elif op == 'mfcr':
                v = 0
                for k in range(32): v = (v << 1) | (mc.cr[k] & 1)
                mc.sr(a[0], v)
            elif op == 'mtcrf':
                m_ = num(a[0]); v = mc.gr(a[1])
                for fld in range(8):
                    if m_ & (0x80 >> fld):
                        for b in range(4): mc.cr[4 * fld + b] = (v >> (31 - (4 * fld + b))) & 1
            elif op == 'mflr': mc.sr(a[0], mc.lr)
            elif op == 'mtlr': mc.lr = mc.gr(a[0])
            elif op == 'mtctr': mc.ctr = mc.gr(a[0])
            elif op == 'mfctr': mc.sr(a[0], mc.ctr)
            elif op in ('lwz', 'lhz', 'lha', 'lbz', 'lwzu', 'lhzu', 'lbzu'):
                ea = mc.ea(a[1], rel); n = {'w': 4, 'h': 2, 'b': 1}[op[1]]
                v = mc.rd(ea, n)
                if op == 'lha' and v & 0x8000: v -= 0x10000
                if op.endswith('u'): mc.sr(re.match(r'.*\((r\d+)\)', a[1]).group(1), ea)
                mc.sr(a[0], v)
                if n == 4 and (ea & M32) in mc.fstored: mc.fbits.add(int(a[0][1:]))
            elif op in ('lwzx', 'lhzx', 'lbzx', 'lhax', 'lwzux', 'lhzux', 'lbzux', 'lhaux'):
                ea = (mc.gr(a[1]) + mc.gr(a[2])) & M32; n = {'w': 4, 'h': 2, 'b': 1}[op[1]]
                v = mc.rd(ea, n)
                if op in ('lhax', 'lhaux') and v & 0x8000: v -= 0x10000
                if op.endswith('ux'): mc.sr(a[1], ea)
                mc.sr(a[0], v)
                if n == 4 and (ea & M32) in mc.fstored: mc.fbits.add(int(a[0][1:]))
            elif op in ('stw', 'sth', 'stb', 'stwu', 'sthu', 'stbu'):
                ea = mc.ea(a[1], rel); n = {'w': 4, 'h': 2, 'b': 1}[op[2]]
                mc.wr(ea, n, mc.gr(a[0]) & ((1 << (8 * n)) - 1))
                if n == 4 and int(a[0][1:]) in mc.fbits: mc.fstored.add(ea & M32)   # a float copied through a GPR stays a float
                if op.endswith('u'): mc.sr(re.match(r'.*\((r\d+)\)', a[1]).group(1), ea)
            elif op in ('stwx', 'sthx', 'stbx', 'stwux', 'sthux', 'stbux'):
                ea = (mc.gr(a[1]) + mc.gr(a[2])) & M32; n = {'w': 4, 'h': 2, 'b': 1}[op[2]]
                mc.wr(ea, n, mc.gr(a[0]) & ((1 << (8 * n)) - 1))
                if n == 4 and int(a[0][1:]) in mc.fbits: mc.fstored.add(ea & M32)
                if op.endswith('ux'): mc.sr(a[1], ea)   # indexed with update: rA = EA
            elif op == 'lmw':
                ea = mc.ea(a[1], rel)
                for k in range(int(a[0][1:]), 32): mc.sr('r%d' % k, mc.rd(ea, 4)); ea += 4
            elif op == 'stmw':
                ea = mc.ea(a[1], rel)
                for k in range(int(a[0][1:]), 32):
                    mc.wr(ea, 4, mc.r[k])
                    for z in range(4): mc.saves.add((ea + z) & M32)
                    ea += 4
            elif op in ('lfs', 'lfd', 'lfsu', 'lfsx', 'lfsux'):
                if op in ('lfsx',): ea = (mc.gr(a[1]) + mc.gr(a[2])) & M32
                elif op == 'lfsux': ea = (mc.gr(a[1]) + mc.gr(a[2])) & M32; mc.sr(a[1], ea)
                else:
                    ea = mc.ea(a[1], rel)
                    if op == 'lfsu': mc.sr(re.match(r'.*\((r\d+)\)', a[1]).group(1), ea)
                mc.sf(a[0], mc.rdf64(ea) if op == 'lfd' else mc.rdf32(ea))
            elif op in ('stfs', 'stfd', 'stfsu', 'stfsx', 'stfsux'):
                if op == 'stfsx': ea = (mc.gr(a[1]) + mc.gr(a[2])) & M32
                elif op == 'stfsux': ea = (mc.gr(a[1]) + mc.gr(a[2])) & M32; mc.sr(a[1], ea)
                else:
                    ea = mc.ea(a[1], rel)
                    if op == 'stfsu': mc.sr(re.match(r'.*\((r\d+)\)', a[1]).group(1), ea)
                x = mc.f[int(a[0][1:])]
                if op == 'stfd' and int(a[0][1:]) >= 14 and not mc.calls:
                    for z in range(8): mc.saves.add((ea + z) & M32)
                if op == 'stfd': mc.wrf64(ea, x)
                else: mc.wrf32(ea, x)
            elif op == 'fmr': mc.sf(a[0], mc.f[int(a[1][1:])])
            elif op == 'fneg': mc.sf(a[0], -mc.f[int(a[1][1:])])
            elif op == 'fabs': mc.sf(a[0], abs(mc.f[int(a[1][1:])]))
            elif op == 'frsp': mc.sf(a[0], f32(mc.f[int(a[1][1:])]))
            elif op == 'fctiwz':
                x = mc.f[int(a[1][1:])]; v = int(max(-2**31, min(2**31 - 1, x))) if not math.isnan(x) else -2**31
                mc.sf(a[0], struct.unpack('>d', struct.pack('>Q', v & M32))[0])
            elif op in ('fadds', 'fadd', 'fsubs', 'fsub', 'fmuls', 'fmul', 'fdivs', 'fdiv'):
                x, y = mc.f[int(a[1][1:])], mc.f[int(a[2][1:])]
                if op.startswith('fadd'): v = x + y
                elif op.startswith('fsub'): v = x - y
                elif op.startswith('fmul'): v = x * y
                else:
                    try: v = x / y
                    except ZeroDivisionError: v = math.copysign(float('inf'), x) if x else float('nan')
                mc.sf(a[0], f32(v) if op.endswith('s') else v)
            elif op in ('fmadds', 'fmsubs', 'fnmsubs', 'fnmadds', 'fmadd', 'fmsub'):
                x, y, z = mc.f[int(a[1][1:])], mc.f[int(a[2][1:])], mc.f[int(a[3][1:])]
                v = {'fmadds': x * y + z, 'fmadd': x * y + z, 'fmsubs': x * y - z, 'fmsub': x * y - z, 'fnmsubs': -(x * y - z), 'fnmadds': -(x * y + z)}[op]
                mc.sf(a[0], f32(v))
            elif op == 'fsel':
                x = mc.f[int(a[1][1:])]; mc.sf(a[0], mc.f[int(a[2][1:])] if x >= 0 else mc.f[int(a[3][1:])])
            elif op == 'b' or op in ('beq', 'bne', 'blt', 'bgt', 'ble', 'bge', 'bso', 'bns', 'bdnz', 'bdz'):
                aa = list(a); fld = 0
                if op != 'b' and aa and aa[0].startswith('cr') and len(aa) == 2: fld = int(aa[0][2:]); aa = aa[1:]
                t = aa[-1].strip()
                take = False
                if op == 'b': take = True
                elif op == 'beq': take = mc.cr[4 * fld + 2]
                elif op == 'bne': take = not mc.cr[4 * fld + 2]
                elif op == 'blt': take = mc.cr[4 * fld + 0]
                elif op == 'bgt': take = mc.cr[4 * fld + 1]
                elif op == 'ble': take = not mc.cr[4 * fld + 1]
                elif op == 'bge': take = not mc.cr[4 * fld + 0]
                elif op == 'bso': take = mc.cr[4 * fld + 3]
                elif op == 'bns': take = not mc.cr[4 * fld + 3]
                elif op == 'bdnz': mc.ctr = (mc.ctr - 1) & M32; take = mc.ctr != 0
                elif op == 'bdz': mc.ctr = (mc.ctr - 1) & M32; take = mc.ctr == 0
                if take:
                    tg = mc.target([t], rel)
                    if tg is None:
                        # tail call to a function symbol
                        name = ALIAS.get(rel[1] if rel else t, rel[1] if rel else t)
                        if rel: name = ALIAS.get(parse_sym(rel[1])[0], parse_sym(rel[1])[0])
                        callret(name, None); return mc.r[3], mc.f[1]
                    nxt = tg
            elif op in ('blr', 'beqlr', 'bnelr', 'bltlr', 'bgtlr', 'blelr', 'bgelr', 'bsolr', 'bnslr'):
                take = op == 'blr' or (op == 'bsolr' and mc.cr[3]) or (op == 'bnslr' and not mc.cr[3]) or (op == 'beqlr' and mc.cr[2]) or (op == 'bnelr' and not mc.cr[2]) or (op == 'bltlr' and mc.cr[0]) or (op == 'bgtlr' and mc.cr[1]) or (op == 'blelr' and not mc.cr[1]) or (op == 'bgelr' and not mc.cr[0])
                if take:
                    if mc.lr == SENT: return mc.r[3], mc.f[1]
                    raise Halt('blr to %x' % mc.lr)
            elif op == 'bl':
                t = a[0].strip()
                if rel: name = parse_sym(rel[1])[0]
                else: name = t
                if name.startswith('.text'): name = FN
                name = ALIAS.get(name, name)
                callret(name, None)
            elif op == 'blrl':
                if not hasattr(mc, 'vargs'): mc.vargs = vcall_args(ins)
                callret('V@%08x' % mc.lr, None, True, ({'r%d' % q_ for q_ in range(4, 4 + VARGS_OVR)} if VARGS_OVR is not None else mc.vargs.get(i)))
            else:
                raise Halt('unimplemented ' + line)
        except Halt: raise
        except KeyError as e: raise Halt('key %s in %s' % (e, line))
        i = nxt

# ---------- prototypes from the port source ----------
OUTS = {}
INS = {}
FLOATW = {}   # name -> argument indices whose pointee words are floats (`in aN=Wf`)
IGN = {}   # 'ign aN=W' in a declaration comment: word W of the stack struct behind argument aN is undefined in the original (uninitialised stack) and not compared
RANGE = {}  # 'returns a2..a3' in a declaration comment: stub result lies in [arg a2, arg a3]
NULLTERM_VARIADIC = {'fn_8021E898': 1, 'fn_8021E48C': 1}   # name -> named int params; the variadic part is a 0-terminated list
VARIADIC = {}   # variadic callees: name -> number of named integer parameters (the rest is compared by dirty registers)
SETS = {}   # 'sets aN+OFF' in a declaration comment: the stub stores a pointer (0x96000000 + ...) to
            # *(aN + OFF) in three calls of four (0 otherwise), e.g. a query's result list
RETSYM = {} # 'returns &lbl_X' in a declaration comment: stub result is lbl_X's address in two
            # trials of three (otherwise the usual value), so `if (f() == &lbl_X)` takes both paths
SKIP = {}   # 'skip a7' in a declaration comment: argument the original caller leaves unset
# callees whose pointer argument is output-only (contents before the call are not compared and the
# callee result is filled in deterministically): {name: {int-arg index: words}}
KNOWN_OUTS = {
    'fn_802DD678': {2: 3},   # ray vs world: hit point
    'fn_802FC184': {2: 3},   # ray vs objects: hit point
}
# callees comparing/copying memory of a size given by an argument: {name: size arg index}
KNOWN_SIZEARG = {'fn_8019096C': 2, 'memcmp': 2, 'memcpy': 2, 'memmove': 2}
# pure libm functions: evaluated for real (float in f1/f2, result in f1) and left out of the call
# comparison, since their call order may legally differ (g++ evaluates `f(a) - f(b)` either way)
def _safe(fn):
    def g(*a):
        try: return fn(*a)
        except (ValueError, OverflowError): return float('nan')
    return g
KNOWN_PURE = {
    'fn_8018BDD4': _safe(lambda x, y: math.acos(x)),
    'fn_8018C24C': _safe(lambda x, y: math.atan2(x, y)),
    'fn_8018C46C': _safe(lambda x, y: math.exp(x)),
    'fn_8018C698': _safe(lambda x, y: math.fmod(x, y)),   # fmodf
    'fn_8018CF54': _safe(lambda x, y: math.sqrt(x)),
    'fn_8018D04C': _safe(lambda x, y: math.atan(x)),
    'fn_8018D25C': _safe(lambda x, y: math.cos(x)),
    'fn_8018D35C': _safe(lambda x, y: float(math.floor(x))),
    'fn_8018D424': _safe(lambda x, y: math.sin(x)),
}
# callees that only copy N words from r4 to r3: executed (after the call is recorded), so later code reads the copy
KNOWN_COPY = {
    'fn_8000FBA0': 16,   # Mtx44 copy
}
KNOWN_RANGE = {
    'fn_801CDEFC': (1, 2),   # random int in [lo, hi] (state, lo, hi)
}
def ignored_words(m):
    out = set()
    for it in filter(None, os.environ.get('PPC_IGNORE', '').split(',')):
        mm = re.match(r'a(\d+)\+(0x[0-9a-fA-F]+|\d+)$', it.strip())
        if mm: out.add(((m.argv0[int(mm.group(1)) - 1] + int(mm.group(2), 0)) & M32) & ~3)
    return out

def _with_headers(src, seen=None, depth=0):
    """unit text followed by the project headers it includes (declarations there carry the callees' prototypes)"""
    txt = open(src).read()
    if depth > 3: return txt
    seen = seen if seen is not None else set()
    for inc in re.findall(r'#include\s+"([^"]+)"', txt):
        for base in ('include', 'include/libc', os.path.dirname(src) or '.'):
            p = os.path.join(base, inc)
            if os.path.exists(p) and p not in seen:
                seen.add(p); txt += '\n' + _with_headers(p, seen, depth + 1); break
    return txt
PORT_SCALARS = [('S32', 'int'), ('U32', 'unsigned'), ('F32', 'float'), ('F64', 'double'), ('S16', 'short'), ('U16', 'unsigned short'),
                ('S8', 'signed char'), ('U8', 'unsigned char')]
def _port_plain(txt):   # port/types.h names in prototypes are the plain C types (S32* is int*: same widths and kinds)
    txt = re.sub(r'\bGP\(([^()]*)\)', r'\1*', txt)   # GP(T) is T*
    for a, b in PORT_SCALARS: txt = re.sub(r'\b%s\b' % a, b, txt)
    return txt
def protos_from(src):
    txt = _port_plain(_with_headers(src)); pr = {}
    # a declaration may start a line or follow another one on the same line (`int f(int); void* memset(...);`)
    for m in re.finditer(r'(?<=[\n;{ \t])[ \t]*(?<![\w*&])([\w\*&:<>][\w \t\*&:<>]*?)[ \t]+\*?(fn_[0-9A-Fa-f]{8}|memcpy|memset|memmove|[A-Za-z_][A-Za-z_0-9]*)\s*\(([^()]*)\)\s*;((?:[ \t]*//[^\n]*)?)', txt):
        if re.match(r'(return|else|delete|new|case|goto|throw|do)\b', m.group(1).strip()): continue
        if m.group(2) in pr: continue   # first declaration wins (later matches can be call sites)
        om = re.search(r'out\s+((?:a\d+=\d+[\s,]*)+)', m.group(4))
        if om:
            OUTS[m.group(2)] = {int(a) - 1: int(w) for a, w in re.findall(r'a(\d+)=(\d+)', om.group(1))}
        for a_, o_ in re.findall(r'\bsets\s+a(\d+)\+(0x[0-9a-fA-F]+|\d+)', m.group(4)):
            SETS.setdefault(m.group(2), []).append((int(a_) - 1, int(o_, 0)))
        rs = re.search(r'\breturns\s+&(\w+)', m.group(4))
        if rs: RETSYM[m.group(2)] = rs.group(1)
        rg = re.search(r'\breturns\s+a(\d+)\s*\.\.\s*a(\d+)', m.group(4))
        if rg: RANGE[m.group(2)] = (int(rg.group(1)) - 1, int(rg.group(2)) - 1)
        sm = re.search(r'\bskip\s+((?:a\d+[\s,]*)+)', m.group(4))
        if sm: SKIP[m.group(2)] = {int(a) - 1 for a in re.findall(r'a(\d+)', sm.group(1))}
        ig = re.search(r'\bign\s+((?:a\d+=\d+[\s,]*)+)', m.group(4))
        if ig:
            for a_, w_ in re.findall(r'a(\d+)=(\d+)', ig.group(1)): IGN.setdefault(m.group(2), {}).setdefault(int(a_) - 1, set()).add(int(w_))
        im = re.search(r'\bin\s+((?:a\d+=\d+f?[\s,]*)+)', m.group(4))
        if im:
            INS[m.group(2)] = {int(a) - 1: int(w) for a, w, f_ in re.findall(r'a(\d+)=(\d+)(f?)', im.group(1))}
            # `in aN=Wf`: the W words are floats (a matrix/vector record): compared with the float tolerance only, never as
            # exact integers, so a computed value that lands in the pointer band (tiny magnitudes from raw-bit inputs) is not
            # flagged for an ulp of multiply-add rounding
            for a, w, f_ in re.findall(r'a(\d+)=(\d+)(f?)', im.group(1)):
                if f_: FLOATW.setdefault(m.group(2), set()).add(int(a) - 1)
        name = m.group(2); params = [p.strip() for p in m.group(3).split(',') if p.strip() and p.strip() != 'void']
        pt = []
        tw = {}
        rm_ = re.search(r'\b(Vec3f|Vec4f|Quat|Mtx33)\s*$', m.group(1).strip())
        ii_ = -1
        if rm_:   # struct return: hidden output-only slot in r3
            ii_ = 0
            OUTS.setdefault(m.group(2), {}).setdefault(0, {'Vec3f': 3, 'Vec4f': 4, 'Quat': 4, 'Mtx33': 9}[rm_.group(1)])
        for p in params:
            if p == '...': break
            if re.match(r'(const\s+)?(float|double)\b(?!\s*\*)', p): continue
            ii_ += 1; pi_ = ii_
            for tn, w in (('Vec3f', 3), ('Mtx33', 9), ('Vec4f', 4), ('Quat', 4), ('Mtx34', 12), ('Mtx44', 16)):
                if re.search(r'\b%s\s*[*&]' % tn, p): tw[pi_] = w
            if re.search(r'\*\s*\*', p) or re.match(r'(const\s+)?(unsigned\s+)?(int|long|unsigned)\s*[*&]\s*\w*$', p):
                tw[pi_] = 1   # pointer to a pointer / int: one word
        if name in KNOWN_OUTS and name not in OUTS: OUTS[name] = dict(KNOWN_OUTS[name])
        if name in KNOWN_RANGE and name not in RANGE: RANGE[name] = KNOWN_RANGE[name]
        if tw:
            d = INS.setdefault(name, {})
            for k_, w in tw.items():
                if k_ not in OUTS.get(name, {}): d.setdefault(k_, w)
        for p in params:
            if p == '...': break
            if re.match(r'(const\s+)?(float|double)\b(?!\s*\*)', p): pt.append('f')
            else: pt.append('i')
        if rm_: pt = ['i'] + pt   # hidden return slot (r3)
        if '...' in params: VARIADIC[name] = sum(1 for t in pt if t != 'f')
        pr[name] = pt
    return pr
def sig_of(src, fn):
    txt = _port_plain(open(src).read())
    m = re.search(r'extern "C"\s+([\w\s\*&:<>]+?[\s\*])' + fn + r'\s*\(([^)]*)\)\s*\{', txt)   # keep a pointer return's '*' (Vec3f* fn_X was read as Vec3f: result not compared)
    if sig:
        m = re.match(r'\s*([\w\s\*]+?)\s*\(([^)]*)\)', sig)
    if not m: return None, [], []
    ret = m.group(1).strip(); ps = [p.strip() for p in m.group(2).split(',') if p.strip()]
    return ret, ps, None

def fmt_call(c):
    return '%s(%s)' % (c[0], ', '.join(('stk' if isinstance(v, tuple) else '0x%x' % v) for v in c[1]) + ('; f=' + ','.join('%.3g' % x for x in c[2]) if c[2] else ''))

FEQ = float(os.environ.get('PPC_FEQ', '1e-3'))   # relative tolerance of float compares (fused vs unfused arithmetic); PPC_FEQ=1e-5 for a strict run

def fweq(u, v):
    """Words declared floats (`in aN=Wf`): equal bits, both zero, or two normal floats within feq's tolerance (no integer band)."""
    if u == v or ((u << 1) & 0xffffffff == 0 and (v << 1) & 0xffffffff == 0): return True
    eu, ev = (u >> 23) & 0xff, (v >> 23) & 0xff
    if eu == 0xff and ev == 0xff and (u & 0x7fffff) and (v & 0x7fffff): return True   # two NaNs (their sign depends on the multiply-add order)
    if eu == 0 and ev == 0: return True   # two denormals/zeros (|x| < 1.2e-38): no relative precision left, fused vs unfused rounding differs by many ulps
    if eu in (0, 0xff) or ev in (0, 0xff): return False
    return feq(struct.unpack('>f', struct.pack('>I', u))[0], struct.unpack('>f', struct.pack('>I', v))[0])
def weq(u, v):
    """32-bit words: equal bits, or two normal floats within feq's tolerance, or two NaNs. Denormal/zero/inf patterns (small integers!) must match exactly."""
    if u == v: return True
    if (u << 1) & 0xffffffff == 0 and (v << 1) & 0xffffffff == 0: return True   # +0.0 / -0.0
    eu, ev = (u >> 23) & 0xff, (v >> 23) & 0xff
    # two NaNs are equal, except under PPC_EXACTINT where the bits must match (small negative integers such as -1/-2 are NaN patterns)
    if eu == 0xff and ev == 0xff and (u & 0x7fffff) and (v & 0x7fffff): return not EXACTINT
    if eu in (0, 0xff) or ev in (0, 0xff): return False
    fu, fv = struct.unpack('>f', struct.pack('>I', u))[0], struct.unpack('>f', struct.pack('>I', v))[0]
    # PPC_EXACTINT=1: the float tolerance only covers plausible float magnitudes; integer fields that happen to decode as normal
    # floats (flag words like 0x20345678 ~ 1.5e-19, pointers 0x92.. ~ -1e-28) must match exactly
    if EXACTINT and not all(1e-12 <= abs(x_) <= 1e12 for x_ in (fu, fv)):
        # large magnitudes: real floats from raw-bit inputs round differently by an ulp (fused vs unfused multiply-add);
        # integers that decode as such floats (|x| > 1e12, e.g. hashes) differing by 1-2 are the accepted cost
        if all(abs(x_) > 1e12 for x_ in (fu, fv)) and (u >> 31) == (v >> 31) and abs(u - v) <= 8: return True
        # tiny normal floats (|x| < 1e-12, e.g. products of raw-bit inputs): the same 1-2 ulp rounding difference
        # but never for words in the address range 0x80000000-0x9fffffff (RAM, the harness's poke and allocation blocks): those are
        # pointers, and an ulp there is an off-by-one element/byte (fn_8025E670 mutants passed through this band)
        if all(abs(x_) < 1e-12 for x_ in (fu, fv)) and (u >> 31) == (v >> 31) and abs(u - v) <= 8 \
                and not (0x80000000 <= u < 0xa0000000 or 0x80000000 <= v < 0xa0000000): return True
        return False
    return feq(fu, fv)

def feq(x, y):
    if x == y: return True
    if isinstance(x, float) or isinstance(y, float):
        if math.isnan(x) and math.isnan(y): return True
        return abs(x - y) <= FEQ * max(1.0, abs(x), abs(y))
    return x == y


def samedata(m0, a, m1, b):
    """Pointer arguments to constant data: the original's points into the DOL, ours into our own
    object's pool (0xA0000000..). Equal when the first 32 bytes (or a NUL-terminated string) match."""
    if not (0xA0000000 <= b < 0xA4000000 or 0xA0000000 <= a < 0xA4000000): return False
    if dol_byte(a) is None and not (0xA0000000 <= a < 0xA4000000): return False
    for k in range(32):
        u, v = m0.rb(a + k), m1.rb(b + k)
        if u != v: return False
        if u == 0 and k > 0: return True
    return True

def main():
    orig, labels = load_orig(FN)
    if os.environ.get('PPC_CMPVALS') == '1':
        cv = set()
        for op_, a_, _r, _l in orig:
            if op_ in ('cmpwi', 'cmplwi') and len(a_) >= 2:
                try: v_ = num(a_[-1])
                except ValueError: continue
                cv.update((v_ - 1, v_, v_ + 1))
            # float literals loaded from the DOL (thresholds): the value and values just around it
            if op_ == 'lfs' and len(a_) >= 2 and '@l(' in a_[1]:
                ad_ = symaddr(a_[1].split('@l(')[0])
                bs_ = [dol_byte(ad_ + k_) for k_ in range(4)] if ad_ is not None else [None]
                if None not in bs_:
                    fv_ = struct.unpack('>f', bytes(bs_))[0]
                    for m_ in (1.0, 0.9, 1.1):
                        try: cv.add(struct.unpack('>I', struct.pack('>f', fv_ * m_))[0])
                        except OverflowError: pass
        CMPVALS.extend(sorted(cv))
    ours, amap = load_ours(SRC, FN)
    protos = protos_from(SRC)
    # the collision query handed to fn_8021D378 (a4) is compared in full (start/direction/flags live at +0x5c..); words the
    # constructor leaves unset (t, prim ptr, hit point) are ignored. A unit's own `in`/`out`/`ign` annotation wins.
    if 'fn_8021D828' not in INS and 3 not in OUTS.get('fn_8021D828', {}):   # the same query record, plus the exclusion list (a5) and its head (a6)
        INS['fn_8021D828'] = {3: 38}
        protos.setdefault('fn_8021D828', ['p', 'p', 'p', 'p', 'p', 'i'])
        IGN.setdefault('fn_8021D828', {}).setdefault(3, set()).update({33, 34, 36, 37})
    if 'fn_8021D378' not in INS and 3 not in OUTS.get('fn_8021D378', {}):
        INS['fn_8021D378'] = {3: 38}
        protos.setdefault('fn_8021D378', ['p', 'p', 'p', 'p'])
        IGN.setdefault('fn_8021D378', {}).setdefault(3, set()).update({33, 34, 36, 37})
    global VARGS_OVR, VSKIP
    _mv = re.search(r'ppcdiff:[^\n]*\bvargs=(\d+)', open(SRC).read())
    if _mv: VARGS_OVR = int(_mv.group(1))
    for _vs in re.findall(r'ppcdiff:[^\n]*\bvskip=([r\d,]+)', open(SRC).read()): VSKIP |= {int(q_[1:]) for q_ in _vs.split(',') if q_.startswith('r')}
    for _a, _v in re.findall(r'ppcdiff:[^\n]*\bpoke=([\w+]+):(\w+)', open(SRC).read()):   # 'ppcdiff: poke=ADDR:VAL' == PPC_POKE=ADDR=VAL (aN+OFF or absolute)
        os.environ['PPC_POKE'] = (os.environ.get('PPC_POKE', '') + ',' if os.environ.get('PPC_POKE') else '') + '%s=%s' % (_a, _v)
    global VSTKW, VFILL
    _mf = re.search(r'ppcdiff:[^\n]*\bvfill=(\d+)', open(SRC).read())
    if _mf: VFILL = int(_mf.group(1))
    _ms = re.search(r'ppcdiff:[^\n]*\bvstk=(\d+)', open(SRC).read())   # 'ppcdiff: vstk=N': words compared behind a stack pointer passed to a virtual call (0 = none)
    if _ms: VSTKW = int(_ms.group(1))
    ret, params, _ = sig_of(SRC, FN)
    if ret is None: print('cannot find the signature of', FN, 'in', SRC, '(use --sig)'); sys.exit(1)
    if VERB: print('sig', ret, params, 'protos', len(protos))
    ptypes = []
    for p in params:
        if re.match(r'(const\s+)?(float|double)\b(?!\s*\*)', p): ptypes.append('f')
        elif '*' in p: ptypes.append('p')
        else: ptypes.append('i')
    SPSKEW = 0
    if os.environ.get('PPC_SPSKEW', '1') != '0':   # start ours so that its stack pointer after the prologue equals the original's (random pointer-valued data derived from sp then agrees)
        def frame_(ins):
            for q_ in ins[:40]:
                if q_[0] == 'stwu' and len(q_[1]) >= 2 and q_[1][0] == 'r1' and q_[1][1].endswith('(r1)'):
                    return -num(q_[1][1][:-4])
            return None
        fo_, fu_ = frame_(orig), frame_(ours)
        if fo_ and fu_: SPSKEW = (fu_ - fo_) & ~0xf
        # arguments passed on the caller's stack (more than 8 integer or 8 float parameters) sit at entry sp + 8: both versions must
        # then start from the SAME sp, or each reads its own random words for them
        if ptypes.count('f') > 8 or len(ptypes) - ptypes.count('f') > 8: SPSKEW = 0
    bad = collections.Counter(); vwarn = collections.Counter(); ok = 0; skipped = 0; first = []
    partial_ok = 0; partial_bad = 0
    cov0 = set(); cov1 = set()
    for t in range(trials):
        if ONLY is not None and t != ONLY: continue
        seed = seed0 * 100003 + t; rnd = random.Random(seed)
        res = []
        for side in (0, 1):
            mc = Machine(orig if side == 0 else ours, labels if side == 0 else None, amap if side == 1 else None, ours=(side == 1), seed=seed)
            mc.r[1] = mc.sp0 + (SPSKEW if side == 1 else int(os.environ.get('PPC_ORIGSKEW', '0'), 0)); mc.spent = mc.r[1]; mc.r[13] = 0x80000000 + 0x40CCE0 - 0x0 if False else 0
            ni = 3; nf = 1; rr = random.Random(seed)
            for pt in ptypes:
                if pt == 'p': mc.r[ni] = 0x91000000 + 0x10000 * (ni - 3) + 0x100 * rr.randint(0, 3); ni += 1
                elif pt == 'i':
                    if CMPVALS and rr.random() < 0.5: mc.r[ni] = rr.choice(CMPVALS) & M32   # case values
                    elif WIDEINT and rr.random() < 0.5:   # PPC_WIDEINT=1: full-width values (bit fields, packed colours, sign bits)
                        mc.r[ni] = (rr.getrandbits(32) if rr.random() < 0.75 else rr.choice([0xffffffff, 0x80000000, 0x7fffffff, 0x12345678, 0xff00ff80, rr.getrandbits(16) << 16 | 0x8001])) & M32
                    else: mc.r[ni] = rr.choice([0, 1, 2, 3, 5, 9, 10, 0x40, rr.randint(0, 100)])
                    ni += 1
                else: mc.f[nf] = f32(rr.uniform(-2, 2)); nf += 1
            for q in range(14, 32): mc.r[q] = hf('init', q, seed) & M32
            for pa in filter(None, os.environ.get('PPC_ARGS', '').split(',')):   # PPC_ARGS=aN=VAL: pin an int argument
                k_, v_ = pa.split('=')
                if k_.startswith('f'): mc.f[int(k_[1:])] = f32(float(v_))   # fN=1.5: pin float argument register fN
                else: mc.r[2 + int(k_[1:])] = int(v_, 0) & M32   # aN is 1-based: a1 = r3
            mc.poke_args()
            mc.argv0 = [mc.r[3 + k_] for k_ in range(8)]
            if os.environ.get("PPC_SHOWARGS"): print("args", side, [hex(x) for x in mc.argv0[:4]])
            try:
                try: rv = run(mc, protos, None, None)
                except StopRun: rv = (0, 0.0)
                res.append((mc, rv, None))
            except Halt as e:
                res.append((mc, None, str(e)))
        (m0, rv0, e0), (m1, rv1, e1) = res
        cov0 |= m0.exec; cov1 |= m1.exec
        if e0 or e1:
            skipped += 1
            if VERB and len(first) < 3: first.append('trial %d: halt orig=%s ours=%s' % (t, e0, e1))
            if e0 == 'step limit' and e1 == 'step limit':
                # both still running: compare the calls made so far (common prefix)
                n_ = min(len(m0.calls), len(m1.calls))
                if n_ > 0:
                    same_ = all(c0_[0] == c1_[0] and (c0_[0].startswith('V@') or (
                        all(feq(u_, v_) for u_, v_ in zip(c0_[2], c1_[2])) and
                        all((isinstance(u_, tuple) and isinstance(v_, tuple)) or u_ == v_ or samedata(m0, u_, m1, v_) for u_, v_ in zip(c0_[1], c1_[1]))))
                        for c0_, c1_ in zip(m0.calls[:n_], m1.calls[:n_]))
                    if same_: partial_ok += 1
                    else:
                        partial_bad += 1
                        if len(first) < 4:
                            k_ = next(i_ for i_, (c0_, c1_) in enumerate(zip(m0.calls[:n_], m1.calls[:n_])) if fmt_call(c0_) != fmt_call(c1_))
                            first.append('trial %d: step limit on both; call %d differs: orig %s / ours %s' % (t, k_, fmt_call(m0.calls[k_]), fmt_call(m1.calls[k_])))
            continue
        problems = []
        c0, c1 = m0.calls, m1.calls
        if os.environ.get('PPCDUMP'):
            for nm_, cc in (('orig', c0), ('ours', c1)):
                for c in cc: print(nm_, c[0], [('stk', [('%08x' % w if w is not None else '-') for w in v[1]]) if isinstance(v, tuple) else '0x%x' % v for v in c[1]], ['%.4g' % z for z in c[2]], {r_: ['%08x' % w if w is not None else '-' for w in ws[:9]] for r_, ws in c[7].items()})
        n0 = [c[0] for c in c0]; n1 = [c[0] for c in c1]
        if n0 != n1:
            problems.append('call sequence differs: orig %s / ours %s' % (n0[:12], n1[:12]))
        else:
            for k, (x, y) in enumerate(zip(c0, c1)):
                if x[0].startswith('V@'):
                    # virtual: compare this + dirty arg regs present on both sides
                    ds = x[3] & y[3]
                    if x[8] is not None and y[8] is not None:
                        ar = x[8] | y[8]
                        ds = ds & {int(q[1:]) for q in ar if q[0] == 'r'}
                    # 'ppcdiff: vargs=N' declares the argument count: compare every declared register, written or passed through
                    if VARGS_OVR is not None: ds = set(range(4, 4 + VARGS_OVR))
                    for r_ in sorted((ds | {3}) - VSKIP):
                        if r_ in x[7] and r_ in y[7]:
                            isarg = x[8] is not None and y[8] is not None and ('r%d' % r_) in (x[8] | y[8])
                            if any(u is not None and v is not None and u != v and not (os.environ.get('PPC_VSTKFEQ') and weq(u, v)) for u, v in list(zip(x[7][r_], y[7][r_]))[:VSTKW]):
                                if isarg: problems.append('virtual call %d (%s) arg r%d: stack object differs in its first %d words' % (k, x[0], r_, VSTKW))
                                else: vwarn['virtual call r%d: stack contents differ (not an argument by the arity scan)' % r_] += 1
                            continue
                        if x[5][r_ - 3] != y[5][r_ - 3] and not samedata(m0, x[5][r_ - 3], m1, y[5][r_ - 3]): problems.append('virtual call %d (%s) arg r%d: orig 0x%x ours 0x%x' % (k, x[0], r_, x[5][r_ - 3], y[5][r_ - 3]))
                    fds = x[4] & y[4]
                    if x[8] is not None and y[8] is not None:
                        fds = fds & {int(q[1:]) for q in (x[8] | y[8]) if q[0] == 'f'}
                    # PPC_VFARGS=PFN:N[,..]: the virtual call landing on PFN (pinned vtable) takes N float arguments f1..fN; the
                    # caller scan misses floats set in earlier blocks (branch-selected positions), so compare them explicitly
                    for vf_ in filter(None, os.environ.get('PPC_VFARGS', '').split(',')):
                        pa_, na_ = vf_.split(':')
                        if x[0] == 'V@%08x' % int(pa_, 16): fds = fds | set(range(1, int(na_) + 1))
                    for f_ in sorted(fds):
                        if not feq(x[6][f_ - 1], y[6][f_ - 1]): problems.append('virtual call %d (%s) arg f%d: orig %g ours %g' % (k, x[0], f_, x[6][f_ - 1], y[6][f_ - 1]))
                else:
                    for ai_, (a_, b_) in enumerate(zip(x[1], y[1])):
                        if ai_ in SKIP.get(x[0], ()): continue
                        if not isinstance(a_, tuple) and not isinstance(b_, tuple) and a_ != b_ and samedata(m0, a_, m1, b_):
                            continue
                        if isinstance(a_, tuple) != isinstance(b_, tuple) or (not isinstance(a_, tuple) and a_ != b_):
                            problems.append('call %d %s int arg %d: orig %s ours %s' % (k, x[0], ai_, a_ if not isinstance(a_, tuple) else 'stack', b_ if not isinstance(b_, tuple) else 'stack'))
                        elif isinstance(a_, tuple):
                            for q, (u, v) in enumerate(zip(a_[1], b_[1])):
                                if u is None and v is None: continue
                                if u is None or v is None:
                                    if q == 0 or (len(a_) > 2 and a_[2]): problems.append('call %d %s stack-struct word %d written on one side only (%s wrote it)' % (k, x[0], q, 'orig' if u is not None else 'ours')); break
                                    continue
                                fu, fv = struct.unpack('>f', struct.pack('>I', u))[0], struct.unpack('>f', struct.pack('>I', v))[0]
                                # a pointer into the frame (e.g. a record pointing at its own sub-object) is equal when it sits at the same offset from its argument's base on both sides
                                STK_ = lambda w_: 0x7ff00000 - 0x4000 <= w_ < 0x7ff00000 + 0x1000
                                if STK_(u) and STK_(v) and ai_ < 8 and (u - x[5][ai_]) & 0xffffffff == (v - y[5][ai_]) & 0xffffffff: continue
                                # a pointer to ANOTHER local (a record holding the address of a stack matrix/vector: fn_80074D00's
                                # query points at its float M[9]) sits at a layout-dependent address; equal when the 16 words
                                # behind it match on both sides (the stack is not reused before the run ends)
                                # (the pointee's size is unknown: compare the leading run of words both sides have written, at least three: a Vec3f)
                                if STK_(u) and STK_(v) and len(a_) > 3 and len(b_) > 3 and q in a_[3] and q in b_[3]:
                                    run_ = []
                                    for du, dv in zip(a_[3][q], b_[3][q]):
                                        if du is None or dv is None: break
                                        run_.append(du == dv)
                                    if len(run_) >= 1 and all(run_): continue   # every word written behind both pointers matches
                                    # both point at stack memory neither side has written (an empty local buffer, e.g. a hit list
                                    # with count 0): nothing behind the pointer can differ
                                    if all(du is None for du in a_[3][q]) and all(dv is None for dv in b_[3][q]): continue
                                if ai_ in FLOATW.get(x[0], ()) and fweq(u, v): continue
                                if not weq(u, v): problems.append('call %d %s arg %d stack-struct word %d: orig 0x%08x ours 0x%08x' % (k, x[0], ai_, q, u, v)); break
                    for a_, b_ in zip(x[2], y[2]):
                        if not feq(a_, b_): problems.append('call %d %s float arg: orig %g ours %g' % (k, x[0], a_, b_))
                    # variadic callee (sprintf, ...): the unnamed integer arguments are compared where BOTH
                    # sides set the register for this call, as a contiguous run after the named ones (the rest is scratch)
                    fmt_n_ = None
                    if x[0] in VARIADIC and VARIADIC[x[0]] >= 1 and not os.environ.get('PPC_NOFMT'):
                        # printf-style callee: when the last named argument points at a format string in the image, the format
                        # decides how many unnamed integer registers the callee reads; those are compared even if only one side set them
                        fa_ = x[5][VARIADIC[x[0]] - 1] & M32
                        if 0x80003000 <= fa_ < 0x81800000:
                            fs_ = bytes(m0.rd(fa_ + q_, 1) for q_ in range(256)).split(b'\0')[0]
                            if b'%' in fs_ and all(32 <= c_ < 127 or c_ in (9, 10, 13) for c_ in fs_):
                                fmt_n_ = 0
                                for cv_ in re.findall(rb'%[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?([hlL]?)([diouxXfeEgGcspn%])', fs_):
                                    if cv_[3] == b'%': continue
                                    fmt_n_ += (cv_[0] == b'*') + (cv_[1] == b'*') + (cv_[3] not in b'feEgG')
                    if fmt_n_ is not None:
                        for r_ in range(3 + VARIADIC[x[0]], min(11, 3 + VARIADIC[x[0]] + fmt_n_)):
                            if (m0.sp0 - 0x4000 <= x[5][r_ - 3] < m0.sp0 + 0x1000) and (m1.sp0 - 0x4000 <= y[5][r_ - 3] < m1.sp0 + 0x1000): continue
                            if x[5][r_ - 3] != y[5][r_ - 3] and not samedata(m0, x[5][r_ - 3], m1, y[5][r_ - 3]):
                                problems.append('call %d %s format arg r%d: orig 0x%x ours 0x%x' % (k, x[0], r_, x[5][r_ - 3] & M32, y[5][r_ - 3] & M32))
                    elif x[0] in VARIADIC:
                        # NULLTERM_VARIADIC: callees whose unnamed arguments are a 0-terminated list (fn_8021E898 reads object
                        # pointers until a 0); registers after the original's terminator are never read and are not compared
                        nt_ = x[0] in NULLTERM_VARIADIC
                        for r_ in range(3 + (NULLTERM_VARIADIC.get(x[0], VARIADIC[x[0]]) if nt_ else VARIADIC[x[0]]), 11):
                            if nt_ and r_ > 3 + NULLTERM_VARIADIC[x[0]] and x[5][r_ - 4] == 0: break   # past the terminator
                            if r_ not in x[3] or r_ not in y[3]: break   # contiguous run only: later ones are scratch
                            if (m0.sp0 - 0x4000 <= x[5][r_ - 3] < m0.sp0 + 0x1000) and (m1.sp0 - 0x4000 <= y[5][r_ - 3] < m1.sp0 + 0x1000): continue   # two stack pointers
                            if x[5][r_ - 3] != y[5][r_ - 3] and not samedata(m0, x[5][r_ - 3], m1, y[5][r_ - 3]):
                                problems.append('call %d %s variadic arg r%d: orig 0x%x ours 0x%x' % (k, x[0], r_, x[5][r_ - 3] & M32, y[5][r_ - 3] & M32))
        # memory
        w0, w1 = m0.written, m1.written
        if WRITELOG and t == int(os.environ.get('PPCWTRIAL', '0')):
            for pre_, mm_ in (('', m0), ('U ', m1)):   # `U ` lines: our side (PPCWRITES=seq prints the original first, then ours)
                for e_ in mm_.events:
                    if e_[0] == 'C': print('%sC %s %s | %s | %s' % (pre_, e_[1], ' '.join('%08x' % x for x in e_[2]), ' '.join(str(k_) for k_ in e_[3]), ' '.join('f%d=%r' % kv for kv in e_[4])))
                    elif e_[0] == 'R': print('%sR %08x' % (pre_, e_[1]))
                    else: print('%sW %08x %d %08x' % ((pre_,) + tuple(e_[1:])))
        elif os.environ.get('PPCWRITES') and t == 0:   # PPCWRITES=1: dump the original's writes (first trial)
            for (a_, n), v in sorted((m1 if os.environ.get('PPCWRITES') == 'ours' else m0).written.items()):
                fv_ = struct.unpack('>f', struct.pack('>I', v))[0] if n == 4 else None
                print('W %08x %d %08x %s' % (a_, n, v, '' if fv_ is None else repr(fv_)))
        # same store on both sides whose values are addresses of their own stack objects: equal
        stk_ = lambda x_: m0.sp0 - 0x4000 <= x_ < m0.sp0 + 0x1000
        same_ = [k_ for k_ in set(w0) & set(w1) if k_[1] == 4 and w0[k_] != w1[k_] and stk_(w0[k_]) and stk_(w1[k_])]
        if same_:
            w0 = dict(w0); w1 = dict(w1)
            for k_ in same_: w1[k_] = w0[k_]
        keys = set(w0) | set(w1)
        # compare by byte
        def bytes_of(w):
            d = {}
            for (a_, n), v in w.items():
                for q in range(n): d[a_ + q] = (v >> (8 * (n - 1 - q))) & 0xff
            return d
        b0, b1 = bytes_of(w0), bytes_of(w1)
        diffs = [a_ for a_ in sorted(set(b0) | set(b1)) if b0.get(a_, ('x',)) != b1.get(a_, ('x',))]
        if diffs:
            # allow float rounding differences: compare as floats where both wrote 4 aligned bytes
            real = []
            seenw = set()
            for a_ in diffs:
                w = a_ & ~3
                if w in seenw: continue
                if w in ignored_words(m0): continue   # PPC_IGNORE=aN+OFF,...: words the original leaves undefined (uninitialised stack stored to memory)
                seenw.add(w)
                u = [b0.get(w + q) for q in range(4)]; v = [b1.get(w + q) for q in range(4)]
                if None in u or None in v: real.append((w, u, v)); continue
                iu = struct.unpack('>I', bytes(u))[0]; iv = struct.unpack('>I', bytes(v))[0]
                # both sides stored the address of one of their own stack objects (frames differ)
                if all(m0.sp0 - 0x4000 <= x_ < m0.sp0 + 0x1000 for x_ in (iu, iv)): continue
                fu = struct.unpack('>f', bytes(u))[0]; fv = struct.unpack('>f', bytes(v))[0]
                # a word both sides wrote with stfs is a float: the tolerance applies even in the exact-integer pointer band
                # (tiny magnitudes from raw-bit inputs an ulp apart after a differently fused multiply-add)
                if (w in m0.fstored or w in m1.fstored) and fweq(iu, iv): continue   # either side: the other may copy the float through a GPR (lwz/stw)
                # PPC_EXACTINT: a word neither side wrote with a float store is integer data (flags, counters, ids): bits must match
                # (the float bands of weq let 0x12345678 vs 0x1234567c pass as tiny floats; fn_80293654 mutants survived that way)
                if EXACTINT and not (w in m0.fstored or w in m1.fstored):
                    if iu != iv: real.append((w, u, v))
                    continue
                if not weq(iu, iv): real.append((w, u, v))
            if real:
                w, u, v = real[0]
                if os.environ.get('PPCWATCH'):   # writes of both sides around the first differing word
                    for nm_, ww in (('orig', w0), ('ours', w1)): print(t, nm_, sorted((hex(k[0]), k[1], hex(x)) for k, x in ww.items() if w - 0x20 <= k[0] < w + 0x20))
                if VERB:
                    for nm_, ww in (('orig', w0), ('ours', w1)): print(nm_, sorted((hex(k[0]), k[1], hex(x)) for k, x in ww.items() if 0x91010000 <= k[0] < 0x91010110))
                problems.append('memory differs at 0x%08x (+%d more): orig %s ours %s' % (w, len(real) - 1, ('?' if None in u else '%02x%02x%02x%02x' % tuple(u)), ('?' if None in v else '%02x%02x%02x%02x' % tuple(v))))
        if ret and ret not in ('void',):
            # port/types.h scalars count too (S32/U32/... returns were never compared before 2026-10-10)
            if '*' in ret or re.search(r'\b(int|char|unsigned|short|long|bool|S8|U8|S16|U16|S32|U32)\b', ret):
                if rv0[0] != rv1[0]: problems.append('return r3: orig 0x%x ours 0x%x' % (rv0[0], rv1[0]))
            elif re.search(r'\b(float|double|F32|F64)\b', ret):
                if not feq(rv0[1], rv1[1]): problems.append('return f1: orig %g ours %g' % (rv0[1], rv1[1]))
        if problems and os.environ.get('PPCALLPROB'):   # every problem of each differing trial
            for p_ in problems: print('   trial %d: %s' % (t, p_))
        if problems:
            for p_ in problems[:1]: bad[re.sub(r'0x[0-9a-f]+|\d+(\.\d+)?', '#', p_)[:90]] += 1
            if len(first) < int(os.environ.get('PPC_EXAMPLES', '4')): first.append('trial %d (seed %d): %s' % (t, seed, problems[0]))
        else: ok += 1
    print('%s: %d trials: %d identical, %d different, %d skipped (halt/unimplemented)' % (FN, trials, ok, trials - ok - skipped, skipped))
    print('   coverage: orig %d/%d instructions, ours %d/%d' % (len(cov0), len(orig), len(cov1), len(ours)))
    if os.environ.get('PPCUNCOV'):   # list the original's never-executed instructions (first of each run)
        prev = -2
        for k in range(len(orig)):
            if k not in cov0 and k != prev + 1: print('   uncovered from %d: %s' % (k, orig[k][3]))
            if k not in cov0: prev = k
    if os.environ.get('PPCCOVFILE'):   # append the original's covered instruction indices (union over steered runs)
        with open(os.environ['PPCCOVFILE'], 'a') as cf: cf.write(' '.join(str(k) for k in sorted(cov0)) + '\n')
    if partial_ok or partial_bad:
        print('   partial: %d skipped trials hit the step limit on both sides; calls made so far: %d same, %d different' % (partial_ok + partial_bad, partial_ok, partial_bad))
    for k, v in bad.most_common(8): print('   %4d x %s' % (v, k))
    for f_ in first: print('   e.g.', f_)
    for k_, v_ in vwarn.most_common(3): print('   warning: %d x %s' % (v_, k_))
main()
