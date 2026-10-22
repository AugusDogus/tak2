#!/usr/bin/env python3
"""symaudit.py [FN...]: static audit of Equivalent units - the symbols a unit references (call targets and data labels) must be the ones the
original function references. Compares the SET of fn_/lbl_/named symbols in the original asm with the relocations of our object
(build/G2FE78/src/game/FN.o). Reports symbols on one side only. Known benign differences are filtered: memset/memcpy from struct
initialisers, operator new/delete aliases, the unit's own literal pool (.rodata/.sdata2 section relocations), self references."""
import re, sys, os, subprocess
OBJDUMP = 'build/binutils/powerpc-eabi-objdump'
ALIAS = {'__builtin_new': 'fn_801BB8D8', '__builtin_vec_new': 'fn_801BB95C', '__builtin_delete': 'fn_801BB9E0', '__builtin_vec_delete': 'fn_801BBA44'}
BENIGN = {'memset', 'memcpy', 'memmove'}
def orig(fn):
    p = 'build/G2FE78/asm/game/%s.s' % fn
    if not os.path.exists(p): return None
    t = open(p).read()
    s = set(re.findall(r'\b(fn_[0-9A-F]{8}|lbl_[0-9A-F]{8}|[A-Za-z_]\w*)(?=@|\b)', ' '.join(re.findall(r'\*/\s+\S+\s+(.*)', t))))
    return set(x for x in s if x.startswith(('fn_', 'lbl_')) or re.search(r'\bbl %s\b' % re.escape(x), t))
def ours(fn):
    p = 'build/G2FE78/src/game/%s.o' % fn
    if not os.path.exists(p): return None
    o = subprocess.run([OBJDUMP, '-r', '-j', '.text', p], capture_output=True, text=True).stdout
    s = set()
    for m in re.finditer(r'R_PPC_\w+\s+(\S+)', o):
        n = re.sub(r'[+-]0x[0-9a-f]+$', '', m.group(1))
        s.add(ALIAS.get(n, n))
    return s
if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if a.startswith('fn_')]
    fns = args or re.findall(r'Object\((?:Equivalent|NonMatching), "game/(fn_[0-9A-F]{8})\.cpp"\)', open('configure.py').read())
    for fn in fns:
        a, b = orig(fn), ours(fn)
        if a is None or b is None: continue
        a = set(x for x in a if x != fn and x not in BENIGN); b = set(x for x in b if x != fn and x not in BENIGN and not x.startswith('.'))
        oo = sorted(a - b); uo = sorted(b - a)
        # labels inside one data object: dtk names the object start, our source may name a member address; compare call targets strictly, data loosely
        oc = [x for x in oo if x.startswith('fn_') or not x.startswith('lbl_')]; uc = [x for x in uo if x.startswith('fn_') or not x.startswith('lbl_')]
        od = [x for x in oo if x.startswith('lbl_')]; ud = [x for x in uo if x.startswith('lbl_')]
        if oc or uc: print('%s CALLS orig-only %s ours-only %s' % (fn, oc, uc))
        if od or ud: print('%s DATA orig-only %s ours-only %s' % (fn, od, ud))
