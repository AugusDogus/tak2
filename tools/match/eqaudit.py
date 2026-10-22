# eqaudit.py [FN...]: sanity-check Equivalent units against the original: number of returns
# (blr), and the sequence of called functions (bl targets, by symbol). Mismatches are worth a
# second look; they do not prove a semantic difference (inlined helpers, tail merges).
import sys, os, re, struct, subprocess
R = os.getcwd()
dol = open(R + '/orig/G2FE78/sys/main.dol', 'rb').read()
o = struct.unpack('>18I', dol[0:72]); a = struct.unpack('>18I', dol[72:144]); s = struct.unpack('>18I', dol[144:216])
def va2off(va):
    for i in range(18):
        if s[i] and a[i] <= va < a[i] + s[i]: return o[i] + va - a[i]
size = {}; name = {}
for l in open(R + '/config/G2FE78/symbols.txt'):
    m = re.match(r'(\S+) = \.[A-Za-z0-9.]+:0x([0-9A-Fa-f]+);', l)
    if m:
        ad = int(m.group(2), 16); name[ad] = m.group(1)
        z = re.search(r'size:0x([0-9A-Fa-f]+)', l)
        if z: size[m.group(1)] = int(z.group(1), 16)
ALIAS = {'__builtin_new': 'fn_801BB8D8', '__builtin_vec_new': 'fn_801BB95C', '__builtin_delete': 'fn_801BB9E0', '__builtin_vec_delete': 'fn_801BBA44'}
def orig(fn):
    va = int(fn[3:], 16); off = va2off(va); n = size[fn]
    calls = []; rets = 0
    for i in range(0, n, 4):
        w = struct.unpack('>I', dol[off + i:off + i + 4])[0]
        if w == 0x4E800020: rets += 1
        if (w >> 26) == 18 and (w & 3) == 1:
            d = w & 0x3FFFFFC
            if d & 0x2000000: d -= 0x4000000
            calls.append(name.get(va + i + d, hex(va + i + d)))
    return rets, calls
OD = R + '/build/binutils/powerpc-eabi-objdump'
def ours(fn, src):
    env = dict(os.environ, SN_NGC_PATH=R + '/build/compilers/ProDG/3.9.3')
    obj = R + '/build/match/m/audit_' + fn + '.o'
    p = subprocess.run([R + '/build/tools/wibo', R + '/build/compilers/ProDG/3.9.3/ngccc.exe', '-O2', '-ffast-math', '-I', R + '/include', '-c', src, '-o', obj], capture_output=True, text=True, env=env)
    raw = subprocess.run([OD, '-dr', obj], capture_output=True, text=True).stdout
    cur = False; calls = []; rets = 0
    for line in raw.splitlines():
        m = re.match(r'[0-9a-f]+ <(.+)>:', line)
        if m: cur = m.group(1) == fn; continue
        if not cur: continue
        if re.search(r'\tblr\s*$', line): rets += 1
        m = re.match(r'\s+[0-9a-f]+: R_PPC_REL24\s+(\S+)', line)
        if m:
            t = m.group(1)
            if t.startswith('.text'): continue  # local branches (b) against the section
            calls.append(ALIAS.get(t, t))
    return rets, calls
cfg = open(R + '/configure.py').read()
fns = sys.argv[1:] or re.findall(r'Object\(Equivalent, "game/(fn_[0-9A-F]{8})\.cpp"\)', cfg)
bad = 0
for fn in fns:
    try:
        r0, c0 = orig(fn); r1, c1 = ours(fn, R + '/src/game/' + fn + '.cpp')
    except Exception as e:
        print(fn, 'error', e); continue
    if r0 != r1 or c0 != c1:
        bad += 1
        print(f'{fn}: returns {r0}/{r1}' + ('' if c0 == c1 else f'; calls differ: orig {c0} ours {c1}'))
print(f'{len(fns)} checked, {bad} flagged')
