# gxident.py - identify unnamed SDK functions of main.dol by DIFFERENTIAL EXECUTION against the 2004 SDK sources.
#
# Reference side: tools/port/gxref/build.py compiles the 2004 SDK GX / MTX sources for the host (libgxref.dylib) with the FIFO
# redirected into a capture buffer. Original side: the DOL's own function, run in dolemu.py from a snapshot taken after the game
# initialised GX natively. Both start from the same GXData image (the 2004 layout matches this DOL), get the same random
# arguments, and must agree on return value, written buffers, final GXData and the FIFO bytes. A function that agrees on every
# trial of some shape and does something observable is reported as that source function (exact); partial agreement is "near".
#
# usage: gxident.py [--range LO HI] [--trials N] [--only NAME,..] [--named] > docs/port/gx_ident.tsv
import sys, os, re, json, struct, ctypes, random, collections, subprocess, zlib

R = os.getcwd()
sys.path.insert(0, os.path.dirname(__file__))
import bootenv
from dolemu import Halt, M32
import gxname

SDK = R + '/deps/dolsdk2004/src'
B = R + '/build/port/gxref'
SENT = 0x80000004
STACK = 0x80FFE000
SCR = 0x80800000
GXPTR = 0x80407340

ap = sys.argv[1:]
LO, HI = bootenv.GX_LO, bootenv.GX_HI
if '--gd' in ap: LO, HI = 0x80324848, 0x803279A8
else: HI = 0x80324848
TRIALS = 8
ONLY = None
NAMED = '--named' in ap
GD = '--gd' in ap
if '--range' in ap: LO, HI = int(ap[ap.index('--range') + 1], 16), int(ap[ap.index('--range') + 2], 16)
if '--trials' in ap: TRIALS = int(ap[ap.index('--trials') + 1])
if '--only' in ap: ONLY = set(ap[ap.index('--only') + 1].split(','))
SNAP_STEPS = 3000000


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', '', t, flags=re.S)
    return re.sub(r'//[^\n]*', '', t)


# ---------------------------------------------------------------- reference prototypes
def parse_protos():
    out = {}
    for d in (('gd',) if GD else ('gx', 'mtx')):
        for fn in sorted(os.listdir('%s/%s' % (SDK, d))):
            if not fn.endswith('.c') or fn.split('.')[0] in ('GXDraw', 'GXSave', 'GXStubs', 'GXVerifRAS', 'GXVerifXF', 'GXVerify', 'GXVert'): continue
            t = strip_comments(open('%s/%s/%s' % (SDK, d, fn)).read())
            for m in re.finditer(r'^((?:static\s+)?(?:inline\s+)?(?:asm\s+)?[A-Za-z_][\w\s\*]*?)\b(\w+)\s*\(([^;{)]*(?:\([^)]*\)[^;{)]*)*)\)\s*\{', t, re.M):
                pre, name, params = m.group(1), m.group(2), m.group(3)
                if name in ('if', 'while', 'for', 'switch', 'return', 'sizeof'): continue
                if 'static' in pre or 'inline' in pre or 'asm' in pre: continue
                ret = re.sub(r'\b(const|register)\b', '', pre).strip()
                ps = []
                if params.strip() not in ('', 'void'):
                    for p in params.split(','):
                        p = re.sub(r'\b(const|register)\b', '', p).strip()
                        mm = re.match(r'(.*?)(\w+)((?:\[\d*\])*)$', p)
                        if mm and mm.group(1).strip() and not (mm.group(1).strip() in ('unsigned', 'signed', 'long', 'short')):
                            ty = mm.group(1).strip() + ('*' if mm.group(3) else ''); nm = mm.group(2)
                        else:
                            ty = p; nm = ''
                        ps.append((re.sub(r'\s+', ' ', ty).replace(' *', '*'), nm))
                out[name] = (ret, ps, fn)
    return out


