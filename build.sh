#!/bin/bash
# build.sh PATH/TO/YOUR/Tak2.iso : build the app for this computer (macOS or Linux) from your own disc, in one command.
#   ./build.sh PATH/TO/Tak2.iso             macOS: ~/Applications/Tak 2.app    Linux: build/port/linux/tak2
#   ./build.sh PATH/TO/Tak2.iso --install   Linux: also copy the app to ~/.local (without the disc image: install what is already built)
#
#   1. checks the disc is Tak 2: The Staff of Dreams, GameCube USA (G2FE78) and its main.dol has SHA-1 ef623a8c...,
#      writes orig/G2FE78/sys/main.dol and links orig/G2FE78/game.iso to your image (tools/setup/check_disc.py)
#   2. Python venv with ninja + cmake (.venv)
#   3. Aurora (the GX/VI/PAD/CARD layer on WebGPU) at the pinned upstream commit + patches/aurora/*.patch (deps/aurora)
#   4. runtime tables from the DOL (tools/port/export_env.py -> build/port/env)
#   5. ahead-of-time translation of every game function to C++ (tools/port/aot.py -> runtime/aot, runtime/aot_full)
#   6. the runtime (cmake target tak2_aot) and the app (macOS: tools/port/make_app.sh, Linux: tools/port/linux)
# The app runs the translated code of the disc alone: it does not depend on the decompiled sources in src/.
#
# Everything generated from the disc stays in gitignored folders (orig/, build/, deps/, runtime/aot*).
# Options (environment):  TAK2_JOBS=N (parallel compiles)
#   macOS:  TAK2_APP=PATH (default ~/Applications/Tak 2.app)   TAK2_NO_APP=1 (stop after building build/port/app_stage)
#           TAK2_FFMPEG=FILE (an ffmpeg with the Bink decoder to bundle for the movies; default: ffmpeg on the PATH)
#   Linux:  TAK2_PREFIX=DIR (where --install puts the app; default ~/.local)   CC, CXX (default: clang, clang++)
set -euo pipefail
HERE="$PWD"   # relative paths of the caller count from here
cd "$(dirname "$0")"
R="$PWD"
AURORA_URL=https://github.com/encounter/aurora.git
AURORA_REV=77997d4591df5196bd81e5cc758a430864111988

step() { printf '\n==> %s\n' "$*"; }
die() { printf 'build.sh: %s\n' "$*" >&2; exit 1; }

ISO=""; INSTALL=""
for a in "$@"; do case "$a" in
  --install) INSTALL=1;;
  -*) die "unknown option $a (usage: ./build.sh PATH/TO/Tak2.iso [--install])";;
  *) [ -z "$ISO" ] || die "one disc image, please (got \"$ISO\" and \"$a\"; a path with spaces needs quotes)"; ISO="$a"; [ "${ISO#/}" != "$ISO" ] || ISO="$HERE/$ISO";;
esac; done
if [ -n "${TAK2_PREFIX:-}" ] && [ "${TAK2_PREFIX#/}" = "$TAK2_PREFIX" ]; then export TAK2_PREFIX="$HERE/$TAK2_PREFIX"; fi
OS="$(uname -s)"
[ -z "$INSTALL" ] || [ "$OS" = Linux ] || die "--install is for Linux; on macOS the app goes to ~/Applications by itself (TAK2_APP=PATH changes that)"
[ -z "$INSTALL" ] || [ -n "$ISO" ] || exec tools/port/linux/install.sh
[ -n "$ISO" ] || die "usage: ./build.sh PATH/TO/Tak2.iso [--install]   (your own GameCube USA disc image, G2FE78)"

