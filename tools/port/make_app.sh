#!/bin/bash
# make_app.sh [STAGE_DIR] [--overrides]: wrap a built game folder (default build/port/app_stage, written by ./build.sh) into a macOS app.
# Output: $TAK2_APP (default ~/Applications/Tak 2.app). The bundle contains YOUR disc image and main.dol: it is for your own use, keep it
# out of every repository and do not share it.
#
# The app: windowed, audio, FMVs (when an ffmpeg with the Bink decoder is bundled), 4:3/16:9, controllers (Aurora's SDL gamepads),
# save states (F5/F8, Cmd+S/L, Cmd+1..8) and a "Game" menu. Saves: ~/Library/Application Support/Tak2 Port/{card,states}.
# The disc image is cloned into the bundle (APFS cp -c: no extra disk space until one copy changes). Ad-hoc signed (codesign -s -).
# Optional extras, picked up when present:
#   build/port/art/{logo.png,background.jpg,box.png,icon.png}   launcher artwork and the app icon (your own files; none are shipped)
#   build/port/states/L_*.t2state + build/port/art/levels/*.png  Level Select (tools/port/make_states.sh makes the states from your disc)
set -e
R="$(cd "$(dirname "$0")/../.." && pwd)"
SRC="$R/build/port/app_stage"; OVR=""
for a in "$@"; do case "$a" in --overrides) OVR="--overrides";; *) SRC="$(cd "$a" && pwd)";; esac; done
ISO="${TAK2_ISO:-$R/orig/G2FE78/game.iso}"
DOL="$R/orig/G2FE78/sys/main.dol"
APP="${TAK2_APP:-$HOME/Applications/Tak 2.app}"
case "$APP" in "$R"/*) echo "refusing: the app must be outside the repository (it contains your disc image)"; exit 1;; esac
GP=$(pgrep -f "$APP/Contents/Resources/tak2" | tr '\n' ' ' || true)
[ -z "$GP" ] || { echo "refusing: a game from $APP is running (pid $GP); rebuild after it quits"; exit 1; }
for f in "$SRC/tak2" "$SRC/env/funcs.tsv" "$ISO" "$DOL"; do [ -e "$f" ] || { echo "missing: $f"; exit 1; }; done
[ -z "$OVR" ] || [ -s "$SRC/runtime/overrides_enabled.txt" ] || { echo "--overrides but $SRC/runtime/overrides_enabled.txt is empty"; exit 1; }

mkdir -p "$(dirname "$APP")"
TMP="$APP.building"; rm -rf "$TMP"; mkdir -p "$TMP/Contents/MacOS" "$TMP/Contents/Resources/game" "$TMP/Contents/Resources/runtime"
C="$TMP/Contents"; RS="$C/Resources"
cp "$SRC/tak2" "$RS/tak2"; cp -R "$SRC/env" "$RS/env"
[ -x "$SRC/ffmpeg" ] && { cp "$SRC/ffmpeg" "$RS/ffmpeg"; python3 "$R/tools/port/bundle_libs.py" "$RS/ffmpeg" "$RS/lib"; }   # Homebrew's ffmpeg needs Homebrew's libraries
cp "$SRC/runtime/overrides_enabled.txt" "$RS/runtime/" 2>/dev/null || : > "$RS/runtime/overrides_enabled.txt"
cp "$R/runtime/overrides_disabled.txt" "$RS/runtime/"
ISO_REAL="$(python3 -c 'import os,sys; print(os.path.realpath(sys.argv[1]))' "$ISO")"
cp -c "$ISO_REAL" "$RS/game/game.iso" 2>/dev/null || cp "$ISO_REAL" "$RS/game/game.iso"
cp "$DOL" "$RS/game/main.dol"

# the launcher window (tools/port/launcher/Launcher.swift): Play / Continue / Level Select and settings; it starts Resources/tak2 with them.
# TAK2_LAUNCHER_BIN=FILE reuses a launcher built earlier. Some Command Line Tools releases lack the SwiftUIMacros plugin (@State fails to
# compile): the build then retries with each other installed SDK, newest first.
LB="$R/build/port/launcher_build"; mkdir -p "$LB"
if [ -n "$TAK2_LAUNCHER_BIN" ]; then cp "$TAK2_LAUNCHER_BIN" "$LB/TakLauncher" || { echo "missing launcher: $TAK2_LAUNCHER_BIN"; exit 1; }
else
  LSRC="$R/tools/port/launcher/Launcher.swift"; LOUT="$LB/TakLauncher"
  if ! swiftc -O -parse-as-library -target "$(uname -m)-apple-macos13.0" "$LSRC" -o "$LOUT" 2> "$LOUT.err"; then
    ok=""
    for sdk in $(ls -d /Library/Developer/CommandLineTools/SDKs/MacOSX[0-9]*.sdk 2>/dev/null | sort -rV); do
      swiftc -O -parse-as-library -sdk "$sdk" -target "$(uname -m)-apple-macos13.0" "$LSRC" -o "$LOUT" 2>> "$LOUT.err" && { ok=1; break; }
    done
    [ -n "$ok" ] || { cat "$LOUT.err"; echo "launcher build failed"; exit 1; }
  fi
fi
cp "$LB/TakLauncher" "$C/MacOS/Tak 2"

ART="$R/build/port/art"
mkdir -p "$RS/art/levels"
for f in logo.png background.jpg box.png; do [ -f "$ART/$f" ] && cp "$ART/$f" "$RS/art/"; done
for s in "$ART"/levels/*.png; do [ -f "$s" ] && sips -Z 640 "$s" --out "$RS/art/levels/$(basename "$s")" > /dev/null; done
for st in "$R"/build/port/states/L_*.t2state; do [ -f "$st" ] || continue; mkdir -p "$RS/states"; cp -c "$st" "$RS/states/" 2>/dev/null || cp "$st" "$RS/states/"; done

ICON="$ART/icon.png"
if [ -f "$ICON" ]; then
  IS="$TMP.iconset"; rm -rf "$IS"; mkdir "$IS"; W=$(sips -g pixelWidth "$ICON" | awk '/pixelWidth/ {print $2}'); H=$(sips -g pixelHeight "$ICON" | awk '/pixelHeight/ {print $2}'); S=$(( W < H ? W : H ))
  sips -c "$S" "$S" "$ICON" --out "$IS/sq.png" > /dev/null
  for z in 16 32 128 256 512; do sips -z $z $z "$IS/sq.png" --out "$IS/icon_${z}x${z}.png" > /dev/null; z2=$((z * 2)); sips -z $z2 $z2 "$IS/sq.png" --out "$IS/icon_${z}x${z}@2x.png" > /dev/null; done
  rm "$IS/sq.png"; iconutil -c icns "$IS" -o "$RS/Tak2.icns"; rm -rf "$IS"
fi

REV=$(git -C "$R" rev-parse --short HEAD 2>/dev/null || echo unknown)
cat > "$C/Info.plist" <<EOS
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
  <key>CFBundleName</key><string>Tak 2</string>
  <key>CFBundleDisplayName</key><string>Tak 2</string>
  <key>CFBundleIdentifier</key><string>io.github.tak2port</string>
  <key>CFBundleExecutable</key><string>Tak 2</string>
  <key>CFBundleIconFile</key><string>Tak2</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>$(date +%Y.%m.%d)</string>
  <key>CFBundleVersion</key><string>$REV</string>
  <key>LSMinimumSystemVersion</key><string>13.0</string>
  <key>LSApplicationCategoryType</key><string>public.app-category.games</string>
  <key>NSHighResolutionCapable</key><true/>
</dict></plist>
EOS
echo "built from $(basename "$SRC") at $REV $OVR on $(date)" > "$RS/BUILD.txt"
codesign -s - -f --deep "$TMP" > /dev/null 2>&1
rm -rf "$APP"; mv "$TMP" "$APP"
codesign -v "$APP" && echo "app ready: $APP"
