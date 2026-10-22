#!/bin/bash
# jobrun.sh CMD...: the port agent's job wrapper. Disk rule first (tools/port/diskguard.py check: >= 50 GB free, build/port <= 25 GB, cleaning up
# old run artifacts if needed; the job does not start otherwise), then CMD, then the run artifacts of the job's own output folders are pruned
# (JOB_OUT="dir1 dir2", reports and logs kept) together with any older than 6 h.
R="$(cd "$(dirname "$0")/../.." && pwd)"; PY=/Library/Frameworks/Python.framework/Versions/3.14/bin/python3
echo "[$(date +%H:%M)] jobrun: $*"
$PY "$R/tools/port/diskguard.py" check || { echo "[$(date +%H:%M)] jobrun: NOT STARTED (disk rule)"; exit 3; }
"$@"; rc=$?
$PY "$R/tools/port/diskguard.py" prune ${JOB_OUT}
echo "[$(date +%H:%M)] jobrun: exit $rc"
exit $rc
