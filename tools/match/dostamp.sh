#!/bin/sh
# usage: dostamp.sh REP_FN "description"   (rep source at build/match/rep/REP_FN.cpp)
S="$(cd "$(dirname "$0")" && pwd)"
cd "$(dirname "$0")/../.."
out=$(python3 "$S/stamp.py" "$1" "build/match/rep/$1.cpp") || exit 1
echo "$out"
n=$(echo "$out" | sed -n 's/^ADDED \([0-9]*\)/\1/p')
[ "$n" = "0" ] && { echo "nothing added"; exit 0; }
res=$(sh "$S/check.sh")
echo "$res" | grep -q "main.dol: OK" || { echo "HASH FAILED"; echo "$res"; exit 1; }
echo "$res" | grep -q "not 100%: \[\]" || { echo "OBJDIFF FAILED"; echo "$res"; exit 1; }
total=$(echo "$res" | sed -n 's/^\([0-9]*\) game functions.*/\1/p')
echo "$res" | tail -1
git add -A && git commit -q -m "Match duplicate group of $1: $n functions ($2)

Representative written by hand, other members stamped from it (symbol/offset
substitution), each pre-scored exact; objdiff 100%, DOL hash OK.
Total matched game functions: $total.

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>" && git log --oneline -1
