#!/usr/bin/env python3
"""usage: voidint.py FN  -> score src/game/FN.cpp as is and with every `void fn_XXXXXXXX(...);` prototype turned into `int` (the return type changes how
g++ 2.95 schedules the argument setup of the call: fn_80093D68 / fn_8002F9E4 went from 83.4% to 100%). Prints 'FN base -> variant'."""
import re, subprocess, sys, os
fn = sys.argv[1]
MODE = os.environ.get('VI_MODE', 'v2i')   # v2i: void -> int ; i2v: int -> void ; p2i: char*/void* returns -> int
src = f'src/game/{fn}.cpp'
txt = open(src).read()
def score(path):
    env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math', OBJTAG='vi')
    o = subprocess.run(['python3', 'tools/match/score.py', path, fn, '-q'], capture_output=True, text=True, env=env).stdout
    m = re.search(r'(\d+\.\d)%', o)
    return float(m.group(1)) if m else -1.0
ARGS = r'\(((?:[^()]|\([^()]*\))*)\)'
frm, to = {'v2i': ('void', 'int'), 'i2v': ('int', 'void')}[MODE]
new, n = re.subn(r'(?m)^(\s*)%s(\s+\**\s*fn_[0-9A-Fa-f]{8}\s*%s\s*;)' % (frm, ARGS), r'\1%s\2' % to, txt)
if n == 0:
    print(fn, 'no void prototypes'); sys.exit(0)
b = score(src)
tmp = f'build/match/vi_{fn}.cpp'
open(tmp, 'w').write(new)
v = score(tmp)
print(fn, b, '->', v, ('IMPROVED' if v > b else ''), n)
if v > b and len(sys.argv) > 2: open(f'build/match/vi_best_{fn}.cpp' if MODE == 'v2i' else f'build/match/vi_best_{MODE}_{fn}.cpp', 'w').write(new)
