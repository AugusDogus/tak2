#!/bin/bash
# build.sh PATH/TO/YOUR/Tak2.iso : build the macOS app from your own disc, in one command.
#
#   1. checks the disc is Tak 2: The Staff of Dreams, GameCube USA (G2FE78) and its main.dol has SHA-1 ef623a8c...,
#      writes orig/G2FE78/sys/main.dol and links orig/G2FE78/game.iso to your image (tools/setup/check_disc.py)
#   2. Python venv with ninja + cmake (.venv)
#   3. Aurora (the GX/VI/PAD/CARD layer on WebGPU) at the pinned upstream commit + patches/aurora/*.patch (deps/aurora)
#   4. runtime tables from the DOL (tools/port/export_env.py -> build/port/env)
#   5. the decompiled functions the app runs natively, converted for the host (tools/port/gen_overrides.py -> runtime/generated)
#   6. ahead-of-time translation of every game function to C++ (tools/port/aot.py -> runtime/aot, runtime/aot_full)
#   7. the runtime (cmake target tak2_aot) and the app bundle (tools/port/make_app.sh)
#
# Everything generated from the disc stays in gitignored folders (orig/, build/, deps/, runtime/generated, runtime/aot*).
# Options (environment):  TAK2_APP=PATH (default ~/Applications/Tak 2.app)   TAK2_JOBS=N (default: performance cores)
#                         TAK2_FFMPEG=FILE (an ffmpeg with the Bink decoder to bundle for the movies; default: ffmpeg on the PATH)
#                         TAK2_NO_APP=1 (stop after building build/port/app_stage)
set -euo pipefail
cd "$(dirname "$0")"
R="$PWD"
AURORA_URL=https://github.com/encounter/aurora.git
AURORA_REV=77997d4591df5196bd81e5cc758a430864111988

step() { printf '\n==> %s\n' "$*"; }
die() { printf 'build.sh: %s\n' "$*" >&2; exit 1; }

[ $# -ge 1 ] || die "usage: ./build.sh PATH/TO/Tak2.iso   (your own GameCube USA disc image, G2FE78)"
ISO="$1"

step "checking the machine"
[ "$(uname -s)" = Darwin ] || die "macOS only"
[ "$(uname -m)" = arm64 ] || die "Apple Silicon (arm64) only"
MAJ=$(sw_vers -productVersion | cut -d. -f1); [ "$MAJ" -ge 13 ] || die "macOS 13 or newer needed (found $(sw_vers -productVersion))"
for t in python3 git clang++ swiftc codesign sips iconutil; do command -v $t >/dev/null || die "missing $t (install the Xcode Command Line Tools: xcode-select --install; Python 3.10+ from python.org or Homebrew)"; done
python3 -c 'import sys; sys.exit(sys.version_info < (3, 10))' || die "Python 3.10 or newer needed (found $(python3 --version))"
JOBS="${TAK2_JOBS:-$(sysctl -n hw.perflevel0.physicalcpu 2>/dev/null || sysctl -n hw.ncpu)}"
echo "macOS $(sw_vers -productVersion) arm64, $(python3 --version), $JOBS jobs"

step "1/7 checking your disc"
python3 tools/setup/check_disc.py "$ISO" --out orig/G2FE78

step "2/7 Python tools (.venv: ninja, cmake)"
[ -x .venv/bin/python ] || python3 -m venv .venv
.venv/bin/python -m pip install -q --disable-pip-version-check ninja cmake
export PATH="$R/.venv/bin:$PATH"

step "3/7 Aurora $AURORA_REV + patches/aurora"
A=deps/aurora
if [ ! -d "$A/.git" ]; then mkdir -p deps; git clone -q "$AURORA_URL" "$A"; fi
if [ "$(git -C "$A" rev-parse HEAD)" != "$AURORA_REV" ] || [ ! -f "$A/.tak2_patched" ]; then
  git -C "$A" fetch -q origin "$AURORA_REV" 2>/dev/null || true
  git -C "$A" checkout -q -f "$AURORA_REV"; git -C "$A" clean -qfd
  for p in patches/aurora/*.patch; do git -C "$A" apply "$R/$p"; done
  touch "$A/.tak2_patched"
fi

step "4/7 runtime tables (build/port/env)"
python3 tools/port/export_env.py build/port/env

step "5/7 native functions for the host (runtime/generated)"
mkdir -p build/port
sed 's/^/fn_/' runtime/overrides_app.txt > build/port/app_units.txt
# hybrid_scan: source transform (xform), type repairs (autofix) and host-safety checks per unit -> build/port/hybrid_scan.tsv
SCAN_JOBS="$JOBS" python3 tools/port/hybrid_scan.py --list build/port/app_units.txt
echo "$(grep -vc $'\tok\t' build/port/hybrid_scan.tsv || true) functions not convertible here (they run translated instead; see build/port/hybrid_scan.tsv)"
python3 tools/port/gen_overrides.py --list build/port/hybrid_scan.tsv > build/port/gen_overrides.log 2>&1 || { tail -20 build/port/gen_overrides.log; die "gen_overrides failed"; }
tail -1 build/port/gen_overrides.log

step "6/7 ahead-of-time translation (runtime/aot, runtime/aot_full)"
python3 tools/port/aot.py docs/port/aot_list.txt --out runtime/aot --per-file 6 > build/port/aot.log
cut -d' ' -f1 build/port/env/funcs.tsv > build/port/aot_all.txt
python3 tools/port/aot.py build/port/aot_all.txt --out runtime/aot_full --per-file 8 --max-size 0x10000 >> build/port/aot.log

step "7/7 runtime and app (cmake target tak2_aot; this is the long step)"
cmake -S runtime -B build/port/rt -G Ninja -DCMAKE_BUILD_TYPE=Release -DTAK2_AURORA=ON -DAURORA_DIR="$R/$A" > build/port/cmake.log 2>&1 || { tail -30 build/port/cmake.log; die "cmake configure failed"; }
echo "compiling (progress: tail -f build/port/build.log)"
if ! cmake --build build/port/rt --target tak2_aot -j "$JOBS" > build/port/build.log 2>&1 || [ ! -x build/port/rt/tak2_aot_new ]; then
  grep -E "error|FAILED" -A3 build/port/build.log | head -40; die "runtime build failed (build/port/build.log)"
fi

ST=build/port/app_stage; rm -rf "$ST"; mkdir -p "$ST/runtime"
cp build/port/rt/tak2_aot_new "$ST/tak2"; cp -R build/port/env "$ST/env"; cp runtime/overrides_app.txt "$ST/runtime/overrides_enabled.txt"
FF="${TAK2_FFMPEG:-$(command -v ffmpeg || true)}"
if [ -n "$FF" ] && "$FF" -hide_banner -decoders 2>/dev/null > build/port/ffmpeg_decoders.txt; grep -q binkvideo build/port/ffmpeg_decoders.txt 2>/dev/null; then cp "$FF" "$ST/ffmpeg"; echo "movies: bundling $FF"
else echo "movies: no ffmpeg with the Bink decoder found (brew install ffmpeg, or TAK2_FFMPEG=FILE); the game skips its FMVs"; fi
[ -n "${TAK2_NO_APP:-}" ] && { echo "built $ST (TAK2_NO_APP set: no app)"; exit 0; }
tools/port/make_app.sh "$ST" --overrides
echo "done. Start it from Finder or: open \"${TAK2_APP:-$HOME/Applications/Tak 2.app}\""
