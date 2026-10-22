# hostworker.py - serves reference-library calls for gxident.py over stdin/stdout (JSON lines), so a crash in the
# reference code (random arguments into 2004 SDK code) only costs a worker restart.
import sys, os, re, json, struct, ctypes, subprocess
sys.path.insert(0, os.path.dirname(__file__))
sys.argv = [sys.argv[0]]
R = os.getcwd()
B = R + '/build/port/gxref'
M32 = 0xffffffff
import gxname

lib = ctypes.CDLL(B + '/libgxref.dylib')
hostptr = ctypes.c_void_p.in_dll(lib, '__GXData').value
lib.gxcap_val.restype = ctypes.c_uint32
lib.gxcap_size.restype = ctypes.c_int
lib.gxcap_count.restype = ctypes.c_int
SKIP_FIELDS = {'texRegionCallback', 'tlutRegionCallback'}


def host_offsets():
    names = [f[0] for f in gxname.FIELDS]
    c = '#include <stddef.h>\n#include <stdio.h>\n#include "dolphin/gx.h"\n#include "src/gx/__gx.h"\nint main(){\n' + ''.join('printf("%s %%zu\\n", offsetof(GXData, %s));\n' % (n, n) for n in names) + 'return 0;}\n'
    open(B + '/offs.c', 'w').write(c)
    r = subprocess.run(['clang', '-fms-extensions', '-fdeclspec', '-include', B + '/prelude.h', '-I', B + '/include', '-I', B, '-I', B + '/src/gx', '-DNDEBUG', '-Dasm=', '-w', B + '/offs.c', B + '/gxcap.c', '-o', B + '/offs'], capture_output=True, text=True)
    if r.returncode: raise SystemExit(r.stderr[:2000])
    out = subprocess.run([B + '/offs'], capture_output=True, text=True).stdout.split()
    return {out[i]: int(out[i + 1]) for i in range(0, len(out), 2)}


HOFF = host_offsets()
host_size = None


