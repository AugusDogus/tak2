#!/usr/bin/env python3
# passthru.py FN [REGS]: which argument registers FN reads INCLUDING those it passes untouched to the callee of its first call (transitively,
# following direct `bl` targets): a register the original leaves as junk at a call can be read several levels down (fn_8023BFA4 ->
# fn_8023AF58 -> virtual -> ... leaves r6-r10 from its own computations). Prints the chain to each reader.
import sys, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from proto_asm_lib import asm, writes
ARGS = ['r%d' % i for i in range(3, 11)] + ['f%d' % i for i in range(1, 9)]
memo = {}
def reads(fn, depth=0):
    """{reg: chain} for registers fn reads before writing them, through the first direct call"""
    if fn in memo: return memo[fn]
    memo[fn] = {}
    if depth > 12 or fn not in asm: return {}
    written = set(); out = {}
    for op, a in asm[fn]:
        regs = re.findall(r'\b([rf]\d+)\b', a); w = writes(op, a)
        srcs = regs if (op.startswith('st') or op.startswith('cmp') or op.startswith('fcmp')) else (regs[1:] if regs and regs[0] in w else regs)
        for r in srcs:
            if r in ARGS and r not in written and r not in out: out[r] = [fn]
        written |= w
        if op == 'bl':
            t = a.split()[0]
            for r, ch in reads(t, depth + 1).items():
                if r not in written and r not in out: out[r] = [fn] + ch
            break
        if op in ('blrl', 'bctrl', 'blr', 'bctr'): break
    memo[fn] = out; return out
if __name__ == '__main__':
    fn = sys.argv[1] if sys.argv[1].startswith('fn_') else 'fn_' + sys.argv[1]
    want = sys.argv[2].split(',') if len(sys.argv) > 2 else ARGS
    for r, ch in sorted(reads(fn).items()):
        if r in want: print('%-4s %s' % (r, ' -> '.join(ch)))
