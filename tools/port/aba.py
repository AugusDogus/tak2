#!/usr/bin/env python3
"""aba.py DIR [x0 y0 x1 y1]: A-B-A flicker check on consecutive presented pictures (TAK2_INTERP_SEQ captures seqN_*.png, in present order).
A pixel is A-B-A in picture k when it differs from BOTH neighbours (max channel diff > 24) while the neighbours agree (< 12): something that jumps
away for one picture and comes back. Prints the share per picture and the mean; a smooth 60 fps sequence is ~0."""
import sys, glob, struct, subprocess, numpy as np
FF = __import__('os').path.join(__import__('os').path.dirname(__file__), '..', '..', 'build/port/stable/ffmpeg')
D = sys.argv[1]; box = list(map(int, sys.argv[2:6])) if len(sys.argv) >= 6 else None
fs = sorted(glob.glob(D + '/seq*.png'), key=lambda f: int(f.split('/seq')[-1].split('_')[0]))
def img(p):
    r = subprocess.run([FF, '-v', 'error', '-i', p, '-vf', 'scale=640:-2', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], capture_output=True).stdout
    w = 640; h = len(r) // (3 * w); a = np.frombuffer(r, np.uint8).reshape(h, w, 3).astype(np.int16)
    return a[box[1]:box[3], box[0]:box[2]] if box else a
I = [img(f) for f in fs]; out = []
seq = [int(f.split('/seq')[-1].split('_')[0]) for f in fs]   # a capture can be missing (one pending-screenshot slot: a request made while a frame was dropped
gaps = [n for n in range(seq[0], seq[-1]) if n not in seq] if seq else []   # is overwritten): only triples of CONSECUTIVE pictures are judged
for k in range(1, len(I) - 1):
    if seq[k - 1] != seq[k] - 1 or seq[k + 1] != seq[k] + 1: continue
    dp = np.abs(I[k] - I[k - 1]).max(2); dn = np.abs(I[k] - I[k + 1]).max(2); nb = np.abs(I[k - 1] - I[k + 1]).max(2)
    aba = ((dp > 24) & (dn > 24) & (nb < 12)).mean() * 100; out.append(aba)
    print('%-28s A-B-A %.3f %%' % (fs[k].split('/')[-1], aba))
print('mean A-B-A %.3f %%, max %.3f %% over %d pictures%s' % (np.mean(out), np.max(out), len(out), ' (missing captures %s skipped)' % gaps if gaps else ''))
