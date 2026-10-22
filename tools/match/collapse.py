#!/usr/bin/env python3
"""usage: collapse.py DUMP  -> the dump with the standard collision-query sequences folded into one marker line each, so that only the unique code of
a giant has to be read:
  <<CAST fn_XXXX a-b>>   pool node allocation + `bl fn_8021D378/fn_8021D828` + release of an empty result + HitFill (include/game/rayhit.h)
  <<POOLDELETE a-b>>     PoolDelete of a node (virtual dtor + PoolFree), reconstructed from the `li r4,2 / li r4,3` virtual calls
Folding is by anchors (the start of the pool allocation `lwz .., lbl_80405750@sda21` .. the `cmpwi rN,0` after the HitFill's `li rN,1`), so a
site that does not follow the pattern is left unfolded."""
import re, sys
lines = [l.rstrip('\n') for l in open(sys.argv[1])]
out = []; i = 0; n = len(lines)
def find_call(i):
    for j in range(i, min(n, i + 90)):
        if re.match(r'bl fn_8021D(378|828)\b', lines[j]): return j
    return None
while i < n:
    l = lines[i]
    # a cast site starts at the pool manager load that is followed (within 90 lines) by the cast call
    if re.match(r'lwz r\d+, lbl_80405750@sda21\(r0\)', l):
        j = find_call(i)
        if j is not None:
            k = None
            for q in range(j, min(n, j + 420)):
                if re.match(r'li r\d+, 0x1$', lines[q]) and q + 1 < n and lines[q + 1].startswith('.L_'):
                    # the label(s) then cmpwi rN, 0
                    for t in range(q + 1, min(n, q + 4)):
                        if re.match(r'(cmpwi r\d+, 0x0|mr\. r\d+, r\d+)', lines[t]): k = t; break
                    if k: break
            if k:
                out.append('<<CAST %s lines %d-%d>>' % (lines[j].split()[1], i + 1, k)); i = k; continue
    # PoolDelete of a node held in a register (the null test and its `beq .L_E` stay visible before the marker):
    # `lwz r0, 0(rX)` `cmpwi r0, 0` `beq .L_N` `lwz r9, 0x10(rX)` `li r4, 0x2` ... label .L_E
    mm = re.match(r'lwz r0, 0x0\(r(\d+)\)$', l)
    if mm and i + 4 < n and lines[i + 1] == 'cmpwi r0, 0x0' and lines[i + 2].startswith('beq ') and lines[i + 3] == 'lwz r9, 0x10(r%s)' % mm.group(1) and lines[i + 4] == 'li r4, 0x2':
        rx = mm.group(1); eb = None
        for t in range(len(out) - 1, max(-1, len(out) - 5), -1):
            m2 = re.match(r'beq (\.L_\w+)$', out[t])
            if m2: eb = m2.group(1); break
        if eb:
            for q in range(i + 5, min(n, i + 80)):
                if lines[q] == eb + ':':
                    out.append('<<POOLDELETE r%s lines %d-%d>>' % (rx, i + 1, q)); i = q; break
            else: eb = None
            if eb: continue
    # node-returning cast (RayQueryCastNode): pool allocation `addic. rX, rY, 0x4` .. `.L: mr r3, rN` `.L: cmpwi r3, 0x0`
    if re.match(r'addic\. r\d+, r\d+, 0x4$', l):
        j = find_call(i)
        if j is not None:
            k = None
            for q in range(j, min(n, j + 150)):
                if re.match(r'mr r3, r\d+$', lines[q]) and q + 2 < n and lines[q + 1].startswith('.L_') and lines[q + 2].startswith('cmpwi r3, 0x0'):
                    k = q + 1; break
            if k:
                out.append('<<CASTNODE %s lines %d-%d>>' % (lines[j].split()[1], i + 1, k + 1)); i = k + 1; continue
    out.append(l); i += 1
print('\n'.join(out))
