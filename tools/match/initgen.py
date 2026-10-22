# initgen.py FN [PPC_ARGS]: generate C++ assignments reproducing the final memory writes of a
# static-initialiser-style function (constant tables stored into globals). Runs the original
# under ppcdiff (PPCWRITES=1) against a dummy unit, maps each written word to its symbol in
# symbols.txt and each float value to one of the function's own .rodata constants with the same
# bits (so -0.0 and odd roundings stay exact). Prints the extern declarations and the stores in
# address order; calls and ordering relative to calls are left to the caller.
import sys, os, re, subprocess, struct
fn = sys.argv[1]
args = sys.argv[2] if len(sys.argv) > 2 else ''
R = os.getcwd()
dummy = R + '/build/match/initgen_dummy.cpp'
open(dummy, 'w').write('extern "C" void %s(int a, int b) {}\n' % fn)
env = dict(os.environ, PPCWRITES='1', PPC_ARGS=args)
out = subprocess.run(['python3', 'tools/match/ppcdiff.py', fn, dummy, '--trials', '1'], capture_output=True, text=True, env=env).stdout
writes = [(int(a, 16), int(n), int(v, 16)) for a, n, v in re.findall(r'^W ([0-9a-f]+) (\d) ([0-9a-f]+)', out, re.M)]
syms = []
for l in open('config/G2FE78/symbols.txt'):
    m = re.match(r'(\S+) = \.(\w+):0x([0-9A-F]+);.*?size:0x([0-9A-F]+)', l)
    if m: syms.append((int(m.group(3), 16), int(m.group(4), 16), m.group(1), m.group(2)))
def sym_of(a):
    for s, n, name, sec in syms:
        if s <= a < s + n: return name, a - s
    return None, 0
# the function's float constants
asm = subprocess.run(['python3', 'tools/match/fn.py', fn[3:]], capture_output=True, text=True).stdout
consts = {}
for lab in sorted(set(re.findall(r'lfs f\d+, (lbl_[0-9A-F]+)@l', asm))):
    v = subprocess.run(['python3', 'tools/match/fconst.py', lab[4:]], capture_output=True, text=True).stdout
    m = re.search(r'\(0x([0-9a-f]+)\)', v)
    if m: consts.setdefault(int(m.group(1), 16), lab)
used_syms, used_consts, lines = [], set(), []
for a, n, v in writes:
    name, off = sym_of(a)
    if not name: lines.append('    // unmapped write %08x' % a); continue
    if name not in used_syms: used_syms.append(name)
    if n == 4 and v in consts:
        used_consts.add(consts[v])
        lines.append('    F(float, %s, 0x%x) = %s[0];' % (name, off, consts[v]))
    else:
        t = {4: 'int', 2: 'short', 1: 'char'}[n]
        lines.append('    F(%s, %s, 0x%x) = 0x%x;' % (t, name, off, v))
print('#define F(T, p, off) (*(T*)((char*)(p) + (off)))')
print('extern "C" {')
for c in sorted(used_consts):
    fv = struct.unpack('>f', struct.pack('>I', [k for k, x in consts.items() if x == c][0]))[0]
    print('extern const float %s[];%s// %r' % (c, ' ' * max(1, 24 - len(c)), fv))
for s in used_syms: print('extern char %s[];' % s)
print('}')
print('\n'.join(lines))
