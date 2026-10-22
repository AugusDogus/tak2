#!/usr/bin/env python3
"""vslotaudit.py [FN...]: static audit of Equivalent units (default: all in configure.py) - the vtable entries a unit calls must be the ones the
original calls. g++ 2.95 virtual calls load the `this` delta with `lha rX, OFF(rVT)` (slot = (OFF - 8) / 8), so the SET of lha displacements in
the original asm and in our compiled object (build/G2FE78/src/game/FN.o) must be equal. A wrong VSn()/filler count shows up here even when
ppcdiff never reaches the call (fn_8020973C: slot 58 written for slot 50, on a path with 0 coverage).
Also prints (as a weaker hint) compare constants that appear on one side only with --cmp."""
import re, sys, os, subprocess, glob, collections
OBJDUMP = 'build/binutils/powerpc-eabi-objdump'
def orig(fn):
    p = 'build/G2FE78/asm/game/%s.s' % fn
    if not os.path.exists(p): return None
    t = open(p).read()
    return t
def ours(fn):
    p = 'build/G2FE78/src/game/%s.o' % fn
    if not os.path.exists(p): return None
    return subprocess.run([OBJDUMP, '-d', p], capture_output=True, text=True).stdout
def lha(t, o):
    if o: return collections.Counter(int(x, 0) for x in re.findall(r'\blha r\d+, (-?0x[0-9A-Fa-f]+|-?\d+)\(r\d+\)', t))
    return collections.Counter(int(x) for x in re.findall(r'\blha\s+r\d+,(-?\d+)\(r\d+\)', t))
def cmps(t, o):
    if o: return set(int(x, 0) for x in re.findall(r'\bcmpl?wi (?:cr\d, )?r\d+, (-?0x[0-9A-Fa-f]+|-?\d+)', t))
    return set(int(x) for x in re.findall(r'\bcmpl?wi\s+(?:cr\d,)?r\d+,(-?\d+)', t))
if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if a.startswith('fn_')]
    fns = args or re.findall(r'Object\((?:Equivalent|NonMatching), "game/(fn_[0-9A-F]{8})\.cpp"\)', open('configure.py').read())
    for fn in fns:
        a, b = orig(fn), ours(fn)
        if a is None or b is None: continue
        la, lb = lha(a, True), lha(b, False)
        if set(la) != set(lb):
            print('%s VSLOT orig-only %s ours-only %s' % (fn, sorted('0x%x(slot %d)' % (x, (x - 8) // 8) for x in set(la) - set(lb)), sorted('0x%x(slot %d)' % (x, (x - 8) // 8) for x in set(lb) - set(la))))
        elif '--count' in sys.argv and la != lb:
            print('%s VCOUNT %s' % (fn, sorted((hex(k), la[k], lb[k]) for k in la if la[k] != lb[k])))
        if '--cmp' in sys.argv:
            ca, cb = cmps(a, True), cmps(b, False)
            if ca != cb: print('%s CMP orig-only %s ours-only %s' % (fn, sorted(ca - cb), sorted(cb - ca)))
