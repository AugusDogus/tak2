#!/bin/sh
# replay_check.sh FILE.t2rec FRAMES [INTERVAL]: replay a recording twice offscreen and compare guest-memory hashes every INTERVAL frames (default 300).
# Prints REPLAY DETERMINISTIC, or the first diverging interval and (after a fine pass with hash-every 1) the first diverging frame.
# Extra tak2 arguments come from $TAK2_REPLAY_ARGS (e.g. "--load-state s.t2state"). Real clock; overrides on (set DREAM_OV= in the environment for none).
cd "$(dirname "$0")/../.."
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
REC="$1"; FR="$2"; IV="${3:-300}"
run() { ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" ${DREAM_OV---overrides} --frames "$FR" --replay "$REC" $TAK2_REPLAY_ARGS "$@" 2>&1 | grep '^\[hash\]' | sed 's/ steps=.*//'; }
run --hash-every $IV > build/port/replay_a.txt; run --hash-every $IV > build/port/replay_b.txt
if cmp -s build/port/replay_a.txt build/port/replay_b.txt; then echo "REPLAY DETERMINISTIC ($(wc -l < build/port/replay_a.txt) hashes, every $IV frames, up to frame $FR)"; exit 0; fi
F=$(paste -d'|' build/port/replay_a.txt build/port/replay_b.txt | awk -F'|' '$1 != $2 {print $1; exit}' | sed -E 's/^\[hash\] f([0-9]+).*/\1/')
echo "DIVERGED in the interval ending at frame $F (hash every $IV)"
S=$((F - IV)); [ $S -lt 0 ] && S=0
run --hash-every 1 --hash-from $S > build/port/replay_a1.txt; run --hash-every 1 --hash-from $S > build/port/replay_b1.txt
G=$(paste -d'|' build/port/replay_a1.txt build/port/replay_b1.txt | awk -F'|' '$1 != $2 {print $1; exit}' | sed -E 's/^\[hash\] f([0-9]+).*/\1/')
echo "FIRST DIVERGING FRAME: $G"; exit 1
