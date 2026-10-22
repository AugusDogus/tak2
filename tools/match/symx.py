# symx.py ANNOTATED_ASM [startline endline]: symbolic walk over annot.py output, printing every
# call with its arguments (registers r3../f1.. written since the previous call; trailing scratch
# registers can be over-counted, trim with the real prototype) and every store to memory.
# Branches are ignored (straight-line reading: walk each path separately with a line range).
import sys, re
L = open(sys.argv[1]).read().split('\n')
a0 = int(sys.argv[2]) if len(sys.argv) > 2 else 1
a1 = int(sys.argv[3]) if len(sys.argv) > 3 else len(L)
G = {'r1': 'sp', 'r3': 'self'}; Fr = {}; ST = {}; MEM = {}
for i in range(1, 32): G.setdefault('r%d' % i, 'r%d' % i)
for i in range(32): Fr['f%d' % i] = 'f%d' % i
written = set(); fwritten = set()
def num(s): return int(s, 0)
def addx(b, k):
    if k == 0: return b
    m = re.fullmatch(r'(.*)\+0x([0-9a-f]+)', b)
    if m: return '%s+0x%x' % (m.group(1), int(m.group(2), 16) + k)
    return '%s+0x%x' % (b, k) if k > 0 else '%s-0x%x' % (b, -k)
def flt(s): return s
callno = 0
for ln, l in enumerate(L[a0 - 1:a1], a0):
    s = l.strip()
    if not s or s.startswith('##'): continue
    if s.startswith('.L'): print('%5d %s' % (ln, s)); continue
    c = re.split(r'\s+;', s)[0]
    m = re.match(r'(\w+\.?)\s*(.*)', c); op, rest = m.group(1), m.group(2)
    A = [x.strip() for x in rest.split(',')] if rest else []
    val = re.search(r'; =(\S+)', s)
    try:
        if op == 'mr': G[A[0]] = G[A[1]]; written.add(A[0])
        elif op == 'li': G[A[0]] = str(num(A[1])); written.add(A[0])
        elif op == 'lis': G[A[0]] = str(num(A[1]) << 16); written.add(A[0])
        elif op == 'ori': G[A[0]] = hex(int(G[A[1]]) | num(A[2])) if G[A[1]].isdigit() else '(%s|%s)' % (G[A[1]], A[2]); written.add(A[0])
        elif op == 'addi' and '@l' in A[2]: G[A[0]] = '&' + A[2].split('@')[0]; written.add(A[0])
        elif op in ('addi', 'subi'):
            k = num(A[2]) * (1 if op == 'addi' else -1)
            G[A[0]] = addx(G[A[1]], k) if not G[A[1]].lstrip('-').isdigit() else str(int(G[A[1]]) + k); written.add(A[0])
        elif op == 'add': G[A[0]] = '(%s + %s)' % (G[A[1]], G[A[2]]); written.add(A[0])
        elif op in ('lwz', 'lha', 'lhz', 'lbz'):
            mm = re.match(r'(.+)\((r\d+)\)', A[1]); off, base = mm.group(1), mm.group(2)
            if '@sda21' in off: G[A[0]] = off.split('@')[0]
            else:
                k = num(off) if '@' not in off else 0
                addr = addx(G[base], k) if '@' not in off else '%s:%s' % (off.split('@')[0], G[base])
                G[A[0]] = ST.get(addr, MEM.get(addr, '*(%s)' % addr))
            written.add(A[0])
        elif op == 'lfs':
            if val: Fr[A[0]] = val.group(1) + 'f'
            else:
                mm = re.match(r'(.+)\((r\d+)\)', A[1]); off, base = mm.group(1), mm.group(2)
                addr = addx(G[base], num(off)) if '@' not in off else off
                Fr[A[0]] = ST.get(addr, MEM.get(addr, 'F*(%s)' % addr))
            fwritten.add(A[0])
        elif op == 'fmr': Fr[A[0]] = Fr[A[1]]; fwritten.add(A[0])
        elif op in ('fmuls', 'fadds', 'fsubs', 'fdivs'):
            o = {'fmuls': '*', 'fadds': '+', 'fsubs': '-', 'fdivs': '/'}[op]
            Fr[A[0]] = '(%s %s %s)' % (Fr[A[1]], o, Fr[A[2]]); fwritten.add(A[0])
        elif op == 'fneg': Fr[A[0]] = '-' + Fr[A[1]]; fwritten.add(A[0])
        elif op in ('stw', 'sth', 'stb', 'stfs'):
            mm = re.match(r'(.+)\((r\d+)\)', A[1]); off, base = mm.group(1), mm.group(2)
            v = Fr[A[0]] if op == 'stfs' else G[A[0]]
            if '@sda21' in off: print('%5d   %s = %s' % (ln, off.split('@')[0], v)); continue
            addr = addx(G[base], num(off))
            if base == 'r1': ST[addr] = v
            else: MEM[addr] = v; print('%5d   %s[%s] = %s' % (ln, op, addr, v))
        elif op == 'mtlr': lr = G[A[0]]
        elif op in ('blrl', 'bl'):
            name = A[0] if op == 'bl' else 'VCALL<%s>' % lr
            ia = []; k = 3
            while 'r%d' % k in written: ia.append(G['r%d' % k]); k += 1
            fa = []; k = 1
            while 'f%d' % k in fwritten: fa.append(Fr['f%d' % k]); k += 1
            callno += 1
            print('%5d CALL %s(%s | %s)' % (ln, name, ', '.join(ia), ', '.join(fa)))
            for k in range(0, 13): G['r%d' % k] = 'ret%d' % callno if k == 3 else '?'
            G['r1'] = 'sp'
            for k in range(0, 14): Fr['f%d' % k] = 'fret%d' % callno if k == 1 else '?'
            # keep callee-saved
            written = set(); fwritten = set()
        elif op in ('cmpwi', 'cmplwi', 'cmpw', 'fcmpu', 'mtctr', 'bdnz', 'b', 'ble', 'bne', 'beq', 'bgt', 'blt', 'bge', 'subic.', 'stmw', 'stfd', 'stwu', 'mflr', 'lmw', 'lfd', 'blr', 'mtlr'):
            print('%5d   %s' % (ln, c))
        else:
            print('%5d   ?? %s' % (ln, c))
    except Exception as e:
        print('%5d   !! %s (%s)' % (ln, c, e))
