# hostdiff.py [--trials N] [--src FILE] FN...: generic host-build differential (port gmtest harness, random pointer-rich arena).
# Needs tools/port and include/ (this repository) and clang++. HD=-v prints the first failing trials, HD_FPC=fast|off sets -ffp-contract.
# gmtest.py - differential test of decompiled functions built for the HOST (arm64 macOS, guest-memory shim)
# against the ORIGINAL PowerPC code run in tools/port/dolemu.py (same interpreter family as tools/match/ppcdiff.py,
# whole-program so it can map the real DOL image).
#   python3 tools/port/gmtest/gmtest.py [--trials N] [FN ...]
# Pipeline per function: xform.py (host source) -> clang++ -> trial file from the PPC run -> host replay (main.cpp).
import sys, os, re, json, random, struct, subprocess, hashlib, time, zlib

R = os.getcwd()
sys.path.insert(0, R + '/tools/port')
from dolemu import Emu, Halt, M32

HERE = R + '/tools/port/gmtest'
SCR = 0x80800000
STACK = 0x80FFE000
SENT = 0x80000004
DOL = R + '/orig/G2FE78/sys/main.dol'


class Scratch:
    def __init__(self, rng):
        self.rng = rng; self.top = SCR; self.patches = []

    def alloc(self, n, rnd=True, align=16):
        self.top = (self.top + align - 1) & ~(align - 1)
        a = self.top; self.top += n
        if rnd: self.patches.append((a, bytes(self.rng.randrange(256) for _ in range(n))))
        return a

    def put32(self, a, v): self.patches.append((a, struct.pack('>I', v & M32)))
    def put16(self, a, v): self.patches.append((a, struct.pack('>H', v & 0xffff)))
    def putf(self, a, f): self.patches.append((a, struct.pack('>f', f)))


def fl(rng):
    return rng.choice([0.0, -1.5, 0.016, 0.5, 3.0, -0.001, 100.0, rng.uniform(-10, 10)])



