#!/bin/sh
# dream_real.sh FRAMES [extra tak2 args]: boot with the REAL clock (no --fast-clock) to the dream tutorial and take control (frame ~3700).
# Presses are held 4+ frames (1-frame taps get lost under the real clock); screens: card prompt ~800, title ~1300, menu ~1900, card dialog ~2500, dream ~3000.
cd "$(dirname "$0")/../.."
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
F="${1:-5000}"; shift
exec ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" ${DREAM_OV---overrides} --frames "$F" \
  --press 1000:DOWN:4 --press 1100:A:4 --press 1300:START:4 --press 1900:A:4 --press 2500:DOWN:4 --press 2560:A:4 --press 3200:A:4 --press 3600:A:4 "$@"
