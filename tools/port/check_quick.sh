#!/bin/sh
# check_quick.sh : matching build + hash + "every Matching unit 100%" in three lines (Equivalent scores not printed)
cd "$(dirname "$0")/../.."
tools/match/check.sh 2>&1 | grep -E "main.dol: |FAILED|rror|game functions; not 100%" | cut -c1-300 | head -8
