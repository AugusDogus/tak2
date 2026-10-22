#!/usr/bin/env python3
# proto_audit.py [--all]: cross-unit prototype check. For every fn_XXXXXXXX that has a DEFINITION in one unit and a DECLARATION in others,
# compare the argument registers each side uses: integer registers (r3..r10, a hidden struct-return pointer counts as one) and float registers
# (f1..f8), counted separately as the PowerPC ABI assigns them. A caller that declares FEWER registers than the callee reads compiles to the
# same bytes (the original left the values in those registers by accident of register allocation, or the source passed them), so matching
# never sees it; the native build then passes whatever the registers held: fn_802AFDE8 -> fn_802B0510 (5 of 8 int arguments: idx garbage,
# bad read at the opening's level load, 2026-10-06).
# Output: build/port/proto_audit.tsv (callee, def regs, caller unit, decl regs, enabled?) and a summary; --all lists every mismatch kind.
import os, re, sys, glob
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FLOAT = re.compile(r'^(const\s+)?(float|double|F32|F64|f32|f64)\b')
def split_params(p):
    out, depth, cur = [], 0, ''
    for ch in p:
        if ch in '(<[': depth += 1
        elif ch in ')>]': depth -= 1
        if ch == ',' and depth == 0: out.append(cur); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur)
    return [x.strip() for x in out]
def regs(ret, params):
    ps = split_params(params)
    if ps in ([], ['void']): ps = []
    var = any(x == '...' for x in ps); ps = [x for x in ps if x != '...']
    ni = nf = 0
    for x in ps:
        x = re.sub(r'=.*$', '', x).strip()   # default argument
        if FLOAT.match(x) and '*' not in x and '&' not in x: nf += 1
        else: ni += 1
    r = ret.strip()
    sret = bool(re.match(r'^(Vec3f|Vec2f|Vec4f|Quat|Mtx\w*|GmOpq\w*|[A-Z]\w*)$', r)) and r not in ('S32', 'U32', 'S16', 'U16', 'S8', 'U8', 'F32', 'F64', 'BOOL', 'GP') and not r.endswith('*')
    return ni + (1 if sret else 0), nf, var, sret
DEF = re.compile(r'(?:extern\s+"C"\s+)?(?:static\s+)?(?:inline\s+)?([\w:<>\s\*&]+?)\s*\b(fn_[0-9A-F]{8})\s*\(([^;{}]*)\)\s*(?:asm\([^)]*\)\s*)?\{', re.S)
DECL = re.compile(r'(?:^|[;{}\n])\s*(?:extern\s+"C"\s+)?(?:extern\s+)?([\w:<>\s\*&]+?)\s*\b(fn_[0-9A-F]{8})\s*\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*(?:asm\([^)]*\))?\s*;', re.S)
def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S); return re.sub(r'//[^\n]*', '', s)
defs, decls = {}, []
for p in sorted(glob.glob(R + '/src/game/*.cpp')):
    unit = os.path.basename(p)[:-4]; s = strip_comments(open(p, errors='replace').read())
    for m in DEF.finditer(s):
        ret, name, params = m.group(1), m.group(2), m.group(3)
        if re.search(r'\b(return|if|while|for|switch|else)\b', ret) or '=' in ret: continue
        if unit == name or unit not in defs.get(name, ('',))[0]: defs[name] = (unit, regs(ret.split()[-1] if ret.split() else ret, params), params.strip())
    for m in DECL.finditer(s):
        ret, name, params = m.group(1), m.group(2), m.group(3)
        ret = ret.strip()
        if not ret or re.search(r'\b(return|if|while|for|switch|else|case|goto)\b', ret) or '=' in ret or '(' in ret: continue
        rw = ret.split()[-1]
        if rw in ('return', 'else'): continue
        decls.append((name, unit, regs(rw, params), params.strip()))
en = set(l.strip() for l in open(R + '/build/port/experimental/runtime/overrides_enabled.txt')) if os.path.exists(R + '/build/port/experimental/runtime/overrides_enabled.txt') else set()
ver = set(l.strip() for l in open(R + '/docs/port/verified_list.txt')) if os.path.exists(R + '/docs/port/verified_list.txt') else set()
rows = []
for name, unit, (ni, nf, var, sret), params in decls:
    if name not in defs or defs[name][0] == unit: continue
    du, (dni, dnf, dvar, dsret), dparams = defs[name]
    if var or dvar: continue
    caller = unit[3:] if unit.startswith('fn_') else unit
    kind = None
    if ni < dni or nf < dnf: kind = 'FEWER'   # the callee reads registers the native caller never sets
    elif sret != dsret: kind = 'SRET'
    elif ni > dni or nf > dnf: kind = 'more'
    if kind: rows.append((kind, name[3:], '%d/%d' % (dni, dnf), caller, '%d/%d' % (ni, nf), 'enabled' if caller in en else ('verified' if caller in ver else '-'), dparams[:80], params[:80]))
rows.sort(key=lambda r: ({'FEWER': 0, 'SRET': 1, 'more': 2}[r[0]], r[5] != 'enabled', r[1]))
os.makedirs(R + '/build/port', exist_ok=True)
with open(R + '/build/port/proto_audit.tsv', 'w') as f:
    f.write('kind\tcallee\tdef int/float\tcaller unit\tdecl int/float\tcaller state\tdefinition params\tdeclaration params\n')
    for r in rows: f.write('\t'.join(r) + '\n')
from collections import Counter
c = Counter((r[0], r[5]) for r in rows)
print('definitions %d, cross-unit declarations %d' % (len(defs), sum(1 for d in decls if d[0] in defs and defs[d[0]][0] != d[1])))
for k in ('FEWER', 'SRET', 'more'):
    print('%-5s total %4d  (caller enabled in experimental %d, verified %d)' % (k, sum(v for (kk, _), v in c.items() if kk == k), c[(k, 'enabled')], c[(k, 'verified')]))
for r in rows[:int(sys.argv[sys.argv.index('--show') + 1]) if '--show' in sys.argv else 15]:
    if r[0] != 'more' or '--all' in sys.argv: print('  ' + '  '.join(r[:6]))