def _unused_host_load_state(emu_mem_reader, g):
    for n, o, total, esz in gxname.FIELDS:
        if n in SKIP_FIELDS: continue
        for k in range(total // esz):
            v = emu_mem_reader(g + o + k * esz, esz)
            ctypes.memmove(hostptr + HOFF[n] + k * esz, struct.pack('<I' if esz == 4 else '<H' if esz == 2 else '<B', v), esz)


def host_state(emu_mem_reader=None):
    out = []
    for n, o, total, esz in gxname.FIELDS:
        if n in SKIP_FIELDS: continue
        for k in range(total // esz):
            raw = ctypes.string_at(hostptr + HOFF[n] + k * esz, esz)
            out.append(int.from_bytes(raw, 'little'))
    return out


def tak_state(rd, g):
    out = []
    for n, o, total, esz in gxname.FIELDS:
        if n in SKIP_FIELDS: continue
        for k in range(total // esz):
            out.append(rd(g + o + k * esz, esz))
    return out


def f_of(w):
    return struct.unpack('<f', struct.pack('<I', w & M32))[0]


def close(a, b):
    if a == b: return True
    fa, fb = f_of(a), f_of(b)
    if fa != fa and fb != fb: return True
    return abs(fa - fb) <= 1e-4 * max(1.0, abs(fa), abs(fb)) and abs(fa) < 1e9


def make_args(rng, specs):
    vals = []
    for s in specs:
        if s[0] == 'i': vals.append(rand_int(rng, s[1]))
        elif s[0] == 'f': vals.append(rand_f(rng))
        elif s[0] == 'd': vals.append(rand_f(rng))
        elif s[0] == 'c': vals.append(rng.getrandbits(32))
        else:
            n, k = s[1], s[2]
            vals.append([struct.unpack('>I', struct.pack('>f', rand_f(rng)))[0] if k == 'f' else rng.choice([0, 1, 2, 3, rng.getrandbits(32)]) for _ in range(n)])
    return vals


def run_host(name, ret, specs, vals):
    f = getattr(lib, name)
    argt = []; args = []; bufs = []
    for s, v in zip(specs, vals):
        if s[0] == 'i': argt.append(ctypes.c_uint32); args.append(v)
        elif s[0] == 'f': argt.append(ctypes.c_float); args.append(v)
        elif s[0] == 'd': argt.append(ctypes.c_double); args.append(v)
        elif s[0] == 'c':
            argt.append(ctypes.c_uint32); args.append(((v >> 24) & 255) | (((v >> 16) & 255) << 8) | (((v >> 8) & 255) << 16) | ((v & 255) << 24))
        else:
            arr = (ctypes.c_uint32 * len(v))(*v)
            bufs.append(arr); argt.append(ctypes.c_void_p); args.append(ctypes.addressof(arr))
    f.argtypes = argt
    rt = ret.strip()
    f.restype = None if rt == 'void' else ctypes.c_float if rt in ('f32', 'float') else ctypes.c_uint32
    lib.gxcap_reset()
    r = f(*args)
    fifo = [(lib.gxcap_size(i), lib.gxcap_val(i)) for i in range(lib.gxcap_count())]
    bw = [[w for w in arr] for arr in bufs]
    return {'ret': r, 'bufs': bw, 'fifo': fifo, 'state': host_state(), 'ptrs': [ctypes.addressof(b) & 0xffffffff for b in bufs]}


def run_host_nostate(name, ret, specs, vals):
    h = run_host(name, ret, specs, vals)
    h['fifo'] = []
    return h



class GDL(ctypes.Structure):
    _fields_ = [('start', ctypes.c_void_p), ('length', ctypes.c_uint32), ('ptr', ctypes.c_void_p), ('top', ctypes.c_void_p)]


def run_gd(name, ret, specs, vals):
    buf = (ctypes.c_uint8 * 1024)()
    base = ctypes.addressof(buf)
    dl = GDL(base, 1024, base, base + 1024)
    ctypes.c_void_p.in_dll(lib, '__GDCurrentDL').value = ctypes.addressof(dl)
    h = run_host_nostate(name, ret, specs, vals)
    used = (dl.ptr or base) - base
    h['fifo'] = [(1, buf[k]) for k in range(min(max(used, 0), 1024))]
    return h


STATE_VALUES = None


def load_state_values(vals):
    i = 0
    for n, o, total, esz in gxname.FIELDS:
        if n in SKIP_FIELDS: continue
        for k in range(total // esz):
            ctypes.memmove(hostptr + HOFF[n] + k * esz, struct.pack('<I' if esz == 4 else '<H' if esz == 2 else '<B', vals[i]), esz)
            i += 1
    # default callbacks so texture-object functions do not call NULL
    for cb in ('texRegionCallback', 'tlutRegionCallback'):
        fn = ctypes.cast(lib.gxcap_dummy_region, ctypes.c_void_p).value
        ctypes.memmove(hostptr + HOFF[cb], struct.pack('<Q', fn), 8)


def main():
    global STATE_VALUES
    for line in sys.stdin:
        req = json.loads(line)
        if req['op'] == 'state':
            STATE_VALUES = req['vals']; print(json.dumps({'ok': 1})); sys.stdout.flush(); continue
        if not req.get('gd'): load_state_values(req.get('state') or STATE_VALUES)
        specs = [tuple(s) for s in req['specs']]
        if req.get('gd'):
            h = run_gd(req['name'], req['ret'], specs, req['vals'])
            h['pre'] = []; h['state'] = []
            print(json.dumps(h)); sys.stdout.flush(); continue
        pre = host_state()
        h = run_host(req['name'], req['ret'], specs, req['vals'])
        h['pre'] = pre
        h['state'] = host_state()
        print(json.dumps(h)); sys.stdout.flush()


if __name__ == '__main__':
    main()
