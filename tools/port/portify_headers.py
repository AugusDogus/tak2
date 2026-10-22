#!/usr/bin/env python3
# portify_headers.py HEADER...: make a matching-build header usable by the host build: every `extern T lbl_XXXXXXXX...;` line is wrapped as
#   #ifndef TAK2_HOST / <the line> / #else / #define lbl_X (typed view of guest memory) / #endif
# with exactly the conversion tools/port/gmtest/xform.py applies to a unit's own extern declarations (conv_global). The matching build sees the
# original lines; the host build sees macros, so inline code in the header that names the globals works in both.
import sys, os, re
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
# xform.py runs main() at import time: load its helpers (everything above `def main`) into a namespace instead
sys.path.insert(0, R + '/tools/port/gmtest')
_src = open(R + '/tools/port/gmtest/xform.py').read()
xform = type(sys)('xform_helpers'); exec(compile(_src[:_src.index('\ndef main():')], 'xform.py', 'exec'), xform.__dict__)
for p in sys.argv[1:]:
    lines = open(p).read().split('\n'); out = []; n = 0; k = 0
    while k < len(lines):
        l = lines[k]
        if k + 1 < len(lines) and lines[k + 1].strip() == '#else' and out and out[-1].strip() == '#ifndef TAK2_HOST': out.append(l); k += 1; continue
        if re.match(r'^\s*extern\b', l) and 'lbl_' in l and not l.rstrip().endswith('{') and (k == 0 or lines[k - 1].strip() != '#ifndef TAK2_HOST'):
            defs = [d for x in xform.expand_multi(l) for d in [xform.conv_global(x)] if d]
            if defs:
                out += ['#ifndef TAK2_HOST', l, '#else'] + defs + ['#endif']; n += 1; k += 1; continue
        out.append(l); k += 1
    if n: open(p, 'w').write('\n'.join(out)); print(p, n, 'extern lines wrapped')
    else: print(p, 'nothing to do')
