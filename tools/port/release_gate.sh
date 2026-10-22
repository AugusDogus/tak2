#!/bin/sh
# release_gate.sh [release_gate.py options]: the release gate (see tools/port/release_gate.py). Exit status 0 only when every line passes in every configuration.
cd "$(dirname "$0")/../.."
PY=${GATE_PYTHON:-/Library/Frameworks/Python.framework/Versions/3.14/bin/python3}
$PY -c "import numpy" 2>/dev/null || { echo "release_gate: needs a python with numpy (set GATE_PYTHON)"; exit 2; }
exec $PY tools/port/release_gate.py "$@"
