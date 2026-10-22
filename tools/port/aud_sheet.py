#!/usr/bin/env python3
# aud_sheet.py OUT LEVEL...: before/after contact sheet (4:3 original left, 16:9 right) from build/port/aud/<LEVEL>_{4,16}_03650.png
import sys
from PIL import Image, ImageDraw
out, lv = sys.argv[1], sys.argv[2:]
H = 270; rows = []
for l in lv:
    a = Image.open('build/port/aud/%s_4_03650.png' % l).convert('RGB'); b = Image.open('build/port/aud/%s_16_03650.png' % l).convert('RGB')
    a = a.resize((int(H * a.width / a.height), H)); b = b.resize((int(H * b.width / b.height), H))
    r = Image.new('RGB', (a.width + b.width + 6, H), (0, 0, 0)); r.paste(a, (0, 0)); r.paste(b, (a.width + 6, 0))
    ImageDraw.Draw(r).text((4, 4), l, fill=(255, 255, 0)); rows.append(r)
W = max(r.width for r in rows); cols = 2 if len(rows) > 3 else 1
n = (len(rows) + cols - 1) // cols
S = Image.new('RGB', (W * cols, H * n), (30, 30, 30))
for i, r in enumerate(rows): S.paste(r, ((i % cols) * W, (i // cols) * H))
S.save(out)