SRC_OVERRIDE = None
LIBCN = ('memset', 'memcpy', 'memmove', 'strcpy', 'strlen', 'strcmp', 'strcat', 'strncpy')   # run natively on the host, as guest code in the emulator
INC = os.environ.get('HD_INC', R + '/include')   # host headers: the port's (portified) include tree
SKIP = [0]
ARENA = 0x80800000; ASZ = 0x10000
def generic(rng, S, meta, t):
    """random arena whose words are a mix of in-arena pointers, small ints, floats and noise; pointer arguments and pointer results point into it"""
    import struct as st
    b = bytearray()
    def ptr(): return ARENA + 0x1000 + (rng.randrange((ASZ - 0x2000) // 16) * 16)
    mode = t % 4
    for i in range(ASZ // 4):
        x = rng.random()
        if x < 0.40: w = ptr()
        elif x < 0.65: w = rng.choice([0, 0, 1, 2, 3, 4, 7, 0xffffffff, 0x10, 0x100])
        elif x < 0.80: w = st.unpack('>I', st.pack('>f', fl(rng)))[0]
        else: w = rng.getrandbits(32) if mode else rng.getrandbits(8)
        b += st.pack('>I', w)
    S.patches.append((ARENA, bytes(b)))
    ints = []; floats = []
    for c in meta['param_classes']:
        if c == 'ptr': ints.append(ptr())
        elif c in ('float', 'double'): floats.append(fl(rng))
        else: ints.append(rng.choice([0, 1, 2, 3, 5, 0x10, 0xff, 0xffffffff, rng.getrandbits(32)]))
    rets = {}
    for k, v in meta['callees'].items():
        try: ca = int(k[3:], 16) if k.startswith('fn_') else None
        except ValueError: ca = None
        if ca is None: continue
        rc = classify_ret(v['ret'])
        if rc == 'ptr' or (rc == 'int' and mode >= 2):
            rets[ca] = (lambda hv: ARENA + 0x1000 + (hv % ((ASZ - 0x2000) // 16)) * 16)
    for ca in (0x801BB8D8, 0x801BB95C): rets[ca] = (lambda hv: ARENA + 0x1000 + (hv % ((ASZ - 0x2000) // 16)) * 16)
    virt = [0x801BB8D8, 0x801BB95C, 0x801BBA44, 0x801BB9E0] + [ARENA + 0x1000 + k * 16 for k in range((ASZ - 0x2000) // 16)]   # any in-arena pointer may be called (vtable entries, callbacks)
    return ints, floats, rets, virt
# Targeted setups (instead of the random arena) for functions with a known crash case. Their trials let the original read through the
# low physical alias (0x00000000..0x017FFFFF) and the uncached mirror like the port's GuestMem::canon does: the native version must read the same.
def s_80236EDC(rng, S):   # weld a vertex: index of an existing one within the distance, else append; p = NULL + 44*12 in the 2026-10-13 crash
    o = S.alloc(0x20); L = S.alloc(0x40)
    S.put32(o + 0x10, L)
    n = rng.choice([0, 1, 3]); cap = n + rng.choice([1, 4])
    data = S.alloc(0x18 * cap)
    for k in range(n * 6): S.putf(data + 4 * k, fl(rng))
    S.put32(L, 0); S.put32(L + 0x14, 4); S.put32(L + 0x18, n); S.put32(L + 0x1c, cap); S.put32(L + 0x20, data)
    p = rng.choice([0x210, 0x204 + 12 * rng.randrange(40), 0xC0000210, 0xC0800000 + 16 * rng.randrange(64), S.alloc(12)])
    return [o, p, S.alloc(12)], [], {}, []
def s_80236DB8(rng, S):   # three vertices per record: lbl_803A81F4[record byte 0x1F] + index * 12, the table entry may be NULL
    o = S.alloc(0x20); m = S.alloc(0x30); q = S.alloc(0x20)
    S.put32(o + 0xc, m); S.put32(o + 0x10, q); S.put32(q + 0x18, rng.choice([0, -1, 0, 1]))
    n = rng.choice([1, 2, 3]); e = S.alloc(0x4c * n)
    S.put32(m + 0x18, n); S.put32(m + 0x20, e)
    for i in range(n):
        tr = S.alloc(0x20); S.put32(e + 0x4c * i, tr)
        S.put32(tr + 0x14, rng.choice([0, 1, 44, rng.randrange(200)])); S.put32(tr + 0x18, rng.choice([0, 44, rng.randrange(200)]))
        b = rng.randrange(8); S.patches.append((tr + 0x1c, bytes([rng.randrange(60), rng.choice([0, 1]), 0, b])))
        S.put32(0x803A81F4 + 4 * b, rng.choice([0, 0, S.alloc(12 * 64)]))
    return [o], [], {}, []
def _tri_obj(rng, S, with_n):   # o->m (+0xc), m->tris (+0x20) of 0x4c-byte records whose first word points at the vertex-index record
    o = S.alloc(0x20); m = S.alloc(0x30); S.put32(o + 0xc, m)
    n = rng.choice([1, 2, 4]); e = S.alloc(0x4c * n); S.put32(m + 0x20, e)
    if with_n: S.put32(m + 0x18, n)
    for i in range(n):
        tr = S.alloc(0x20); S.put32(e + 0x4c * i, tr)
        S.put32(tr + 0x14, rng.randrange(64)); S.put32(tr + 0x18, rng.randrange(64))
        b = rng.randrange(8); S.patches.append((tr + 0x1c, bytes([rng.randrange(64), 0, 0, b])))
        S.put32(0x803A81F4 + 4 * b, S.alloc(12 * 64))   # never NULL here: these test the table stride (BeArr<Vec3f*>)
    return o, rng.choice(list(range(n)) + [n, -1]) if with_n else rng.randrange(n)
def s_802377A8(rng, S):   # centroid of a record's three vertices: (out, o, idx)
    o, i = _tri_obj(rng, S, False); return [S.alloc(12), o, i], [], {}, []
def s_80237668(rng, S):   # the same with a range check: (o, idx, out)
    o, i = _tri_obj(rng, S, True); return [o, i, S.alloc(12)], [], {}, []
SETUPS = {'fn_80236EDC': s_80236EDC, 'fn_80236DB8': s_80236DB8, 'fn_802377A8': s_802377A8, 'fn_80237668': s_80237668}
def classify_ret(t):
    t = t.replace('const', '').strip()
    return 'ptr' if t.endswith('*') else 'float' if t in ('float', 'double') else 'void' if t == 'void' else 'int'
def hd_main():
    """the port's gmtest main.cpp with three tolerances: stack addresses (host carve-outs differ by design), a null guest pointer plus an offset
    (no host representation), NaN == NaN; a host pointer where the original passes a stack address is reported as HOSTLOCAL"""
    out = R + '/build/match/hd_main.cpp'
    t = open(HERE + '/main.cpp').read()
    a = "    for (int i = 0; i < ni; i++) if (i >= (int)e.ints.size() || e.ints[i] != ints[i]) {"
    b = '        if (!(fabs(x - y) <= 1e-6 * fmax(1.0, fabs(y)))) { prob("call %08X float arg'
    c = '        else if (tr.floatRet) { if (!(fabs(r.f1 - tr.ef1) <= 1e-6 * fmax(1.0, fabs(tr.ef1)))) prob('
    d = 'prob("call %08X int arg %d = %08X expected %08X", target, i, ints[i], i < (int)e.ints.size() ? e.ints[i] : 0); break; }'
    if a not in t or b not in t or c not in t or d not in t: raise SystemExit('gmtest main.cpp changed: update hd_main() in hostdiff.py')
    t = t.replace(a, """    auto stk = [](u32 v) { return v >= 0x80FE0000u && v < 0x81000000u; };
    for (int i = 0; i < ni && i < 8; i++) if (i >= (int)e.ints.size() || (e.ints[i] != ints[i] && !(stk(e.ints[i]) && stk(ints[i])) && !(e.ints[i] < 0x00100000u && e.ints[i] >= 0x100 && (ints[i] < 0x80000000u || ints[i] >= 0x81800000u)))) {""")
    t = t.replace(b, '        if (!(fabs(x - y) <= 1e-6 * fmax(1.0, fabs(y))) && !(x != x && y != y) && !(x == y)) { prob("call %08X float arg')
    t = t.replace(c, '        else if (tr.floatRet) { if (!(fabs(r.f1 - tr.ef1) <= 1e-6 * fmax(1.0, fabs(tr.ef1))) && !(r.f1 != r.f1 && tr.ef1 != tr.ef1) && !(r.f1 == tr.ef1)) prob(')
    t = t.replace(d, 'if (i < (int)e.ints.size() && e.ints[i] >= 0x80FE0000u && e.ints[i] < 0x81000000u && (ints[i] < 0x80000000u || ints[i] >= 0x81800000u)) prob("HOSTLOCAL call %08X int arg %d is a host pointer (original passes a stack address)", target, i); else ' + d)
    os.makedirs(R + '/build/match', exist_ok=True)
    if not os.path.exists(out) or open(out).read() != t: open(out, 'w').write(t)
    return out


def xform(fn):
    cmd = ['python3', HERE + '/xform.py', fn]
    if SRC_OVERRIDE: cmd += ['--override', SRC_OVERRIDE]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode: raise SystemExit('xform failed for %s: %s' % (fn, (r.stdout + r.stderr)[-400:]))


def build(fn):
    d = R + '/build/port/gm/' + fn
    # the generated libc stubs would interpose the harness's own memcpy/memset: drop them (host libc works on guest memory directly)
    st = open(d + '/stubs.cpp').read()
    st2 = re.sub(r'extern "C" [^\n{]*\b(?:%s)\([^\n]*\{\n(?:    [^\n]*\n)*\}\n' % '|'.join(LIBCN), '', st)
    if st2 != st: open(d + '/stubs.cpp', 'w').write(st2)
    t0 = time.time()
    cmd = ['clang++', '-std=c++17', '-O2', '-fno-strict-aliasing', '-ffp-contract=' + os.environ.get('HD_FPC', 'off'), '-Wno-everything', '-I', HERE, '-I', INC, '-include', 'stdarg.h',
           '-o', d + '/t', hd_main(), d + '/unit.cpp', d + '/stubs.cpp', d + '/invoke.cpp', R + '/tools/match/hd_support.cpp']
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode: raise SystemExit('build failed for %s:\n%s' % (fn, r.stderr[:3000]))
    return time.time() - t0


def hx(b): return b.hex()


def fbits(x): return '%016x' % struct.unpack('>Q', struct.pack('>d', x))[0]


def ppc_trials(fn, meta, ntrials):
    emu = Emu(DOL, R + '/config/G2FE78/symbols.txt')
    emu.record_calls = False
    _oi = emu._idx
    def _strict(a):
        a &= M32
        if fn in SETUPS and (a < 0x01800000 or 0xC0000000 <= a < 0xC1800000): return _oi(a)   # low / uncached aliases, as GuestMem::canon
        if a < 0x80003000 or a >= 0x81800000: raise Halt('wild access %08X' % a)
        return _oi(a)
    emu._idx = _strict
    base = bytes(emu.mem)
    # libc runs natively: memset/memcpy as host-style functions
    sy = emu.sym_by_name
    emu.hle[sy['memset']] = lambda e: (e.write_bytes(e.r[3], bytes([e.r[4] & 0xff]) * e.r[5]), e.r[3])[1]
    emu.hle[sy['memcpy']] = lambda e: (e.write_bytes(e.r[3], e.read_bytes(e.r[4], e.r[5])), e.r[3])[1]
    addr = int(fn[3:], 16)
    out = []
    for t in range(ntrials):
        rng = random.Random(zlib.crc32(("%s/%d" % (fn, t)).encode()))
        S = Scratch(rng)
        ints, floats, rets, virt = SETUPS[fn](rng, S) if fn in SETUPS else generic(rng, S, meta, t)
        emu.mem[:] = base
        for a, b in S.patches: emu.write_bytes(a, b)
        pre = bytes(emu.mem[:0x01800000])
        events = []
        callee_addrs = [int(k[3:], 16) if k.startswith('fn_') else sy[k] for k in meta['callees'] if k not in LIBCN and (k.startswith('fn_') or k in sy)] + list(virt)
        callee_addrs = list(dict.fromkeys(callee_addrs))
        for ca in callee_addrs:
            def mk(ca):
                def h(e):
                    idx = len(events)
                    hv = int.from_bytes(hashlib.sha1(('%x/%d' % (ca, idx)).encode()).digest()[:4], 'big')
                    r3 = rets[ca](hv) if ca in rets else hv % 5
                    f1 = float(struct.unpack('>f', struct.pack('>f', (hv % 1000) / 8.0))[0])
                    events.append((ca, [e.r[k] for k in range(3, 11)], [e.f[k] for k in range(1, 9)], r3, f1))
                    e.f[1] = f1
                    return r3
                return h
            emu.hle[ca] = mk(ca)
        for k in range(32): emu.r[k] = 0
        emu.cr = 0; emu.pc = 0
        emu.r[1] = STACK; emu.r[2] = 0x8041CCE0; emu.r[13] = 0x8040CCE0
        ii = 3
        for v in ints:
            emu.r[ii] = v & M32; ii += 1
        fi = 1
        for v in floats:
            emu.f[fi] = float(struct.unpack('>f', struct.pack('>f', v))[0]); fi += 1
        emu.lr = SENT
        emu.stack = []
        try:
            emu.run(addr, emu.steps + 200000, stop=lambda e: e.pc == SENT)
        except Halt as ex:
            SKIP[0] += 1; continue
        except Exception as ex:
            SKIP[0] += 1; continue
        if emu.pc != SENT: SKIP[0] += 1; continue
        post = bytes(emu.mem[:0x01800000])
        diff = {}
        for i in range(0, 0x01800000, 4096):
            if pre[i:i + 4096] != post[i:i + 4096]:
                for j in range(i, i + 4096):
                    if pre[j] != post[j]:
                        a = 0x80000000 + j
                        if 0x80FE0000 <= a < 0x81000000: continue
                        diff[a] = post[j]
        lines = ['TRIAL', 'ARGI ' + ' '.join('%x' % (v & M32) for v in ints), 'ARGF ' + ' '.join(fbits(v) for v in floats)]
        for a, b in S.patches: lines.append('PATCH %x %s' % (a, hx(b)))
        for ca, ri, rf, r3, f1 in events:
            lines.append('EV %x 8 %s 8 %s %x %s' % (ca, ' '.join('%x' % x for x in ri), ' '.join(fbits(x) for x in rf), r3, fbits(f1)))
        rc = meta['ret_class']
        lines.append('EXPECT %x %s %s' % (emu.r[3] & M32, fbits(emu.f[1]), 'f' if rc == 'float' else ('v' if rc == 'void' else 'i')))
        runs = []
        for a in sorted(diff):
            if runs and runs[-1][0] + len(runs[-1][1]) == a: runs[-1][1].append(diff[a])
            else: runs.append([a, bytearray([diff[a]])])
        for a, b in runs: lines.append('MEMDIFF %x %s' % (a, hx(bytes(b))))
        lines.append('END')
        out.append('\n'.join(lines))
    return '\n'.join(out) + '\n'



def main():
    global SRC_OVERRIDE
    ap = sys.argv[1:]; n = 40; fns = []; i = 0
    while i < len(ap):
        if ap[i] == '--trials': n = int(ap[i + 1]); i += 2
        elif ap[i] == '--src': SRC_OVERRIDE = os.path.abspath(ap[i + 1]); i += 2
        else: fns.append(ap[i]); i += 1
    for fn in fns:
        SKIP[0] = 0
        try:
            xform(fn)
            meta = json.load(open(R + '/build/port/gm/%s/meta.json' % fn))
            build(fn)
            txt = ppc_trials(fn, meta, n)
        except SystemExit as ex:
            print('HOSTDIFF %s ERROR %s' % (fn, str(ex).replace('\n', ' | ')[:300])); continue
        tf = R + '/build/port/gm/%s/trials.txt' % fn
        open(tf, 'w').write(txt)
        nt = txt.count('TRIAL')
        if nt == 0: print('HOSTDIFF %s NOTRIALS skipped=%d' % (fn, SKIP[0])); continue
        try: r = subprocess.run([R + '/build/port/gm/%s/t' % fn, DOL, tf], capture_output=True, text=True, timeout=120)
        except subprocess.TimeoutExpired: print('HOSTDIFF %s HANG trials=%d' % (fn, nt)); continue
        last = r.stdout.strip().splitlines()[-1] if r.stdout.strip() else r.stderr.strip()[:300]
        print('HOSTDIFF %s %s trials=%d skipped=%d rc=%d  %s' % (fn, 'PASS' if r.returncode == 0 else 'FAIL', nt, SKIP[0], r.returncode, last[:200]))
        if r.returncode and '-v' in os.environ.get('HD', ''):
            for l in r.stdout.strip().splitlines()[:12]: print('   ', l[:300])
main()
