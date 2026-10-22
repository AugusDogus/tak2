#!/usr/bin/env python3
# flashcheck.py FILE...: scan TAK2_FRAMEMEAN logs ("frame r g b magenta_fraction") for single-frame flashes: magenta-ish frames (many magenta pixels, or mean r~b >> g) and outliers against the neighbours.
import sys
bad = 0
for fn in sys.argv[1:]:
    rows = [l.split() for l in open(fn) if l.strip()]
    d = [(int(r[0]), float(r[1]), float(r[2]), float(r[3]), float(r[4])) for r in rows]
    for i, (f, r, g, b, mg) in enumerate(d):
        pink = mg > 0.25 or (r > 120 and b > 120 and g < 0.6 * min(r, b))
        prev = d[i - 1] if i else None; nxt = d[i + 1] if i + 1 < len(d) else None
        jump = prev and nxt and abs(r - prev[1]) > 60 and abs(r - nxt[1]) > 60 and abs(b - prev[3]) > 60 and abs(b - nxt[3]) > 60
        if pink or (jump and mg > 0.05):
            bad += 1; print('%s: frame %d mean (%.0f %.0f %.0f) magenta %.3f%s' % (fn, f, r, g, b, mg, ' [isolated]' if jump else ''))
print('flashcheck: %d suspicious frames in %d files' % (bad, len(sys.argv) - 1))
sys.exit(1 if bad else 0)