PTR_WORDS = {'Mtx': (12, 'f'), 'MtxPtr': (12, 'f'), 'ROMtx': (12, 'f'), 'Mtx44': (16, 'f'), 'Mtx44Ptr': (16, 'f'), 'Mtx33': (9, 'f'), 'Mtx33Ptr': (9, 'f'),
             'Vec*': (3, 'f'), 'Quaternion*': (4, 'f'), 'f32*': (16, 'f'), 'u32*': (16, 'w'), 'u16*': (16, 'w'), 'u8*': (16, 'w'), 'void*': (16, 'w'),
             's16*': (16, 'w'), 'GXColor*': (4, 'w'), 'GXTexObj*': (8, 'w'), 'GXLightObj*': (16, 'w'), 'GXTlutObj*': (3, 'w'), 'GXFifoObj*': (16, 'w'),
             'GXRenderModeObj*': (16, 'w'), 'Mtx*': (12, 'f'), 'Mtx44*': (16, 'f'), 'GXColorS10*': (4, 'w'), 'u8**': (16, 'w'), 'GXFogAdjTable*': (5, 'w')}


def spec_of(ty, nm):
    t = ty.replace('const', '').strip()
    if t in ('f32', 'float'): return ('f',)
    if t == 'f64': return ('d',)
    if t == 'GXColor': return ('c',)
    if t in PTR_WORDS or t.endswith('*'):
        n, k = PTR_WORDS.get(t, (16, 'w'))
        return ('p', n, k)
    if t in ('GXBool', 'BOOL', 'bool'): return ('i', 'b')
    if t == 'u8': return ('i', 'u8')
    if t in ('u16', 's16'): return ('i', 'u16')
    if t.startswith('GX') or t.startswith('VI'): return ('i', 'e')
    return ('i', 'n')


def rand_int(rng, hint):
    if hint == 'b': return rng.randrange(2)
    if hint == 'u8': return rng.choice([0, 1, 2, 3, 7, 15, 31, 100, 255])
    if hint == 'u16': return rng.choice([0, 1, 3, 10, 64, 256, 479, 639])
    if hint == 'e': return rng.randrange(4)
    return rng.choice([0, 1, 2, 3, 4, 5, 8, 15])


def rand_f(rng):
    return struct.unpack('>f', struct.pack('>f', rng.choice([0.0, 1.0, 0.5, 2.0, 3.5, rng.uniform(0.1, 5), rng.uniform(1, 100)])))[0]


# ---------------------------------------------------------------- host reference (separate process)
import subprocess as _sp
M32 = 0xffffffff


class Host:
    def __init__(self):
        self.p = None
        self.state = None
        self.crashes = 0
        self.bad = collections.Counter()

    def start(self):
        self.p = _sp.Popen(['python3', os.path.join(os.path.dirname(__file__), 'hostworker.py')], stdin=_sp.PIPE, stdout=_sp.PIPE, stderr=_sp.DEVNULL, text=True, cwd=R)
        if self.state is not None: self.send({'op': 'state', 'vals': self.state})

    def send(self, req):
        if self.p is None or self.p.poll() is not None: self.start() if self.state is None or req.get('op') == 'state' else self.start()
        try:
            self.p.stdin.write(json.dumps(req) + '\n'); self.p.stdin.flush()
            import select
            rl, _, _ = select.select([self.p.stdout], [], [], 30.0 if req.get('op') == 'state' else 4.0)
            if not rl:
                self.p.kill(); self.p.wait(); raise BrokenPipeError
            line = self.p.stdout.readline()
            if not line: raise BrokenPipeError
            return json.loads(line)
        except (BrokenPipeError, ValueError):
            self.crashes += 1
            self.p = None
            return None

    def set_state(self, vals):
        self.state = vals
        self.send({'op': 'state', 'vals': vals})

    def run(self, name, ret, specs, vals, state=None):
        if self.bad[name] >= 1: return None
        req = {'op': 'run', 'name': name, 'ret': ret, 'specs': [list(s) for s in specs], 'vals': vals, 'state': state, 'gd': GD}
        for attempt in range(2):   # a crash may be left-over corruption from earlier calls: retry once on a fresh worker before blaming the function
            r = self.send(req)
            if r is not None: break
        if r is None:
            self.bad[name] += 1
            if os.environ.get('GXI_DEBUG') == name: print('HOST CRASH/TIMEOUT', name, vals, file=sys.stderr)
            return None
        r['fifo'] = [tuple(x) for x in r['fifo']]
        return r


