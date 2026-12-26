#!/bin/bash
# desktop_entry.sh APPDIR ICON: writes the desktop entry of the app in APPDIR to standard output (build.sh and install.sh)
set -euo pipefail
# a path in Exec stands in quotes: \ " ` $ get a backslash there, every backslash is doubled once more as in all values, and % is %% (Desktop Entry Specification)
exec_path() { printf '%s' "$1" | sed -e 's/[\\"`$]/\\&/g' -e 's/\\/\\\\/g' -e 's/%/%%/g'; }
value() { printf '%s' "$1" | sed -e 's/\\/\\\\/g'; }
APP="$(exec_path "$1")"; ICON="$(value "$2")"
while IFS= read -r l; do
  l="${l//@APP@/"$APP"}"; printf '%s\n' "${l//@ICON@/"$ICON"}"
done < "$(dirname "${BASH_SOURCE[0]}")/tak2.desktop"
