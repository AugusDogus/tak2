#!/bin/sh
# regress.sh [--no-overrides]: end-to-end regression: boot, dream tutorial via the input driver, cutscene, first dream world. PASS when Tak ends up in the world (x > -400 and < -100) at frame 14000.
# Takes ~8 minutes. Use after enabling new native overrides (a bad one breaks the intro long before a level tour would notice).
cd "$(dirname "$0")/../.."
[ "$1" = "--no-overrides" ] && export DREAM_OV=""
OUT=build/port/regress.out
TAK2_TAKPOS=1000 tools/port/dream_bot.sh 14200 > $OUT 2>&1
LAST=$(grep takpos $OUT | awk '{f=substr($2,2)+0; if (f>=14000) print}' | tail -1)
echo "$LAST"
X=$(echo "$LAST" | awk '{print $6}')
if [ -n "$X" ] && awk -v x="$X" 'BEGIN{exit !(x > -400 && x < -100)}'; then echo "REGRESS PASS"; else echo "REGRESS FAIL"; tail -3 $OUT; exit 1; fi
