#!/usr/bin/env python3
# fused_units.py: runtime/fp_contract_fast.txt = generated units whose original asm uses a fused multiply-add (fmadd/fmsub/fnmadd/fnmsub, single or
# double). runtime/CMakeLists.txt compiles those with -ffp-contract=fast so the host fuses like ProDG did; the rest stay -ffp-contract=off.
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from proto_asm_lib import asm as A, R
F = ('fmadds', 'fmsubs', 'fnmadds', 'fnmsubs', 'fmadd', 'fmsub', 'fnmadd', 'fnmsub')
gen = set(m[3:11] for m in os.listdir(R + '/runtime/generated') if m.endswith('_unit.cpp'))
fu = sorted(f[3:] for f, ins in A.items() if f[3:] in gen and any(i[0] in F for i in ins))
open(R + '/runtime/fp_contract_fast.txt', 'w').write(''.join(f + '\n' for f in fu)); print('fused units', len(fu))
