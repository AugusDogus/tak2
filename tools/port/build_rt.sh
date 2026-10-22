#!/bin/sh
# build_rt.sh: build the runtime into build/port/rt/tak2_new and install it as build/port/rt/tak2 ONLY when no tak2 process is running
# (an in-place relink kills a running macOS session: the code signature of the file changes under it). The install is an atomic rename, so a
# session started earlier keeps its own copy of the old file. If a tak2 is running, the new build waits as tak2_new; run this script again later (or `build_rt.sh --install`).
cd "$(dirname "$0")/../.."
export PATH="$PWD/.venv/bin:$PATH"
if [ "$1" != "--install" ]; then
  cmake -S runtime -B build/port/rt >/dev/null 2>&1
  (cd build/port/rt && ninja tak2 > ../build_rt.log 2>&1) || { grep -E "error|FAILED" -A3 build/port/build_rt.log | head -30; echo "BUILD FAILED (nothing installed)"; exit 1; }
fi
[ -f build/port/rt/tak2_new ] || { echo "no tak2_new"; exit 1; }
if pgrep -x tak2 >/dev/null; then echo "tak2 is running: NOT installing (new build waits as build/port/rt/tak2_new)"; exit 0; fi
cp -f build/port/rt/tak2_new build/port/rt/tak2.tmp && mv -f build/port/rt/tak2.tmp build/port/rt/tak2 && echo "installed build/port/rt/tak2"
