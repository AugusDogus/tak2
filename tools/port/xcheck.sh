#!/bin/sh
# xcheck.sh [TARGET...]: cross-compile (no link) the platform-independent runtime sources with zig's bundled clang/libc for other OSes. Needs: .venv/bin/pip install ziglang.
# Default targets: x86_64-linux-gnu x86_64-windows-gnu. Prints FAIL lines only. (The Aurora shell and CMake need a real SDK per platform.)
cd "$(dirname "$0")/../.."
T="${@:-x86_64-linux-gnu x86_64-windows-gnu}"
mkdir -p build/port/xc
for t in $T; do
  for f in runtime/src/boot.cpp runtime/src/guest_mem.cpp runtime/src/ppc.cpp runtime/src/dol.cpp runtime/src/disc.cpp runtime/src/os_hle.cpp runtime/src/gx_fifo.cpp runtime/src/ax_dsp.cpp runtime/src/platform_crash.cpp runtime/src/gm_glue.cpp runtime/src/gx_tex.cpp runtime/src/card_hle.cpp $(ls runtime/generated/*.cpp | head -20) $(ls runtime/aot/*.cpp | head -5); do
    .venv/bin/python -m ziglang c++ -target $t -std=c++17 -w -O0 -c -Iruntime/src -Itools/port/gmtest -Iinclude -DTAK2_HOST=1 -DTAK2_HOST_OVERRIDES=1 -DTAK2_AOT=1 $f -o /dev/null 2>build/port/xc/e.err || echo "FAIL $t $f: $(grep -m1 error build/port/xc/e.err | cut -c1-200)"
  done
done
