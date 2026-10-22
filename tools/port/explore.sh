#!/bin/sh
# explore.sh SEED FRAMES: random-input exploration of the first dream world from its start ledge (tele at 3800 into ST1N1's world); prints the furthest +z reached while on high ground (y>100)
cd "$(dirname "$0")/../.."
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
mkdir -p build/port/explore
TAK2_FUZZ="$1:3850" TAK2_TAKPOS=20 tools/port/dream_real.sh "${2:-6000}" --tele 3800 -224.99 124.0 6.31 > build/port/explore/s$1.log 2>&1
grep takpos build/port/explore/s$1.log | awk -v s=$1 '{f=substr($2,2)+0; if (f>3850 && $7>100 && $8>best) {best=$8; bf=f; bx=$6; by=$7}} END{print "seed", s, "best z", best, "at x", bx, "y", by, "frame", bf}'
