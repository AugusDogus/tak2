# usage: flatten.py SRC OUT  -> expand VCLASS(...) and inline #include "x.inc" files next to SRC
import sys, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from stamp import expand
src, out = sys.argv[1], sys.argv[2]
d = os.path.dirname(os.path.abspath(src))
s = open(src).read()
s = re.sub(r'#include "([^"]+\.inc)"\n', lambda m: open(os.path.join(d, m.group(1))).read(), s)
open(out, 'w').write(expand(s))
