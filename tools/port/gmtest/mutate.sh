#!/bin/bash
# mutate.sh: check the gmtest harness can fail. Each mutant must be reported as failing (or crash).
cd "$(dirname "$0")/../../.."
M=build/port/mut2; mkdir -p $M; cp tools/port/gmtest/gm.h $M/gm.h
FLAGS=(-std=c++17 -O2 -fno-strict-aliasing -ffp-contract=off -Wno-everything -I tools/port/gmtest -include stdarg.h)
run() { # fn  sed-expr  label
  d=build/port/gm/$1
  sed "$2" $d/unit.cpp > $M/u.cpp
  if cmp -s $M/u.cpp $d/unit.cpp; then echo "$3: MUTATION DID NOT APPLY"; return; fi
  clang++ "${FLAGS[@]}" -o $M/t tools/port/gmtest/main.cpp $M/u.cpp $d/stubs.cpp $d/invoke.cpp 2>&1 | head -3
  out=$($M/t orig/G2FE78/sys/main.dol $d/trials.txt 2>&1 | tail -1); rc=$?
  echo "$3: ${out:-crashed}"
}
run fn_801B9AC8 's/l->count + 1/l->count + 2/' "count+2 (801B9AC8)"
run fn_8003C968 's/case 4: r = fn_8003C950(p, dt)/case 4: r = fn_8003C944(p, dt)/' "wrong callee in case 4 (8003C968)"
run fn_801C33E8 's/4, \/\*slot\*\/ 1/4, 0/' "vtable slot 0 instead of 1 (801C33E8)"
run fn_8003C8D8 's/-= dt/+= dt/' "+= dt (8003C8D8)"
run fn_8000FBA0 's/d\[7\] = s\[7\]/d[7] = s[6]/' "matrix element (8000FBA0)"
run fn_80052DA4 's/0x76c/0x76d/' "constant (80052DA4)"
run fn_80070FA0 's/0xc, 18/0xc, 19/' "vtable slot 19 instead of 18 (80070FA0)"
run fn_801BF868 's/F(void\*, s, 0x14), 0/F(void*, s, 0x14), 1/' "arg to callee (801BF868)"
