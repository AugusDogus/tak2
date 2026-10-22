# gxfinal.py - merge the evidence into docs/port/gx_names.tsv for the GX (0x8031D000-0x80324848) and GD (0x80324848-0x803279A8)
# function ranges of main.dol. Methods, strongest first:
#   dtk              the name is already in symbols.txt
#   diff-exact       differential execution against the 2004 SDK sources (tools/port/gxident.py): randomised state and arguments agree on
#                    return value, written buffers, GXData / display-list bytes and FIFO bytes, one candidate only
#   diff+order       several candidates behave identically; the link order of the objects picks one
#   signal           register-write signature (gxprobe.py + gxname.py: BP/XF ids and GXData fields written) plus link order
#   order            between two identified anchors with equal function counts on both sides (the 2004 link order matches this DOL:
#                    every named anchor is monotone in it)
#   diff-ambiguous   several candidates remain; all are listed
# usage: gxfinal.py   -> docs/port/gx_names.tsv
import sys, os, re, csv, collections
argv = sys.argv; sys.argv = sys.argv[:1]
sys.path.insert(0, os.path.dirname(__file__))
import bootenv
import gxname
sys.argv = argv
R = os.getcwd()


def gd_sources():
    out = []
    for f in ('GDBase', 'GDGeometry', 'GDIndirect', 'GDLight', 'GDPixel', 'GDTev', 'GDTexture', 'GDTransform'):
        t = open(R + '/deps/dolsdk2004/src/gd/%s.c' % f).read()
        t = re.sub(r'/\*.*?\*/', '', t, flags=re.S); t = re.sub(r'//[^\n]*', '', t)
        for m in re.finditer(r'^((?:static\s+)?(?:inline\s+)?[A-Za-z_][\w\s\*]*?)\b(\w+)\s*\(([^;{)]*(?:\([^)]*\)[^;{)]*)*)\)\s*\{', t, re.M):
            if 'inline' in m.group(1) or m.group(2) in ('if', 'while', 'for', 'switch', 'return', 'sizeof'): continue
            out.append(m.group(2))
    return out


def gx_sources():
    return [n for n, f in gxname.parse_sources().items() if not f['inline'] and f['file'] not in ('GXDraw', 'GXSave')]


# functions identified by reading the machine code against the 2004 source (small, state-free GDBase functions)
MANUAL = {
    0x80324848: ('GDInitGDLObj', 'five stores start/length/ptr=start/top=start+length, identical to the source'),
    0x80324860: ('GDFlushCurrToMem', 'DCFlushRange(__GDCurrentDL->start, ->length)'),
    0x8032488C: ('GDPadCurr32', 'pads the current display list with zero bytes up to a 32-byte boundary'),
    0x80324984: ('GDOverflowed', 'calls the overflow callback stored at lbl_8040630C if set; it is the target of every GDOverflowCheck'),
    0x803249B4: ('GDSetOverflowCallback', 'stores r3 at lbl_8040630C'),
}
# outside the GX/GD ranges: identified by differential execution (--range with GXI_NATIVE, see docs/port/gx_naming.md) or by reading the code
EXTRA = {
    0x8030E0C0: ('MTXLightPerspective', 'diff-exact', 'differential run against C_MTXLightPerspective, 8/8 trials', 'MTX'),
    0x8030E18C: ('MTXPerspective', 'diff-exact', 'differential run against C_MTXPerspective, 8/8 trials', 'MTX'),
    0x8030E25C: ('MTXOrtho', 'diff-exact', 'differential run against C_MTXOrtho, 8/8 trials', 'MTX'),
    0x80198560: ('DCStoreRangeNoSync', 'asm', 'dcbst loop over the range without a trailing sync (DCStoreRange has one); no-op on a host', 'OS'),
    0x8030E528: ('ARGetBaseAddress', 'asm', 'returns 0x4000 (AR_BASE)', 'AR'),
    0x8030E530: ('ARGetSize', 'asm', 'returns the size global lbl_80406134', 'AR'),
}
# weaker identifications made by hand from the recorded evidence (not used as anchors)
PICK = {
    0x80323BD8: ('GXSetViewport', 'differential match is GXSetViewport or GXSetViewportJitter; this function takes 6 floats and no integer (Jitter has one), writes XF 0x101A'),
    0x803231D8: ('GXSetFog', 'writes the fog BP registers EE-F2; takes 2 integer-class arguments (type, colour) and 4 floats'),
    0x803218B4: ('GXSetChanAmbColor', 'writes XF 0x100A (ambient colour 0); GXColor passed by value, outside what the differential harness can drive'),
    0x803219A4: ('GXSetChanMatColor', 'writes XF 0x100C (material colour 0); same argument shape as the ambient setter'),
    0x80320BA0: ('GXSetCullMode', 'rewrites the genMode shadow and dirties state; differential run agreed on 1 of 2 completed trials'),
}
syms = {}
for l in open(R + '/config/G2FE78/symbols.txt'):
    m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);.*type:function.*size:0x([0-9A-F]+)', l)
    if m: syms[int(m.group(2), 16)] = (m.group(1), int(m.group(3), 16))


