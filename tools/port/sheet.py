#!/usr/bin/env python3
# sheet.py OUT.png COLS IMG... : contact sheet of screenshots (each scaled to 480x360, labelled with its file name)
import sys
from PIL import Image, ImageDraw
out, cols, files = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
w, h = 480, 360
rows = (len(files) + cols - 1) // cols
sh = Image.new('RGB', (cols * w, rows * h), (40, 40, 40))
for i, f in enumerate(files):
    im = Image.open(f).convert('RGB').resize((w, h))
    d = ImageDraw.Draw(im); d.rectangle((0, 0, 110, 14), fill=(0, 0, 0)); d.text((3, 2), f.split('/')[-1], fill=(255, 255, 0))
    sh.paste(im, ((i % cols) * w, (i // cols) * h))
sh.save(out)
