# tracediff.py - compare the call traces of the Python reference (boot_trace.py --all) and the C++ runtime (trace --calls).
# usage: tracediff.py py_calls.tsv cpp_calls.tsv  -> first divergence (step, target, caller, kind) or "identical"
import sys
def load_py(p):
    out = []
    for l in open(p):
        c = l.rstrip('\n').split('\t'); out.append((int(c[0]), c[1], c[3], c[4]))
    return out
def load_cpp(p):
    out = []
    for l in open(p):
        c = l.rstrip('\n').split('\t'); out.append((int(c[0]), c[1], c[2], c[3]))
    return out
a, b = load_py(sys.argv[1]), load_cpp(sys.argv[2])
n = min(len(a), len(b))
for i in range(n):
    if a[i] != b[i]:
        print('diverge at call #%d:\n  python %s\n  c++    %s' % (i, a[i], b[i]))
        for k in range(max(0, i - 3), min(n, i + 3)): print('   ', k, a[k], b[k])
        sys.exit(1)
print('identical over %d calls (python %d, c++ %d)' % (n, len(a), len(b)))