step "checking the machine"
CMAKE_ARGS=()
if [ "$OS" = Darwin ]; then
[ "$(sysctl -in sysctl.proc_translated)" != 1 ] || die "this terminal runs under Rosetta, and the app would become a slow Intel program. Start it like this: arch -arm64 ./build.sh PATH/TO/Tak2.iso"
MAJ=$(sw_vers -productVersion | cut -d. -f1); [ "$MAJ" -ge 13 ] || die "macOS 13 or newer needed (found $(sw_vers -productVersion))"
for t in git clang++ swiftc codesign sips iconutil otool install_name_tool; do command -v $t >/dev/null || die "missing $t (install the Xcode Command Line Tools: xcode-select --install)"; done
export PATH="$PATH:/opt/homebrew/bin:/usr/local/bin:/Library/Frameworks/Python.framework/Versions/Current/bin"   # Python and ffmpeg may be installed there without being on the PATH
PY=""   # macOS's own python3 is 3.9: take the first that is new enough
while read -r p; do if "$p" -c 'import sys, venv, ensurepip; sys.exit(sys.version_info < (3, 10))' 2>/dev/null; then PY="$p"; break; fi; done < <(type -ap python3 python3.14 python3.13 python3.12 python3.11 python3.10)
[ -n "$PY" ] || die "Python 3.10 or newer needed, from python.org or Homebrew (found only: $(python3 --version 2>&1))"
JOBS="${TAK2_JOBS:-$(sysctl -n hw.perflevel0.physicalcpu 2>/dev/null || sysctl -n hw.physicalcpu)}"
# Homebrew's and MacPorts' libraries are left alone: an update of them would break the app
CMAKE_ARGS+=(-DAURORA_SDL3_PROVIDER=vendor "-DCMAKE_IGNORE_PREFIX_PATH=/usr/local;/opt/homebrew;/opt/local" -DCMAKE_DISABLE_FIND_PACKAGE_PkgConfig=ON)
[ "$(uname -m)" != x86_64 ] || CMAKE_ARGS+=(-DTAK2_NATIVE=ON)   # Intel: the app is for this computer, use what its processor can do
echo "found:  macOS $(sw_vers -productVersion), $(uname -m) ($(sysctl -n machdep.cpu.brand_string)), $("$PY" --version) ($PY), $(clang++ --version | head -1); $JOBS jobs"
elif [ "$OS" = Linux ]; then
  echo "needed: Python 3.10 or newer with venv, git, clang with C++20, SDL3 or what it takes to build it, a Vulkan driver,"
  echo "        the internet for the first build, 4 GB of memory and 1 GB of disk space; for the movies an ffmpeg with the Bink decoder"
  MISSING=()
  python3 -c 'import sys; sys.exit(sys.version_info < (3, 10))' 2>/dev/null || MISSING+=("Python 3.10 or newer (package python3 or python)")
  python3 -c 'import venv, ensurepip' 2>/dev/null || MISSING+=("Python's venv and ensurepip modules (Debian, Ubuntu: python3-venv)")
  command -v git >/dev/null || MISSING+=("git")
  # clang only: gcc takes up to 12 GB of memory and 6 minutes for a single file of the translated code, clang 0.2 GB and 7 seconds
  export CC="${CC:-clang}" CXX="${CXX:-clang++}"
  if ! command -v "$CC" >/dev/null || ! command -v "$CXX" >/dev/null; then MISSING+=("clang with clang++ (gcc cannot compile the translated game in reasonable time and memory)")
  elif ! printf '#include <concepts>\n#include <span>\nint main() { return 0; }\n' | "$CXX" -std=c++20 -x c++ -fsyntax-only - 2>/dev/null; then MISSING+=("a clang that can compile C++20, and the headers of libstdc++ (found $("$CXX" --version | head -1))"); fi
  if ! command -v pkg-config >/dev/null; then MISSING+=("pkg-config")
  elif pkg-config --atleast-version=3.4 sdl3; then SDL="SDL $(pkg-config --modversion sdl3) of the system"; CMAKE_ARGS+=(-DAURORA_SDL3_PROVIDER=system)
  else   # Aurora builds SDL itself; without these headers that SDL could open no window or play no sound
    SDL="SDL built from source"; CMAKE_ARGS+=(-DAURORA_SDL3_PROVIDER=vendor); NOPC=()
    for pc in wayland-client wayland-egl wayland-cursor wayland-scanner xkbcommon egl x11 xext xcursor xi xfixes xrandr xscrnsaver; do pkg-config --exists $pc || NOPC+=("$pc"); done
    pkg-config --exists libpulse || pkg-config --exists libpipewire-0.3 || pkg-config --exists alsa || NOPC+=("one of libpulse, libpipewire-0.3, alsa")
    [ ${#NOPC[@]} = 0 ] || MISSING+=("SDL 3.4 or newer with its headers (packages sdl3, SDL3-devel, libsdl3-dev), or the development packages to build it: ${NOPC[*]} (names as pkg-config knows them)")
  fi
  if [ ${#MISSING[@]} != 0 ]; then echo "missing:"; printf '  - %s\n' "${MISSING[@]}"; die "install what is missing and start again; nothing was changed"; fi
  { ldconfig -p 2>/dev/null || /sbin/ldconfig -p 2>/dev/null || echo libvulkan.so.1; } | grep 'libvulkan\.so\.1' >/dev/null || echo "note: no Vulkan loader found (libvulkan.so.1); the app builds without it but needs it to start"
  FF="$(command -v ffmpeg || true)"
  if [ -n "$FF" ] && "$FF" -hide_banner -decoders 2>/dev/null < /dev/null | grep binkvideo >/dev/null; then MOVIES="$FF"; else MOVIES="none: no ffmpeg with the Bink decoder on the PATH; the game skips its movies until there is one"; fi
  RAM=$(awk '/MemAvailable/ {print int($2 / 524288)}' /proc/meminfo)   # one compile per half GB of free memory at most
  JOBS=$(nproc); [ "$JOBS" -le "$RAM" ] || JOBS=$RAM; [ "$JOBS" -ge 1 ] || JOBS=1
  JOBS="${TAK2_JOBS:-$JOBS}"; PY=python3
  # abseil and fmt change their library names with almost every release: linked from the system, the app would stop to start after an update
  CMAKE_ARGS+=(-DCMAKE_DISABLE_FIND_PACKAGE_absl=ON -DCMAKE_DISABLE_FIND_PACKAGE_fmt=ON)
  [ "$(uname -m)" != x86_64 ] || CMAKE_ARGS+=(-DTAK2_NATIVE=ON)   # the app is for this computer: use what its processor can do
  echo "found:  $(uname -m), $(python3 --version), $("$CXX" --version | head -1), $SDL; $JOBS jobs"
  echo "movies: $MOVIES"
else die "macOS or Linux only (this is $OS)"; fi

step "1/6 checking your disc"
"$PY" tools/setup/check_disc.py "$ISO" --out orig/G2FE78

step "2/6 Python tools (.venv: ninja, cmake)"
[ -x .venv/bin/python ] || "$PY" -m venv .venv
.venv/bin/python -m pip install -q --disable-pip-version-check ninja cmake
export PATH="$R/.venv/bin:$PATH"

step "3/6 Aurora $AURORA_REV + patches/aurora"
A=deps/aurora
if [ ! -d "$A/.git" ]; then mkdir -p deps; git clone -q "$AURORA_URL" "$A"; fi
PATCHES="$(cat patches/aurora/*.patch | git hash-object --stdin)"   # changed patches: start from the clean commit again
if [ "$(git -C "$A" rev-parse HEAD)" != "$AURORA_REV" ] || [ "$(cat "$A/.tak2_patched" 2>/dev/null)" != "$PATCHES" ]; then
  git -C "$A" fetch -q origin "$AURORA_REV" 2>/dev/null || true
  git -C "$A" checkout -q -f "$AURORA_REV"; git -C "$A" clean -qfd
  for p in patches/aurora/*.patch; do git -C "$A" apply "$R/$p"; done
  echo "$PATCHES" > "$A/.tak2_patched"
fi

step "4/6 runtime tables (build/port/env)"
python3 tools/port/export_env.py build/port/env

step "5/6 ahead-of-time translation (runtime/aot, runtime/aot_full)"
rm -rf runtime/generated   # functions built from src/ (tools/port/gen_overrides.py): the app has none
mkdir -p build/port
python3 tools/port/aot.py docs/port/aot_list.txt --out runtime/aot --per-file 6 > build/port/aot.log
cut -d' ' -f1 build/port/env/funcs.tsv > build/port/aot_all.txt
python3 tools/port/aot.py build/port/aot_all.txt --out runtime/aot_full --per-file 8 --max-size 0x10000 >> build/port/aot.log

step "6/6 runtime and app (cmake target tak2_aot; this is the long step)"
cmake -S runtime -B build/port/rt -G Ninja -DCMAKE_BUILD_TYPE=Release -DTAK2_AURORA=ON -DAURORA_DIR="$R/$A" ${CMAKE_ARGS[@]+"${CMAKE_ARGS[@]}"} > build/port/cmake.log 2>&1 || { tail -30 build/port/cmake.log; die "cmake configure failed"; }
echo "compiling (progress: tail -f build/port/build.log)"
if ! cmake --build build/port/rt --target tak2_aot -j "$JOBS" > build/port/build.log 2>&1 || [ ! -x build/port/rt/tak2_aot_new ]; then
  grep -E "error|FAILED|Killed" -A3 build/port/build.log | head -40 || tail -5 build/port/build.log; die "runtime build failed (build/port/build.log)"
fi

if [ "$OS" = Linux ]; then
  ST=build/port/linux; rm -rf "$ST"; mkdir -p "$ST"
  cp build/port/rt/tak2_aot_new "$ST/tak2-game"; cp -R build/port/env "$ST/env"; cp orig/G2FE78/sys/main.dol "$ST/main.dol"
  ln -s "$(readlink -f orig/G2FE78/game.iso)" "$ST/game.iso"
  cp tools/port/linux/tak2.sh "$ST/tak2"; cp tools/port/linux/tak2.svg LICENSE THIRD_PARTY.md "$ST/"
  tools/port/linux/desktop_entry.sh "$R/$ST" "$R/$ST/tak2.svg" > "$ST/tak2.desktop"
  echo "done. Start it: $ST/tak2"
  if [ -n "$INSTALL" ]; then tools/port/linux/install.sh; else echo "Put it into the desktop's menu: ./build.sh --install (copies it to ~/.local)"; fi
  exit 0
fi

ST=build/port/app_stage; rm -rf "$ST"; mkdir -p "$ST/runtime"
cp build/port/rt/tak2_aot_new "$ST/tak2"; cp -R build/port/env "$ST/env"; : > "$ST/runtime/overrides_enabled.txt"   # no host functions
FF="${TAK2_FFMPEG:-$(command -v ffmpeg || true)}"
if [ -n "$FF" ] && "$FF" -hide_banner -decoders 2>/dev/null > build/port/ffmpeg_decoders.txt; grep -q binkvideo build/port/ffmpeg_decoders.txt 2>/dev/null; then cp "$FF" "$ST/ffmpeg"; echo "movies: bundling $FF"
else echo "movies: no ffmpeg with the Bink decoder found (brew install ffmpeg, or TAK2_FFMPEG=FILE); the game skips its FMVs"; fi
[ -n "${TAK2_NO_APP:-}" ] && { echo "built $ST (TAK2_NO_APP set: no app)"; exit 0; }
tools/port/make_app.sh "$ST"
echo "done. Start it from Finder or: open \"${TAK2_APP:-$HOME/Applications/Tak 2.app}\""
