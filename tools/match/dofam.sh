#!/bin/sh
# usage: dofam.sh FAMILY "description"
S="$(cd "$(dirname "$0")" && pwd)"
cd "$(dirname "$0")/../.."
out=$(python3 "$S/families.py" "$1") || exit 1
echo "$out"
n=$(echo "$out" | sed -n 's/.*candidates, \([0-9]*\) exact.*/\1/p')
[ "$n" = "0" ] && { echo "nothing to add"; exit 0; }
res=$(sh "$S/check.sh")
echo "$res"
echo "$res" | grep -q "main.dol: OK" || { echo "HASH FAILED"; exit 1; }
echo "$res" | grep -q "not 100%: \[\]" || { echo "OBJDIFF FAILED"; exit 1; }
total=$(echo "$res" | sed -n 's/^\([0-9]*\) game functions.*/\1/p')
git add -A && git commit -q -m "Match family $1: $n functions ($2)

Generated single-function units; pre-scored exact, objdiff 100%, DOL hash OK.
Total matched game functions: $total.

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>" && git log --oneline -1
