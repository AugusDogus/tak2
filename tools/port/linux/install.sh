#!/bin/bash
# install.sh (./build.sh --install): copies the app that build.sh staged in build/port/linux to ~/.local (TAK2_PREFIX=DIR: another place):
#   lib/tak2/ the app, bin/tak2 the command, share/applications/tak2.desktop and share/icons/hicolor/ the entry in the desktop's menu
# Saves and settings are not touched. The installed folder holds files made from your disc: do not share it.
set -euo pipefail
R="$(cd "$(dirname "$0")/../../.." && pwd)"
SRC="$R/build/port/linux"
PREFIX="$(realpath -m "${TAK2_PREFIX:-$HOME/.local}")"; APP="$PREFIX/lib/tak2"; SHARE="$PREFIX/share"
[ -x "$SRC/tak2-game" ] || { echo "build.sh: nothing to install yet. Run ./build.sh PATH/TO/Tak2.iso first." >&2; exit 1; }
if [ -e "$APP" ] && [ ! -e "$APP/tak2-game" ]; then echo "build.sh: $APP exists and is not this app; nothing was changed." >&2; exit 1; fi
if [ -e "$PREFIX/bin/tak2" ] && [ "$(readlink "$PREFIX/bin/tak2")" != ../lib/tak2/tak2 ]; then echo "build.sh: $PREFIX/bin/tak2 exists and is not this app's; nothing was changed." >&2; exit 1; fi

mkdir -p "$PREFIX/lib" "$PREFIX/bin" "$SHARE/applications" "$SHARE/icons/hicolor/scalable/apps"
rm -rf "$APP.new"; cp -R "$SRC" "$APP.new"
# the disc image: a clone where the file system can share the data (btrfs, xfs), else a link to your file
ISO="$(readlink -f "$SRC/game.iso")"; rm -f "$APP.new/game.iso"
if cp --reflink=always "$ISO" "$APP.new/game.iso" 2> /dev/null; then DISC="its own clone of the disc image (no extra space)"
else rm -f "$APP.new/game.iso"; ln -s "$ISO" "$APP.new/game.iso"; DISC="the disc image where it is: $ISO (keep it there, or tell the game its new place: tak2 --disc FILE)"; fi
rm -f "$APP.new/tak2.desktop"
rm -rf "$APP"; mv "$APP.new" "$APP"      # a running game keeps its open files
ln -sfn ../lib/tak2/tak2 "$PREFIX/bin/tak2"
cp "$APP/tak2.svg" "$SHARE/icons/hicolor/scalable/apps/tak2.svg"
sed -e "s|@APP@|$APP|" -e "s|@ICON@|tak2|" "$R/tools/port/linux/tak2.desktop" > "$SHARE/applications/tak2.desktop"
if command -v update-desktop-database > /dev/null; then update-desktop-database -q "$SHARE/applications" || true; fi
echo "installed: $APP"
echo "  uses $DISC"
echo "  start: Tak 2 in the desktop's menu, or $PREFIX/bin/tak2"
printf '  remove: rm -r'; printf ' %q' "$APP" "$PREFIX/bin/tak2" "$SHARE/applications/tak2.desktop" "$SHARE/icons/hicolor/scalable/apps/tak2.svg"; echo
