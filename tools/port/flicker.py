#!/usr/bin/env python3
# flicker.py FRAMES.txt [...]: flicker in the PRESENTED pictures (TAK2_FRAMEMEAN rows: one per presented frame, 48-cell means after '|').
# A flicker event: presented picture i differs from both neighbours by > T while the neighbours agree (< T/3) - an A-B-A alternation
# (a black, blank, stale or partial frame shown between two good ones). Reports the count, the frame ranges, and what flickers
# (whole picture vs some cells; darker or brighter). Exit status 1 when the count exceeds --max (default 3).
import sys, re
def rows(p):
    out = []
    for l in open(p):
        if '|' not in l: continue
        h, rest = l.split('|', 1)
        try: out.append((int(h.split()[0]), [float(x) for x in rest.split()[:48]]))
        except (ValueError, IndexError): pass
    return out
def d(a, b): return sum(abs(x - y) for x, y in zip(a, b)) / len(a)
def events(p, T=12.0):
    r = rows(p); ev = []
    for i in range(1, len(r) - 1):
        a, b, c = r[i - 1][1], r[i][1], r[i + 1][1]
        if d(a, b) > T and d(b, c) > T and d(a, c) < T / 3:
            cells = sum(1 for x, y in zip(a, b) if abs(x - y) > T) / 3
            ev.append((r[i][0], d(a, b), 'darker' if sum(b) < sum(a) else 'brighter', cells))
    return r, ev
if __name__ == '__main__':
    mx = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 3
    bad = False
    for p in [a for a in sys.argv[1:] if a.endswith('.txt')]:
        r, ev = events(p)
        print('%s: %d presented frames, %d flicker events' % (p, len(r), len(ev)))
        for f, dd, kind, cells in ev[:15]: print('  f%d diff %.1f %s, %.0f of 16 cells' % (f, dd, kind, cells))
        if ev:
            fs = [e[0] for e in ev]; print('  frames %d..%d' % (min(fs), max(fs)))
        bad |= len(ev) > mx
    sys.exit(1 if bad else 0)