def solve(lo, hi, src, ident, signal, label, out_rows, notes_out):
    sidx = {n: i for i, n in enumerate(src)}
    tak = sorted(a for a in syms if lo <= a < hi)
    res = {}; unk_notes = {}
    for a in tak:
        if not syms[a][0].startswith('fn_'): res[a] = (syms[a][0], 'dtk', '')
    if os.path.exists(ident):
        for r in list(csv.reader(open(ident), delimiter='\t'))[1:]:
            a = int(r[0], 16)
            if a in res or r[3] != 'exact' or not r[2]: continue
            c = r[2].split(',')
            if len(c) == 1: res[a] = (c[0], 'diff-exact', 'randomised trials (state, arguments) agree on return, buffers, state and FIFO/display-list bytes')
            else: res[a] = ('|'.join(c), 'diff-ambiguous', 'candidates behave identically on every trial')
    for a, (n, why) in MANUAL.items():
        if a in tak and a not in res: res[a] = (n, 'asm', why)
    # anchors: longest increasing subsequence by source index
    pairs = [(i, sidx[res[a][0]], a) for i, a in enumerate(tak) if a in res and res[a][1] in ('dtk', 'diff-exact', 'asm') and res[a][0] in sidx]
    best = []
    for p in pairs:
        best.append(max([b for b in best if b[-1][1] < p[1]] or [[]], key=len) + [p])
    anch = max(best, key=len) if best else []
    for p in pairs:
        if p not in anch and res[p[2]][1] == 'diff-exact':
            unk_notes[p[2]] = 'behavioural match to %s rejected: out of link order' % res[p[2]][0]
            del res[p[2]]

    def window(ti):
        prev = max([p[1] for p in anch if p[0] < ti] or [-1]); nxt = min([p[1] for p in anch if p[0] > ti] or [len(src)])
        return prev, nxt
    for a in tak:
        if a in res and res[a][1] == 'diff-ambiguous':
            prev, nxt = window(tak.index(a))
            fit = [c for c in res[a][0].split('|') if c in sidx and prev < sidx[c] < nxt]
            if len(fit) == 1: res[a] = (fit[0], 'diff+order', 'candidates %s; only %s fits the link order' % (res[a][0], fit[0]))
            elif fit: res[a] = ('|'.join(fit), 'diff-ambiguous', res[a][2])
    if signal and os.path.exists(signal):
        usedn = {res[a][0] for a in res}
        for r in list(csv.reader(open(signal), delimiter='\t'))[1:]:
            a = int(r[0], 16)
            if a in res or a not in tak or r[3] not in ('high', 'medium') or not r[2] or r[2] in usedn: continue
            prev, nxt = window(tak.index(a))
            if r[2] in sidx and prev < sidx[r[2]] < nxt:
                res[a] = (r[2], 'signal', 'register-write signature (%s, score %s) and link order' % (r[3], r[4])); usedn.add(r[2])
    used = {res[a][0] for a in res}
    filled = 0; unequal = []
    for (ti, si, ta), (tj, sj, tb) in zip(anch, anch[1:]):
        unk = [tak[k] for k in range(ti + 1, tj) if tak[k] not in res]
        cand = [src[k] for k in range(si + 1, sj) if src[k] not in used]
        if not unk: continue
        if len(unk) == len(cand) and tj - ti - 1 == sj - si - 1:
            for a, n in zip(unk, cand):
                res[a] = (n, 'order', 'between %s and %s, equal function counts (%d)' % (src[si], src[sj], sj - si - 1)); filled += 1
        else: unequal.append((src[si], src[sj], len(unk), len(cand)))
    for a, (n, why) in PICK.items():
        if a in tak and (a not in res or res[a][1] == 'diff-ambiguous'): res[a] = (n, 'manual', why)
    # head segment: functions before the first anchor, when the counts agree exactly
    if anch:
        ti, si, _ = anch[0]
        unk = [tak[k] for k in range(0, ti) if tak[k] not in res]
        cand = [src[k] for k in range(0, si) if src[k] not in used]
        if unk and len(unk) == len(cand) and ti == si:
            for a, n in zip(unk, cand): res[a] = (n, 'order', 'head segment before %s, equal counts' % src[si]); filled += 1
    for a in tak:
        r = res.get(a, ('', 'unknown', unk_notes.get(a, '')))
        out_rows.append((a, syms[a][1], syms[a][0], r[0], r[1], r[2], label))
    notes_out.append((label, len(anch), filled, unequal))
    return collections.Counter(res.get(a, ('', 'unknown'))[1] for a in tak), len(tak)


rows = []; notes = []
c1, n1 = solve(0x8031D000, 0x80324848, gx_sources(), R + '/build/port/gx_ident_all.tsv', R + '/build/port/gx_signal.tsv', 'GX', rows, notes)
c2, n2 = solve(0x80324848, 0x803279A8, gd_sources(), R + '/build/port/gx_ident_gd.tsv', None, 'GD', rows, notes)
with open(R + '/docs/port/gx_names.tsv', 'w') as fo:
    fo.write('address\tsize\tdtk_name\tname\tmethod\tnote\tlib\n')
    for r in rows: fo.write('%08X\t%d\t%s\t%s\t%s\t%s\t%s\n' % r)
    for a, (n, m, note, lib) in sorted(EXTRA.items()):
        fo.write('%08X\t%d\t%s\t%s\t%s\t%s\t%s\n' % (a, syms[a][1], syms[a][0], n, m, note, lib))
print('GX', dict(c1), 'of', n1)
print('GD', dict(c2), 'of', n2)
for label, na, filled, unequal in notes:
    print(label, 'anchors', na, 'order-filled', filled, 'segments with unequal counts', len(unequal), file=sys.stderr)
