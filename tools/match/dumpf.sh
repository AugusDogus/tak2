#!/bin/bash
# dumpf.sh ADDR... : compact asm dump (no addresses/bytes). Only the real frame boilerplate is removed:
# `stwu r1,-N(r1)`, the `mflr r0` + its `stw r0,N(r1)` save, and the `lwz r0,N(r1)` + `mtlr r0` restore.
# (An earlier version dropped EVERY `stw/lwz r0,N(r1)`, which hid genuine stack stores/loads such as
# int->float magic-double words and float-bit tests; stale-r0 conclusions drawn from it were wrong.)
for f in "$@"; do
python3 tools/match/fn.py $f | grep -v "^$" | sed 's/^\/\* [0-9A-F ]* \*\/\t//' | python3 -c '
import sys,re
L=[l.rstrip("\n") for l in sys.stdin]
out=[]
i=0
while i<len(L):
    l=L[i]
    if l.startswith("stwu r1, -"): i+=1; continue
    if l=="mflr r0":
        # drop it and the next `stw r0, N(r1)` within a few lines
        j=i+1
        while j<len(L) and j<i+4:
            if re.match(r"stw r0, 0x[0-9a-f]+\(r1\)",L[j]): L[j]="#DROP"; break
            j+=1
        i+=1; continue
    if l=="#DROP": i+=1; continue
    if re.match(r"lwz r0, 0x[0-9a-f]+\(r1\)",l) and i+1<len(L) and L[i+1]=="mtlr r0": i+=1; continue
    if l=="mtlr r0" or re.match(r"addi r1, r1, ",l): i+=1; continue
    out.append(l); i+=1
print("\n".join(out))
'
done