HOST = Host()


def f_of(w):
    return struct.unpack('<f', struct.pack('<I', w & M32))[0]


def normal_float(w):
    e = (w >> 23) & 0xff
    return 0 < e < 255


def close(a, b, force_float=False):
    if a == b: return True
    if force_float:
        fa, fb = f_of(a), f_of(b)
        return abs(fa - fb) <= 1e-4 * max(1.0, abs(fa), abs(fb)) and abs(fa) < 1e9
    # FIFO words / state: exact, except a single-ulp difference between two normal floats (fused vs unfused arithmetic)
    return normal_float(a) and normal_float(b) and abs(a - b) <= 1


def make_args(rng, specs, t=0):
    vals = []
    ik = 0
    for s in specs:
        if s[0] == 'i':
            ik += 1
            if s[1] == 'b': vals.append((t >> (ik - 1)) & 1)
            elif s[1] == 'e': vals.append(((t >> (ik - 1)) + rng.randrange(4)) % 4)
            else: vals.append(rand_int(rng, s[1]))
        elif s[0] == 'f': vals.append(rand_f(rng))
        elif s[0] == 'd': vals.append(rand_f(rng))
        elif s[0] == 'c': vals.append(rng.getrandbits(32))
        else:
            n, k = s[1], s[2]
            vals.append([struct.unpack('>I', struct.pack('>f', rand_f(rng)))[0] if k == 'f' else rng.choice([0, 1, 2, 3, rng.getrandbits(32)]) for _ in range(n)])
    return vals


RAND_FIELDS = {'vcdLo', 'vcdHi', 'vatA', 'vatB', 'vatC', 'lpSize', 'matIdxA', 'matIdxB', 'ambColor', 'matColor', 'suTs0', 'suTs1', 'suScis0', 'suScis1',
               'tref', 'iref', 'IndTexScale0', 'IndTexScale1', 'tevc', 'teva', 'tevKsel', 'cmode0', 'cmode1', 'zmode', 'peCtrl', 'cpDispSrc', 'cpDispSize',
               'cpDispStride', 'cpDisp', 'cpTexSrc', 'cpTexSize', 'cpTexStride', 'cpTex', 'genMode', 'tcsManEnab', 'tevTcEnab', 'perfSel'}


