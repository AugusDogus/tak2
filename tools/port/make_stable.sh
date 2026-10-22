#!/bin/sh
# make_stable.sh: assemble a candidate from the current build (binary, env, override lists, ffmpeg), run the release gate against exactly that folder and, only when every
# line passes, copy it to build/port/stable/ and write build/port/stable/RELEASE.md (date, commit, the measured result of every check). The launcher is built from stable/ only.
cd "$(dirname "$0")/../.."
C=build/port/candidate
if [ -z "$MAKE_STABLE_REUSE" ]; then rm -rf $C; mkdir -p $C/runtime
if [ -n "$MAKE_STABLE_BIN" ]; then cp "$MAKE_STABLE_BIN" $C/tak2; else cp build/port/rt/tak2_new $C/tak2 2>/dev/null || cp build/port/rt/tak2 $C/tak2; fi   # MAKE_STABLE_BIN: a specific binary (e.g. a known-good cycle while tak2_new is being rebuilt)
codesign -s - -f $C/tak2 2>/dev/null
cp -R build/port/env $C/env
cp runtime/overrides_enabled.txt runtime/overrides_disabled.txt $C/runtime/
cp .venv/lib/python3.14/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1 $C/ffmpeg
chmod +x $C/ffmpeg
fi
tools/port/release_gate.sh --bin "$PWD/$C" --out "$PWD/build/port/gate_candidate" ${MAKE_STABLE_REUSE:+--reuse} "$@" > build/port/gate_candidate.txt 2>&1
rc=$?
cat build/port/gate_candidate.txt
# MAKE_STABLE_ALLOW="check1 check2": blocking checks that may fail for this publish (the user's call; RELEASE.md lists them first under known issues)
if [ $rc -ne 0 ] && [ -n "$MAKE_STABLE_ALLOW" ]; then
  python3 - "$MAKE_STABLE_ALLOW" <<'PY' && rc=0
import json, sys
allow = set(sys.argv[1].split()); r = json.load(open('build/port/gate_candidate/result.json'))
bad = [k for cfg in r for k, v in r[cfg].items() if v['blocking'] and not v['ok'] and k not in allow]
print('blocking failures outside the allowance: %s' % (bad or 'none')); sys.exit(1 if bad else 0)
PY
fi
if [ $rc -eq 0 ]; then
  S=build/port/stable
  python3 tools/port/release_notes.py "$C" build/port/gate_candidate/result.json build/port/gate_candidate.txt > $C/RELEASE.md
  # never replace files under a running game: publish_dir switches only when nothing has files open under stable/ (else exit 3, stable unchanged)
  if python3 tools/port/publish_dir.py $C $S; then echo "stable/ updated"; else echo "stable/ NOT updated: in use (the passing candidate stays at $C; switch later with: python3 tools/port/publish_dir.py $C $S)"; fi
else
  echo "gate FAILED: stable/ left unchanged"
fi
exit $rc
