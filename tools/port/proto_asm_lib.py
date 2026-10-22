#!/usr/bin/env python3
# proto_asm.py: refine proto_audit.tsv's FEWER rows with the ORIGINAL caller's asm. For each call (bl callee) in the caller, the registers the
# callee's definition reads but the caller's declaration does not pass are classified:
#   SET       the original caller writes the register between its entry / the previous call and this call: it passes a computed value, the
#             native caller passes its own entry value instead -> wrong argument (bug)
#   LEFTOVER  not written, but a call comes before: the original passes what the previous callee left (the native one its entry value) -> suspect
#   PASS      neither: a pure pass-through, the native caller passes the same value (call_with keeps unset registers)
# Writes build/port/proto_asm.tsv; prints the SET / LEFTOVER rows for enabled/verified callers first.
import os, re, glob, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
asm = {}
for p in glob.glob(R + '/build/G2FE78/asm/**/*.s', recursive=True):
    cur = None
    for l in open(p, errors='replace'):
        m = re.match(r'^\.fn (fn_[0-9A-F]{8})', l)
        if m: cur = m.group(1); asm.setdefault(cur, []); continue
        if l.startswith('.endfn'): cur = None; continue
        if cur:
            m = re.match(r'^/\* [0-9A-F]{8} [0-9A-F]{8}\s+[0-9A-F ]{11} \*/\s+(\S+)\s*(.*)$', l)
            if m: asm[cur].append((m.group(1), m.group(2)))
NOWRITE = re.compile(r'^(st\w*|cmp\w*|b|bl|blr|bctr|bctrl|b[a-z]+|mt\w*|tw\w*|sync|isync|dcb\w*|icbi|fcmp\w*|crclr|crset|cror|crxor|crnot|creqv|crand|crandc|crnor|crnand)$')
def writes(op, args):
    if NOWRITE.match(op) and not op.startswith('stwu') and not op.startswith('stbu') and not op.startswith('sthu') and not op.startswith('stfsu') and not op.startswith('stfdu'):
        return set()
    if op == 'mtctr' or op == 'mtlr': return set()
    first = args.split(',')[0].strip()
    if op.startswith('st') and op.endswith('u'):   # update forms write the base register
        m = re.search(r'\((r\d+)\)', args); return {m.group(1)} if m else set()
    if op.startswith('lmw'):
        n = int(first[1:]); return {'r%d' % k for k in range(n, 32)}
    return {first} if re.match(r'^[rf]\d+$', first) else set()
def reads_first(fn):
    """argument registers (r3-r10, f1-f8) the function reads before writing them, linear scan up to its first call"""
    ins = asm.get(fn) or []; written = set(); read = set()
    for op, args in ins:
        regs = re.findall(r'\b([rf]\d+)\b', args)
        w = writes(op, args)
        srcs = regs[1:] if w and regs and regs[0] in w and not (op.startswith('st') and op.endswith('u')) else regs
        if op.startswith('st') and not op.startswith('stw') or op.startswith('stw') or op.startswith('stf') or op.startswith('sth') or op.startswith('stb'): srcs = regs
        for r in srcs:
            if r not in written: read.add(r)
        written |= w
        if op in ('bl', 'blrl', 'bctrl'): break
    return {r for r in read if re.match(r'^r([3-9]|10)$|^f[1-8]$', r)}
