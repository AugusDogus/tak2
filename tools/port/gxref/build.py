# build.py - compile the 2004 SDK's GX, GD and MTX sources for the HOST as a reference library (build/port/gxref/libgxref.dylib).
# The FIFO write macros are redirected into a capture buffer (gxcap_*), undefined OS calls get zero stubs. The library is the
# reference side of the differential naming of this DOL's unnamed SDK functions (tools/port/gxident.py).
# usage: python3 tools/port/gxref/build.py
import os, re, shutil, subprocess, sys, glob

R = os.getcwd()
SDK = R + '/deps/dolsdk2004'
B = R + '/build/port/gxref'
shutil.rmtree(B + '/src', ignore_errors=True); shutil.rmtree(B + '/include', ignore_errors=True)
os.makedirs(B + '/src'); os.makedirs(B + '/obj', exist_ok=True)
shutil.copytree(SDK + '/include', B + '/include')
for d in ('gx', 'gd', 'mtx'):
    shutil.copytree(SDK + '/src/' + d, B + '/src/' + d)

pat = re.compile(r'GXWGFifo\.(\w+)\s*=\s*([^;\n]+?)\s*(;|\n)')


def patch(path):
    t = open(path).read()
    o = t

    def rep(m):
        ty = m.group(1)
        if ty == 'T': return 'gxcap_##T(%s)%s' % (m.group(2), m.group(3))
        return 'gxcap_%s(%s)%s' % (ty, m.group(2), m.group(3))
    t = pat.sub(rep, t)
    if t != o: open(path, 'w').write(t)
    return t != o


# the SDK types u32/s32 as `long`, which is 64 bits on this host: every struct and array layout (GXData, texture objects) would differ
tp = B + '/include/dolphin/types.h'
tt0 = open(tp).read().replace('typedef signed   long          s32;', 'typedef signed   int           s32;').replace('typedef unsigned long          u32;', 'typedef unsigned int           u32;')
open(tp, 'w').write(tt0)
for hp in glob.glob(B + '/include/**/*.h', recursive=True):
    th = open(hp).read()
    th2 = re.sub(r'(?m)^(extern\s+)?inline\b', 'static inline', th)
    if th2 != th: open(hp, 'w').write(th2)
n = 0
for p in glob.glob(B + '/src/**/*.[ch]', recursive=True) + glob.glob(B + '/include/**/*.h', recursive=True):
    n += patch(p)
def replace_func(path, name, newtext):
    t = open(path).read()
    m = re.search(r'^[^\n;{}]*\b' + name + r'\s*\([^)]*\)\s*\{', t, re.M)
    assert m, name
    i = m.end(); depth = 1
    while depth:
        c = t[i]
        depth += (c == '{') - (c == '}')
        i += 1
    start = t.rfind('\n', 0, m.start()) + 1
    open(path, 'w').write(t[:start] + newtext + t[i:])