def randomized_state(base, rng):
    out = []; i = 0
    for n, o, total, esz in gxname.FIELDS:
        if n in ('texRegionCallback', 'tlutRegionCallback'): continue
        for k in range(total // esz):
            v = base[i]
            if n in RAND_FIELDS and esz == 4: v = rng.getrandbits(32)
            out.append(v); i += 1
    return out


def tak_state(rd, g):
    out = []
    for n, o, total, esz in gxname.FIELDS:
        if n in ('texRegionCallback', 'tlutRegionCallback'): continue
        for k in range(total // esz):
            out.append(rd(g + o + k * esz, esz))
    return out


# ---------------------------------------------------------------- original side
emu, os_, _ = bootenv.make(native_gx=True)
try:
    emu.run(emu.entry, SNAP_STEPS)
except Halt as e:
    print('snapshot run halted:', e, file=sys.stderr)
SNAP = bytes(emu.mem)
SNAP_REGS = None
GX_BASE = emu.rw(GXPTR)
fifo_log = []
emu.mmio_hook = lambda pc, a, n, v: fifo_log.append((n, v & (M32 if n == 4 else (1 << 8 * n) - 1))) if 0xCC008000 <= a < 0xCC008010 else None
emu.record_calls = False
emu.call_hook = None


def write_tak_state(st):
    i = 0
    for n, o, total, esz in gxname.FIELDS:
        if n in ('texRegionCallback', 'tlutRegionCallback'): continue
        for k in range(total // esz):
            a = GX_BASE + o + k * esz
            if esz == 4: emu.ww(a, st[i])
            elif esz == 2: emu.wh(a, st[i])
            else: emu.wb(a, st[i])
            i += 1


def run_tak(addr, ret, specs, vals, cvariant, state=None):
    emu.mem[:] = SNAP
    if state is not None: write_tak_state(state)
    emu.mmio.clear() if hasattr(emu.mmio, 'clear') else None
    for k in range(32): emu.r[k] = 0
    emu.r[1] = STACK; emu.r[2] = 0x8041CCE0; emu.r[13] = 0x8040CCE0
    emu.cr = 0; emu.stack = []
    ii = 3; fi = 1; sc = SCR
    bufaddrs = []
    stk = 0
    for s, v in zip(specs, vals):
        if s[0] == 'i' and ii > 10:
            emu.ww(STACK + 8 + 4 * stk, v & M32); stk += 1
        elif s[0] == 'i': emu.r[ii] = v & M32; ii += 1
        elif s[0] in ('f', 'd'): emu.f[fi] = v; fi += 1
        elif s[0] == 'c':
            if cvariant == 'packed': emu.r[ii] = v & M32
            else:
                emu.ww(sc, v); emu.r[ii] = sc; sc += 32
            ii += 1
        else:
            emu.r[ii] = sc; ii += 1
            for k, w in enumerate(v): emu.ww(sc + 4 * k, w)
            bufaddrs.append((sc, len(v))); sc += 4 * len(v) + 32
    emu.lr = SENT
    del fifo_log[:]
    if GD:
        obj, buf = SCR + 0x4000, SCR + 0x5000
        for k, w in enumerate((buf, 1024, buf, buf + 1024)): emu.ww(obj + 4 * k, w)
        emu.ww(0x80406308, obj)
    try:
        emu.run(addr, emu.steps + 40000, stop=lambda e: e.pc == SENT)
    except Halt as ex:
        if os.environ.get('GXI_DEBUG'): print('TAK HALT', hex(addr), ex, file=sys.stderr)
        return None
    if emu.pc != SENT:
        if os.environ.get('GXI_DEBUG'): print('TAK NORETURN', hex(addr), hex(emu.pc), file=sys.stderr)
        return None
    rt = ret.strip()
    if rt == 'void': r = None
    elif rt in ('f32', 'float'): r = emu.f[1]
    else: r = emu.r[3] & M32
    bufs = [[emu.rw(a + 4 * k) for k in range(n)] for a, n in bufaddrs]
    if GD:
        used = (emu.rw(SCR + 0x4008) - (SCR + 0x5000)) & M32
        dl = [(1, emu.rb(SCR + 0x5000 + k)) for k in range(min(used, 1024))]
        return {'ret': r, 'bufs': bufs, 'fifo': dl, 'state': []}
    return {'ret': r, 'bufs': bufs, 'fifo': list(fifo_log), 'state': tak_state(emu.rd, GX_BASE), 'ptrs': [a for a, n in bufaddrs]}


def ret_same(rt, a, b):
    rt = rt.strip()
    if rt == 'void': return True
    if rt in ('f32', 'float'): return abs(a - b) <= 1e-4 * max(1.0, abs(a), abs(b))
    mask = 0xff if rt in ('u8', 'GXBool', 'BOOL') and False else M32
    if rt in ('u8', 's8'): mask = 0xff
    elif rt in ('u16', 's16'): mask = 0xffff
    return (a & mask) == (b & mask)


def norm_ptrs(fifo, ptrs):
    out = []
    for sz, v in fifo:
        for k, p in enumerate(ptrs):
            if sz == 4 and (v == p or v == (p & 0x3fffffff) or v == ((p & 0x3fffffff) >> 5) or v == (p >> 5)): v = 0xDEAD0000 + k; break
        out.append((sz, v))
    return out


def same(rt, t, h, specs=()):
    t = dict(t); h = dict(h)
    if t.get('ptrs') or h.get('ptrs'):
        t['fifo'] = norm_ptrs(t['fifo'], t.get('ptrs', [])); h['fifo'] = norm_ptrs(h['fifo'], h.get('ptrs', []))
    if not ret_same(rt, t['ret'], h['ret']): return False, 'ret'
    kinds = [sp[2] for sp in specs if sp[0] == 'p']
    for bi, (bt, bh) in enumerate(zip(t['bufs'], h['bufs'])):
        if len(bt) != len(bh): return False, 'buf'
        fl = bi < len(kinds) and kinds[bi] == 'f'
        for x, y in zip(bt, bh):
            if fl:
                if not close(x, y, True): return False, 'buf'
            elif x != y: return False, 'buf'
    if len(t['fifo']) != len(h['fifo']): return False, 'fifo-len'
    for (sa, va), (sb, vb) in zip(t['fifo'], h['fifo']):
        if sa != sb or not (va == vb or (sa == 4 and close(va, vb))): return False, 'fifo'
    if len(t['state']) != len(h['state']): return False, 'state'
    for x, y in zip(t['state'], h['state']):
        if x != y and not close(x, y): return False, 'state'
    return True, ''


def effect(h, init_state, vals_before):
    bufs_in = [v for s_, v in vals_before if s_[0] == 'p'] if vals_before and isinstance(vals_before[0], tuple) else []
    return bool(h['ret']) or bool(h['fifo']) or h['state'] != h['pre'] or any(a != b for a, b in zip(h['bufs'], bufs_in))


def arity(addr_list, sizes, rd):
    """Which argument registers (r3..r10, f1..f8) does each function read before writing them (linear scan of the machine code)?"""
    res = {}
    for a in addr_list:
        written = set(); used = set()
        def rdg(r, cls='r'):
            if (cls, r) not in written: used.add((cls, r))
        def wrg(r, cls='r'): written.add((cls, r))
        for pc in range(a, a + sizes[a], 4):
            i = rd(pc, 4); op = i >> 26
            d = (i >> 21) & 31; ra = (i >> 16) & 31; rb = (i >> 11) & 31
            if op in (14, 15):
                if ra: rdg(ra)
                wrg(d)
            elif op in (24, 25, 26, 27, 28, 29): rdg(d); wrg(ra)
            elif op in (32, 34, 40, 42): (ra and rdg(ra)); wrg(d)
            elif op in (33, 35, 41, 43): rdg(ra); wrg(d); wrg(ra)
            elif op in (48, 50): (ra and rdg(ra)); wrg(d, 'f')
            elif op in (49, 51): rdg(ra); wrg(d, 'f'); wrg(ra)
            elif op in (36, 38, 44): rdg(d); (ra and rdg(ra))
            elif op in (37, 39, 45): rdg(d); rdg(ra); wrg(ra)
            elif op in (52, 54): rdg(d, 'f'); (ra and rdg(ra))
            elif op in (53, 55): rdg(d, 'f'); rdg(ra)
            elif op == 46:
                (ra and rdg(ra))
                for k in range(d, 32): wrg(k)
            elif op == 47:
                (ra and rdg(ra))
                for k in range(d, 32): rdg(k)
            elif op in (7, 8, 12, 13): rdg(ra); wrg(d)
            elif op in (10, 11): rdg(ra)
            elif op in (20, 21, 23):
                rdg(d); wrg(ra)
                if op == 23: rdg(rb)
            elif op == 31:
                xo = (i >> 1) & 0x3ff; x9 = xo & 0x1ff
                if xo in (0, 32): rdg(ra); rdg(rb)
                elif x9 in (266, 40, 235, 75, 11, 491, 459, 10, 8, 138, 136): rdg(ra); rdg(rb); wrg(d)
                elif x9 in (104, 202, 200, 234, 232): rdg(ra); wrg(d)
                elif xo in (28, 60, 124, 284, 316, 412, 444, 476, 24, 536, 792): rdg(d); rdg(rb); wrg(ra)
                elif xo in (824, 26, 922, 954): rdg(d); wrg(ra)
                elif xo in (23, 87, 279, 343, 534, 790): (ra and rdg(ra)); rdg(rb); wrg(d)
                elif xo in (55, 119, 311, 375): rdg(ra); rdg(rb); wrg(d); wrg(ra)
                elif xo in (151, 215, 407, 662, 918): rdg(d); (ra and rdg(ra)); rdg(rb)
                elif xo in (183, 247, 439): rdg(d); rdg(ra); rdg(rb); wrg(ra)
                elif xo in (535, 599): (ra and rdg(ra)); rdg(rb); wrg(d, 'f')
                elif xo in (663, 727, 983): rdg(d, 'f'); (ra and rdg(ra)); rdg(rb)
                elif xo in (339, 19, 83): wrg(d)
                elif xo in (467, 146, 144): rdg(d)
            elif op in (59, 63):
                xo5 = (i >> 1) & 31; xo10 = (i >> 1) & 0x3ff
                if op == 63 and xo10 in (0, 32): rdg(ra, 'f'); rdg(rb, 'f')
                elif op == 63 and xo10 in (12, 14, 15, 40, 72, 136, 264): rdg(rb, 'f'); wrg(d, 'f')
                elif xo5 in (21, 20, 18): rdg(ra, 'f'); rdg(rb, 'f'); wrg(d, 'f')
                elif xo5 == 25: rdg(ra, 'f'); rdg((i >> 6) & 31, 'f'); wrg(d, 'f')
                elif xo5 in (28, 29, 30, 31, 23): rdg(ra, 'f'); rdg(rb, 'f'); rdg((i >> 6) & 31, 'f'); wrg(d, 'f')
                elif xo5 in (24, 26): rdg(rb, 'f'); wrg(d, 'f')
        ni = max([n - 2 for k, n in used if k == 'r' and 3 <= n <= 10] or [0])
        nf = max([n for k, n in used if k == 'f' and 1 <= n <= 8] or [0])
        res[a] = (ni, nf)
    return res


def main():
    protos = parse_protos()
    cands = {}
    have = set(open(B + '/exports.txt').read().split())
    for name, (ret, ps, fn) in protos.items():
        if name not in have: continue
        cands[name] = (ret, [spec_of(t, n) for t, n in ps], fn)
    syms = {}
    for l in open(R + '/config/G2FE78/symbols.txt'):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);.*type:function.*size:0x([0-9A-F]+)', l)
        if m: syms[int(m.group(2), 16)] = (m.group(1), int(m.group(3), 16))
    targets = sorted(a for a in syms if LO <= a < HI)
    if not NAMED: targets = [a for a in targets if syms[a][0].startswith('fn_')]
    if ONLY: targets = [a for a in targets if syms[a][0] in ONLY or '%08X' % a in ONLY]
    # shapes
    shapes = collections.defaultdict(list)
    for n, (ret, specs, fn) in cands.items():
        shapes[(tuple(specs), ret)].append(n)
    print('candidates', len(cands), 'shapes', len(shapes), 'targets', len(targets), file=sys.stderr)
    # host state template
    init_state = tak_state(emu.rd, GX_BASE)
    if os.environ.get('GXI_DUMPSTATE'):
        json.dump(init_state, open(os.environ['GXI_DUMPSTATE'], 'w')); sys.exit(0)
    HOST.set_state(init_state)
    ar = arity(targets, {a: syms[a][1] for a in targets}, emu.rd)
    print('address\tdtk_name\tmatch\tkind\tagree\tpartial\tnotes')
    for a in targets:
        nm, size = syms[a]
        results = collections.defaultdict(lambda: [0, 0, 0])   # cand -> [agree trials, trials, effect trials]
        tak_cache = {}
        nruns = 0
        ui, uf = ar.get(a, (0, 0))
        if os.environ.get('GXI_DEBUG'): print('# arity', nm, ui, uf, file=sys.stderr)
        for (specs, ret), names in shapes.items():
            ni = sum(1 for s_ in specs if s_[0] in ('i', 'p', 'c')); nf = sum(1 for s_ in specs if s_[0] in ('f', 'd'))
            if not ((ui - 1 <= ni <= ui + 1 or (ui >= 8 and ni >= 7)) and uf <= nf <= uf + 1): continue
            cv_list = ['packed', 'ptr'] if any(s[0] == 'c' for s in specs) else ['packed']
            for cv in cv_list:
                alive = list(names)
                for t in range(TRIALS):
                    if not alive: break
                    rng = random.Random(zlib.crc32(('%x/%s/%d' % (a, repr(specs), t)).encode()))
                    vals = make_args(rng, specs, t)
                    st = None if GD else (randomized_state(init_state, rng) if t > 0 else init_state)
                    tk = run_tak(a, ret, specs, vals, cv, st)
                    nruns += 1
                    if tk is None: break
                    nxt = []
                    for cn in alive:
                        h = HOST.run(cn, ret, specs, vals, st)
                        if h is None: continue
                        ok, why = same(ret, tk, h, specs)
                        if os.environ.get('GXI_DEBUG') == cn: print('DBG', cn, 'trial', t, 'vals', vals, 'ok', ok, why, 'tak ret', tk['ret'], 'host ret', h['ret'], 'tbuf', tk['bufs'], 'hbuf', h['bufs'], 'tfifo', [(a, hex(b)) for a, b in tk['fifo']], 'hfifo', [(a, hex(b)) for a, b in h['fifo']], 'dstate', [i for i, (x, y) in enumerate(zip(h['pre'], h['state'])) if x != y][:4], 'effect', effect(h, init_state, [(sp, v) for sp, v in zip(specs, vals)]), file=sys.stderr)
                        r = results[(cn, cv)]
                        r[1] += 1
                        if ok:
                            r[0] += 1
                            if effect(h, init_state, [(sp, v) for sp, v in zip(specs, vals)]): r[2] += 1
                            nxt.append(cn)
                    alive = nxt
        print('#', nm, 'runs', nruns, 'crashes', HOST.crashes, 'arity', ar.get(a), file=sys.stderr)
        scored = sorted(((v[0] / max(1, v[1]), v[2], k, v) for k, v in results.items() if v[1] and v[0]), key=lambda x: (-x[0], -x[1]))
        exact = [(k[0], v) for fr, ef, k, v in scored if fr == 1.0 and v[2] >= 2]
        if exact:
            print('%08X\t%s\t%s\texact\t%d/%d\t\t%s' % (a, nm, ','.join(sorted(set(c for c, v in exact))[:6]), exact[0][1][0], exact[0][1][1], ''))
        else:
            near = [(k[0], '%d/%d' % (v[0], v[1])) for fr, ef, k, v in scored[:3] if fr >= 0.5 and ef > 0]
            print('%08X\t%s\t%s\tnear\t\t%s\t' % (a, nm, ','.join(c for c, _ in near), ','.join(x for _, x in near)) if near else '%08X\t%s\t\tnone\t\t\t' % (a, nm))
        sys.stdout.flush()


main()
