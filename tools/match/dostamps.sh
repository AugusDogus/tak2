#!/bin/sh
# usage: dostamps.sh "REP_FN|description" ...   (reps at build/match/rep/REP_FN.cpp)
# Stamps several small duplicate groups, then runs one build check and makes one commit
# listing every group. Use dostamp.sh for groups that deserve their own commit.
S="$(cd "$(dirname "$0")" && pwd)"
cd "$(dirname "$0")/../.."
list=""
total_added=0
for arg in "$@"; do
    rep="${arg%%|*}"
    desc="${arg#*|}"
    out=$(python3 "$S/stamp.py" "$rep" "build/match/rep/$rep.cpp") || exit 1
    echo "$out" | grep -E "^$rep:"
    n=$(echo "$out" | sed -n 's/^ADDED \([0-9]*\)/\1/p')
    [ "$n" = "0" ] && continue
    total_added=$((total_added + n))
    list="$list
- $rep ($n): $desc"
done
[ "$total_added" = "0" ] && { echo "nothing added"; exit 0; }
res=$(sh "$S/check.sh")
echo "$res" | grep -q "main.dol: OK" || { echo "HASH FAILED"; echo "$res"; exit 1; }
echo "$res" | grep -q "not 100%: \[\]" || { echo "OBJDIFF FAILED"; echo "$res"; exit 1; }
total=$(echo "$res" | sed -n 's/^\([0-9]*\) game functions.*/\1/p')
echo "$res" | tail -1
git add -A && git commit -q -m "Match $# small duplicate groups: $total_added functions

Representatives written by hand, other members stamped from them, each
pre-scored exact; objdiff 100%, DOL hash OK.
$list

Total matched game functions: $total.

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>" && git log --oneline -1
