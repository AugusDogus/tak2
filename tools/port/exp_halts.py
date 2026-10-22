#!/usr/bin/env python3
# exp_halts.py BIN LIST LEVEL...: for levels where the given override list halts / crashes / hangs (level_reach's tapes and states), run once with
# the native-call ring (cycle31+), then ddmin over the ring with the rest of LIST on (allon.py's machinery). Prints the culprit(s) per level.
import os, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = [sys.argv[0], sys.argv[1]] + sys.argv[2:]
import allon
BIN, LIST, LEVELS = sys.argv[1], sys.argv[2], sys.argv[3:]
allon.BIN = os.path.abspath(BIN); allon.A = allon.R + '/build/port/exp_halts'; os.makedirs(allon.A, exist_ok=True)
full = sorted(l.strip() for l in open(LIST) if l.strip())
lr = json.load(open(allon.R + '/build/port/level_reach.json'))
for lv in LEVELS:
    t = allon.R + '/build/port/level_reach/%s/fuzz.t2rec' % lv; st = allon.R + '/build/port/states/%s.t2state' % lv
    j = lr.get(lv, {}); frames = j.get('f0', 3300) + j.get('frames', 1800)
    r = allon.run('h_' + lv, full, t, st, frames)
    print('%s: %s; ring %s' % (lv, r['why'] or 'no failure', ' '.join(r['ring'][-12:])), flush=True)
    if not r['bad']: continue
    if r['named']: print('%s: CULPRIT (crash in host function) %s' % (lv, r['named'][0]), flush=True); continue
    cands = [x for x in dict.fromkeys(r['ring']) if x in set(full)]
    c = allon.ddmin_ring(full, cands, (lv, t, st, r['frame'] + 300)) if cands else None
    print('%s: CULPRIT(S) %s' % (lv, ' '.join(c) if c else 'not found in the ring'), flush=True)
