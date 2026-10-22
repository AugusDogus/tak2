# gxprobe.py - run the game with the SDK's own GX code executing natively and a capturing "GPU" behind the FIFO.
# For every GX-range function the game calls it records the FIFO bytes / hardware register writes each call produced
# (the fingerprint used by gxname.py to name the function). usage: gxprobe.py [--steps N] [--out FILE.json]
import sys, os, json, struct, collections
sys.path.insert(0, os.path.dirname(__file__))
import bootenv
from dolemu import Halt

steps = 30000000
out = 'build/port/gx_probe.json'
ap = sys.argv[1:]
for i, a in enumerate(ap):
    if a == '--steps': steps = int(ap[i + 1])
    if a == '--out': out = ap[i + 1]

emu, os_, hlelog = bootenv.make(native_gx=True)
for nm in ('GXDrawDone', 'GXInit'):
    pass
GX = lambda a: bootenv.GX_LO <= a < bootenv.GX_HI
FIFO = (0xCC008000, 0xCC008010)
recs = {}          # fn -> dict
cur = {'rec': None, 'call': None}


def rec_for(fn):
    r = recs.get(fn)
    if r is None:
        r = recs[fn] = {'calls': 0, 'sigs': collections.OrderedDict(), 'args': [], 'hw': collections.OrderedDict(), 'inline_from': collections.Counter()}
    return r


def on_call(target, caller, kind):
    if GX(target) and not GX(caller):
        r = rec_for(target)
        r['calls'] += 1
        if len(r['args']) < 6:
            r['args'].append([emu.r[k] for k in range(3, 9)] + [struct.unpack('>Q', struct.pack('>d', emu.f[k]))[0] for k in range(1, 5)])
        cur['rec'] = r
        cur['call'] = {'fifo': [], 'hw': []}
        cur.setdefault('open', []).append(r)
        # finalise previous call lazily: signatures are stored when the next outer call starts
        flush()
        cur['call'] = {'fifo': [], 'hw': [], 'r': r}


def flush():
    pass


pending = {'c': None}


def finish_pending():
    c = pending['c']
    if c is not None:
        r = c['r']
        key = (tuple(c['fifo']), tuple(c['hw']), tuple(sorted(c['mem'])))
        if len(r['sigs']) < 40 and key not in r['sigs']:
            r['sigs'][key] = 1
        elif key in r['sigs']:
            r['sigs'][key] += 1
    pending['c'] = None


def on_call2(target, caller, kind):
    if GX(target) and not GX(caller):
        finish_pending()
        r = rec_for(target)
        r['calls'] += 1
        if len(r['args']) < 6:
            r['args'].append([emu.r[k] for k in range(3, 9)] + [struct.unpack('>Q', struct.pack('>d', emu.f[k]))[0] for k in range(1, 5)])
        pending['c'] = {'fifo': [], 'hw': [], 'mem': set(), 'r': r}
        if not GXD['base']: GXD['base'] = emu.rw(0x80407340)


def on_mmio(pc, a, n, v):
    c = pending['c']
    if FIFO[0] <= a < FIFO[1]:
        if GX(pc) and c is not None:
            c['fifo'].append((n, v & (0xffffffff if n == 4 else (1 << 8 * n) - 1)))
        else:
            # game code writing the FIFO directly (inline GXWGFifo store)
            rec_for(('inline', pc))['inline_from'][pc] += 1
    else:
        if c is not None and GX(pc):
            c['hw'].append((a, v))


GXD = {'base': 0}


def on_wr(a, n, v):
    c = pending['c']
    if c is None: return
    g = GXD['base']
    if g and g <= a < g + 0x5b0 and GX(emu.pc):
        c['mem'].add(((a - g) & ~3, ))


emu.wr_hook = on_wr
emu.call_hook = on_call2
emu.mmio_hook = on_mmio
emu.record_calls = False
res = None
try:
    res = emu.run(emu.entry, steps)
except Halt as ex:
    res = 'HALT: %s' % ex
finish_pending()
# id -> field map of this DOL's GXData (top byte of each u32 shadow register)
import gxname
g = emu.rw(0x80407340)
idmap = {}
for n, o, sz, _e in gxname.FIELDS:
    if n not in ('lpSize', 'suTs0', 'suTs1', 'suScis0', 'suScis1', 'tref', 'iref', 'bpMask', 'IndTexScale0', 'IndTexScale1', 'tevc', 'teva', 'tevKsel',
                 'cmode0', 'cmode1', 'zmode', 'peCtrl', 'cpDispSrc', 'cpDispSize', 'cpDispStride', 'cpDisp', 'cpTexSrc', 'cpTexSize', 'cpTexStride', 'cpTex', 'genMode'): continue
    for k in range(sz // 4):
        w = emu.rw(g + o + 4 * k)
        if 0x01 <= (w >> 24) <= 0xfe:
            idmap.setdefault(w >> 24, n)
idmap.setdefault(0, 'genMode')
json.dump({str(k): v for k, v in idmap.items()}, open(os.path.join(os.path.dirname(out), 'gx_idmap.json'), 'w'))
print('result', res, 'steps', emu.steps, 'frames', os_.frames)
js = {}
for fn, r in recs.items():
    key = '%08X' % fn if isinstance(fn, int) else 'inline_%08X' % fn[1]
    js[key] = {'calls': r['calls'], 'args': r['args'], 'inline': sum(r['inline_from'].values()),
               'sigs': [{'fifo': [list(x) for x in k[0]], 'hw': [list(x) for x in k[1]], 'mem': [x[0] for x in k[2]], 'n': n} for k, n in r['sigs'].items()]}
os.makedirs(os.path.dirname(out), exist_ok=True)
json.dump(js, open(out, 'w'))
print('functions probed', len(js), 'with fifo output', sum(1 for v in js.values() if any(s['fifo'] for s in v['sigs'])))