# pointer-sized struct members would change the layout of GXTexObj and friends on a 64-bit host: keep them 32 bits
tt = open(B + '/src/gx/GXTexture.c').read().replace('void* userData;', 'u32 userData;').replace('t->userData = user_data;', 't->userData = (u32)(uintptr_t)user_data;').replace('return t->userData;', 'return (void*)(uintptr_t)t->userData;')
open(B + '/src/gx/GXTexture.c', 'w').write(tt)
GT = B + '/src/gx/GXTransform.c'
replace_func(GT, 'WriteProjPS', 'static void WriteProjPS(const f32 proj[6], volatile void* dest) { for (int i = 0; i < 6; i++) gxcap_f32(proj[i]); }')
replace_func(GT, 'Copy6Floats', 'static void Copy6Floats(const f32 src[6], volatile f32* dest) { for (int i = 0; i < 6; i++) dest[i] = src[i]; }')
replace_func(GT, 'WriteMTXPS4x3', 'static void WriteMTXPS4x3(const f32 mtx[3][4], volatile f32* dest) { const f32* m = &mtx[0][0]; for (int i = 0; i < 12; i++) gxcap_f32(m[i]); }')
replace_func(GT, 'WriteMTXPS3x3from3x4', 'static void WriteMTXPS3x3from3x4(f32 mtx[3][4], volatile f32* dest) { for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) gxcap_f32(mtx[r][c]); }')
replace_func(GT, 'WriteMTXPS3x3', 'static void WriteMTXPS3x3(f32 mtx[3][3], volatile f32* dest) { const f32* m = &mtx[0][0]; for (int i = 0; i < 9; i++) gxcap_f32(m[i]); }')
replace_func(GT, 'WriteMTXPS4x2', 'static void WriteMTXPS4x2(const f32 mtx[2][4], volatile f32* dest) { const f32* m = &mtx[0][0]; for (int i = 0; i < 8; i++) gxcap_f32(m[i]); }')
t = open(GT).read()
t = t.replace('(volatile void*)GXFIFO_ADDR', '0').replace('&GXWGFifo.f32', '0')
open(GT, 'w').write(t)
replace_func(B + '/src/gx/GXInit.c', 'IsWriteGatherBufferEmpty', 'BOOL IsWriteGatherBufferEmpty(void) { return 1; }')
def strip_asm(path):
    """Replace the body of every top-level function that contains MW inline asm by an empty body."""
    t = open(path).read()
    out = []; i = 0; n = len(t); depth = 0; last = 0
    while i < n:
        c = t[i]
        if c == '{' and depth == 0:
            j = i + 1; d = 1
            while d and j < n:
                d += (t[j] == '{') - (t[j] == '}')
                j += 1
            hdr_start = t.rfind('\n\n', 0, i) if t.rfind('\n\n', 0, i) > last else last
            head = t[max(hdr_start, last):i]
            body = t[i:j]
            if re.search(r'\basm\b', head + body) and not head.lstrip().startswith(('typedef', 'struct', 'enum', 'union')):
                out.append(t[last:i]); out.append('{ }'); last = j
            i = j
            continue
        i += 1
    out.append(t[last:])
    open(path, 'w').write(''.join(out))


for pth in glob.glob(B + '/src/mtx/*.c') + glob.glob(B + '/src/gd/*.c') + [B + '/src/gx/GXLight.c']:
    strip_asm(pth)
left = subprocess.run('grep -rn "GXWGFifo" %s/src %s/include | grep -v "define GXWGFifo" | head' % (B, B), shell=True, capture_output=True, text=True).stdout
print('patched files', n, 'remaining GXWGFifo uses:\n' + left)

