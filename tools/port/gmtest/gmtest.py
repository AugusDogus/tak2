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


# ---- per-function setups: return (ints, floats, ret_overrides{addr: value}, virtual_targets[list of addrs]) ----
def s_80052DA4(rng, S):
    return [rng.getrandbits(32), S.alloc(0x200)], [], {}, []

def s_80055420(rng, S):
    return [S.alloc(0x340)], [], {}, []

def s_8003C8D8(rng, S):
    p = S.alloc(0xf00)
    S.putf(p + 0xee8, rng.choice([0.0, -2.0, 0.01, 0.5, 5.0]))
    return [p], [fl(rng)], {}, []

def s_801BF868(rng, S):
    s = S.alloc(0x40)
    for off in (0x0, 0x14, 0x18): S.put32(s + off, rng.choice([0, S.alloc(0x20)]))
    S.put32(s + 4, rng.choice([0, 1, 7]))
    return [s], [], {}, []

def s_801C33E8(rng, S):
    p = S.alloc(0x10)
    v = rng.choice([0, S.alloc(0x20)])
    S.put32(p, v)
    vt = S.alloc(0x40, rnd=False)
    if v:
        S.put32(v + 4, vt)
        S.put16(vt + 8, 0); S.put32(vt + 12, 0x80001000)
        S.put16(vt + 0x10, rng.choice([0, 0, 8, -4])); S.put32(vt + 0x14, 0x80001010)
    return [p], [], {}, [0x80001000, 0x80001010]

def s_80053F78(rng, S):
    return [S.alloc(0x300)], [], {}, []

def s_8000FBA0(rng, S):
    return [S.alloc(64), S.alloc(64)], [], {}, []

def s_801B9AC8(rng, S):
    g = 0x803D40B4
    node = S.alloc(0x40)
    rets = {0x801B92B4: rng.choice([0, node])}
    if rng.random() < 0.5:
        S.put32(g, 0); S.put32(g + 4, 0)
    else:
        a = S.alloc(0x40); S.put32(g, a); S.put32(g + 4, a)
    S.put32(g + 12, rng.getrandbits(8))
    return [], [], rets, []

def s_80070FA0(rng, S):
    o = S.alloc(0x50)
    heap = S.alloc(0x20)
    vt = S.alloc(0xb0, rnd=False)
    S.put32(heap + 0xc, vt)
    S.put16(vt + 8 + 8 * 18, 0); S.put32(vt + 8 + 8 * 18 + 4, 0x80001020)
    S.put32(0x804055C0, heap)
    b = S.alloc(0x40)
    return [o], [], {0x80001020: rng.choice([b, 0x80900000])}, [0x80001020]

def s_8003C2E8(rng, S):
    return [S.alloc(0xf00), rng.getrandbits(32), rng.getrandbits(32)], [], {}, []

def s_8003C968(rng, S):
    p = S.alloc(0xf00)
    S.put32(p + 0xee4, rng.choice([0, 1, 2, 4, 5]))
    S.putf(0x803D5278, rng.choice([0.016, 0.033, 0.0, 1.0]))
    return [p], [], {}, []


SETUPS = {n[2:]: f for n, f in globals().items() if n.startswith('s_')}
SETUPS = {'fn_' + k[0:]: v for k, v in SETUPS.items()}
OVERRIDE = {'fn_801C33E8', 'fn_801B9AC8', 'fn_80070FA0'}


def xform(fn):
    cmd = ['python3', HERE + '/xform.py', fn]
    if fn in OVERRIDE: cmd += ['--override', HERE + '/overrides/%s.cpp' % fn]
    subprocess.run(cmd, check=True, capture_output=True)


def build(fn):
    d = R + '/build/port/gm/' + fn
    t0 = time.time()
    cmd = ['clang++', '-std=c++17', '-O2', '-fno-strict-aliasing', '-ffp-contract=off', '-Wno-everything', '-I', HERE, '-include', 'stdarg.h',
           '-o', d + '/t', HERE + '/main.cpp', d + '/unit.cpp', d + '/stubs.cpp', d + '/invoke.cpp']
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode: raise SystemExit('build failed for %s:\n%s' % (fn, r.stderr[:3000]))
    return time.time() - t0


def hx(b): return b.hex()


def fbits(x): return '%016x' % struct.unpack('>Q', struct.pack('>d', x))[0]


def ppc_trials(fn, meta, ntrials):
    emu = Emu(DOL, R + '/config/G2FE78/symbols.txt')
    emu.record_calls = False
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
        ints, floats, rets, virt = SETUPS[fn](rng, S)
        emu.mem[:] = base
        for a, b in S.patches: emu.write_bytes(a, b)
        pre = bytes(emu.mem[:0x01800000])
        events = []
        callee_addrs = [int(k[3:], 16) for k in meta['callees']] + list(virt)
        for ca in callee_addrs:
            def mk(ca):
                def h(e):
                    idx = len(events)
                    hv = int.from_bytes(hashlib.sha1(('%x/%d' % (ca, idx)).encode()).digest()[:4], 'big')
                    r3 = rets[ca] if ca in rets else hv % 5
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
            raise SystemExit('PPC run halted for %s trial %d: %s' % (fn, t, ex))
        if emu.pc != SENT: raise SystemExit('PPC run did not return for %s trial %d' % (fn, t))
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
    ap = sys.argv[1:]
    n = 60
    fns = []
    i = 0
    while i < len(ap):
        if ap[i] == '--trials': n = int(ap[i + 1]); i += 2
        else: fns.append(ap[i]); i += 1
    fns = fns or sorted(SETUPS)
    results = []
    for fn in fns:
        xform(fn)
        meta = json.load(open(R + '/build/port/gm/%s/meta.json' % fn))
        bt = build(fn)
        txt = ppc_trials(fn, meta, n)
        tf = R + '/build/port/gm/%s/trials.txt' % fn
        open(tf, 'w').write(txt)
        r = subprocess.run([R + '/build/port/gm/%s/t' % fn, DOL, tf], capture_output=True, text=True)
        last = r.stdout.strip().splitlines()[-1] if r.stdout.strip() else r.stderr.strip()[:300]
        print('%-14s build %.1fs  %s' % (fn, bt, last))
        if r.returncode:
            for l in r.stdout.strip().splitlines()[:-1]: print(l)
        results.append((fn, r.returncode == 0, last))
    print('PASS %d / %d' % (sum(1 for x in results if x[1]), len(results)))


main()
