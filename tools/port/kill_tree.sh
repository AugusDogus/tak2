#!/bin/sh
# kill_tree.sh ROOTPID [NAME]: SIGKILL the descendants of ROOTPID (a process this script's caller started), optionally only those whose command
# contains NAME. Never kills anything outside that tree: no pkill/killall by name (user rule 2026-10-06: a name-based kill took down the user's game).
root=$1; name=$2
[ -z "$root" ] && exit 1
desc() { for c in $(pgrep -P "$1"); do echo "$c"; desc "$c"; done; }
for p in $(desc "$root"); do
  if [ -z "$name" ] || ps -o command= -p "$p" 2>/dev/null | grep -q -- "$name"; then kill -9 "$p" 2>/dev/null; fi
done