open(B + '/prelude.h', 'w').write('''#include <stdint.h>
#include <string.h>
#include <stdarg.h>
static inline unsigned __rlwimi(unsigned a, unsigned b, int sh, int mb, int me) { unsigned r = sh ? ((b << sh) | (b >> (32 - sh))) : b; unsigned m; if (mb <= me) m = ((~0u) >> mb) & ((~0u) << (31 - me)); else m = ((~0u) >> mb) | ((~0u) << (31 - me)); return (r & m) | (a & ~m); }
static inline double __frsqrte(double x) { return 1.0 / __builtin_sqrt(x); }\nstatic inline float __fabsf(float x) { return __builtin_fabsf(x); }\nstatic inline double __fabs(double x) { return __builtin_fabs(x); }\nstatic inline int __abs(int x) { return x < 0 ? -x : x; }\nstatic inline double __fres(double x) { return 1.0 / x; }\nstatic inline int __cntlzw(unsigned x) { return x ? __builtin_clz(x) : 32; }
void gxcap_u8(unsigned char); void gxcap_s8(signed char); void gxcap_u16(unsigned short); void gxcap_s16(short);
void gxcap_u32(unsigned); void gxcap_s32(int); void gxcap_f32(float);
''')
open(B + '/gxcap.c', 'w').write('''#include <string.h>
typedef struct { int size; unsigned val; } Ev;
static Ev ev[100000]; static int nev;
static char dummy_region[64];
void* gxcap_dummy_region(void* a, int b) { return dummy_region; }
void gxcap_reset(void) { nev = 0; }
int gxcap_count(void) { return nev; }
unsigned gxcap_val(int i) { return ev[i].val; }
int gxcap_size(int i) { return ev[i].size; }
static void put(int s, unsigned v) { if (nev < 100000) { ev[nev].size = s; ev[nev].val = v; nev++; } }
void gxcap_u8(unsigned char v) { put(1, v); } void gxcap_s8(signed char v) { put(1, (unsigned char)v); }
void gxcap_u16(unsigned short v) { put(2, v); } void gxcap_s16(short v) { put(2, (unsigned short)v); }
void gxcap_u32(unsigned v) { put(4, v); } void gxcap_s32(int v) { put(4, (unsigned)v); }
void gxcap_f32(float f) { unsigned v; memcpy(&v, &f, 4); put(4, v); }
''')
cflags = ['-O1', '-fPIC', '-fms-extensions', '-fdeclspec', '-include', B + '/prelude.h', '-I', B + '/include', '-I', B + '/src/gx', '-I', B + '/src/gd', '-DNDEBUG', '-Dasm=', '-w', '-ffp-contract=off', '-fno-strict-aliasing', '-std=gnu99']
objs = []
fails = []
SKIP = ('GXDraw', 'GXSave', 'GXStubs', 'GXVerifRAS', 'GXVerifXF', 'GXVerify', 'GXVert')
for src in sorted(glob.glob(B + '/src/*/*.c')) + [B + '/gxcap.c']:
    if os.path.basename(src)[:-2] in SKIP: continue
    o = B + '/obj/' + os.path.basename(src)[:-2] + '.o'
    r = subprocess.run(['clang', '-c', src, '-o', o] + cflags, capture_output=True, text=True)
    if r.returncode:
        fails.append((os.path.basename(src), r.stderr.count('error'), r.stderr.split('error:')[1][:200] if 'error:' in r.stderr else ''))
    else:
        objs.append(o)
print('compiled', len(objs), 'failed', fails)
# zero stubs for unresolved externals
nm = subprocess.run(['nm', '-u'] + objs, capture_output=True, text=True).stdout.split()
defined = set(subprocess.run(['nm', '-g', '--defined-only'] + objs, capture_output=True, text=True).stdout.split())
und = sorted(set(x[1:] for x in nm if x.startswith('_') and x not in defined and not x.startswith('__dso') and x != '__mh_execute_header'))
libc = set(subprocess.run('nm -g /usr/lib/libSystem.B.dylib 2>/dev/null | head -0', shell=True, capture_output=True, text=True).stdout.split())
print('undefined', len(und))
open(B + '/undef.txt', 'w').write('\n'.join(und))
import ctypes
_libc = ctypes.CDLL(None)
skip = {n for n in und if hasattr(_libc, n)}
data = set()
for _ in range(20):
    open(B + '/stubs.c', 'w').write(''.join(('char %s[256];\n' if n in data else 'int %s() { return 0; }\n') % n for n in und if n not in skip))
    r = subprocess.run(['clang', '-dynamiclib', '-Wl,-undefined,dynamic_lookup', '-o', B + '/libgxref.dylib', B + '/stubs.c'] + objs, capture_output=True, text=True)
    if r.returncode: print('link failed', r.stderr[:800]); break
    t = subprocess.run(['python3', '-c', 'import ctypes,sys; ctypes.CDLL(sys.argv[1])', B + '/libgxref.dylib'], capture_output=True, text=True)
    m = re.search(r"symbol not found in flat namespace '_(\w+)'", t.stderr)
    if not m: print('link ok, load', 'ok' if t.returncode == 0 else t.stderr[-300:]); break
    data.add(m.group(1))
print('data stubs', sorted(data))
ex = subprocess.run(['nm', '-g', '--defined-only', B + '/libgxref.dylib'], capture_output=True, text=True).stdout.split()
open(B + '/exports.txt', 'w').write('\n'.join(x[1:] for x in ex if x.startswith('_') and len(x) > 1 and not x.startswith('__')))
