# annot.py ASMFILE: compact asm (fn.py output without byte comments or @ha lines), with the float
# value of every `lfs fX, lbl_...@l` appended (via fconst.py). Run from the repo root.
import sys, re, subprocess
txt = open(sys.argv[1]).read()
labs = sorted(set(re.findall(r'lbl_(80[0-9A-F]{6})', txt)))
vals = {}
if labs:
    out = subprocess.run(['python3', 'tools/match/fconst.py'] + labs, capture_output=True, text=True).stdout
    for m in re.finditer(r'([0-9A-F]{8}): (\S+)f\s+\((0x[0-9a-f]+)\)', out):
        v = float(m.group(2)); vals[m.group(1)] = ('%.6g' % v)
for l in txt.split('\n'):
    l = re.sub(r'^/\* [0-9A-F ]+ \*/\t', '  ', l)
    m = re.search(r'lfs f\d+, lbl_(80[0-9A-F]{6})@l', l)
    if m and m.group(1) in vals: l += '   ; =' + vals[m.group(1)]
    if '@ha' in l: continue
    print(l)
