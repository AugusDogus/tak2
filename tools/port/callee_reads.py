#!/usr/bin/env python3
# callee_reads.py: build/port/callee_reads.tsv = for every function in the original asm, the argument registers it reads before writing them
# (r3..r10 = bits 0..7, f1..f8 = bits 8..15; linear scan up to its first call, as tools/port/proto_asm.py). The verifier (TAK2_CALLEE_READS)
# compares exactly these registers at every callee call of a host run against the original's, so a native caller that leaves a register the
# callee reads unset (cross-unit prototype mismatch: fn_802AFDE8 passed 5 of fn_802B0510's 8 arguments and still "verified") fails.
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from proto_asm_lib import asm, reads_first, R
n = 0
with open(R + '/build/port/callee_reads.tsv', 'w') as f:
    for fn in sorted(asm):
        m = 0
        for r in reads_first(fn):
            m |= 1 << (int(r[1:]) - 3) if r[0] == 'r' else 1 << (8 + int(r[1:]) - 1)
        f.write('%s %04X\n' % (fn[3:], m)); n += 1
print('callee_reads.tsv: %d functions' % n)
