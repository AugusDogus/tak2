# gxname.py - name the unnamed GX-range functions of main.dol.
#
# Evidence per function (from gxprobe.py, which runs the SDK's own GX code natively against a capturing FIFO):
#   - which fields of the GXData struct it writes (the struct layout of the 2004 SDK matches this DOL field for field:
#     the BP register id sits in the top byte of each shadow register, checked at the end of the probe)
#   - which BP register ids / XF addresses / CP registers it writes to the FIFO
#   - raw FIFO data writes (vertex submitters)
# Candidates come from the 2004 SDK sources (doldecomp/dolsdk2004, cloned to deps/dolsdk2004): per function, which __GXData fields
# it mentions, which BP ids and XF addresses it can emit. Scoring is explicit (see score()); anchors (functions the DOL
# already names) are hidden and re-identified to measure accuracy.
# usage: gxname.py [--probe build/port/gx_probe.json] [--validate]
import sys, os, re, json, collections

R = os.getcwd()
SRC = R + '/deps/dolsdk2004/src/gx/'
ORDER = ['GXInit', 'GXFifo', 'GXAttr', 'GXMisc', 'GXGeometry', 'GXFrameBuf', 'GXLight', 'GXTexture', 'GXBump', 'GXTev', 'GXPixel', 'GXDisplayList', 'GXTransform', 'GXPerf', 'GXDraw', 'GXSave']
GXD = '__GXData'


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', '', t, flags=re.S)
    return re.sub(r'//[^\n]*', '', t)


def parse_sources():
    fns = {}
    for f in ORDER:
        p = SRC + f + '.c'
        if not os.path.exists(p): continue
        t = strip_comments(open(p).read())
        for m in re.finditer(r'^(?:static\s+)?(?:inline\s+)?(?:asm\s+)?[A-Za-z_][\w\s\*]*?\b(\w+)\s*\(([^;{)]*(?:\([^)]*\)[^;{)]*)*)\)\s*\{', t, re.M):
            name = m.group(1)
            if name in ('if', 'while', 'for', 'switch', 'return', 'sizeof'): continue
            i = m.end(); depth = 1
            while depth and i < len(t):
                c = t[i]
                if c == '{': depth += 1
                elif c == '}': depth -= 1
                i += 1
            body = t[m.end():i]
            fns[name] = {'file': f, 'params': m.group(2).strip(), 'body': body, 'inline': 'inline' in t[m.start():m.start() + 40]}
    return fns


def layout():
    src = open(R + '/deps/dolsdk2004/src/gx/__gx.h').read()
    a = src.index('typedef struct __GXData_struct {'); b = src.index('} GXData;')
    sizes = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'f32': 4, 'GXBool': 1, 'GXAttrType': 4, 'GXPerf0': 4, 'GXPerf1': 4, 'GXTexRegion': 16, 'GXTlutRegion': 16}
    fields = []; off = 0
    for l in src[a:b].splitlines()[1:]:
        l = l.strip().rstrip(';')
        if not l: continue
        m = re.match(r'(\w+)\s*\*?\s*\(\*(\w+)\)\(.*\)$', l)
        if m: t, n, cnt, sz = 'ptr', m.group(2), 1, 4
        else:
            m = re.match(r'(\w+)\s+(\w+)(?:\[(\d+)\])?$', l)
            if not m: continue
            t, n, cnt = m.group(1), m.group(2), int(m.group(3) or 1); sz = sizes[t]
        al = min(sz, 4)
        off = (off + al - 1) // al * al
        fields.append((n, off, sz * cnt, 4 if t == 'GXTexRegion' or t == 'GXTlutRegion' else sz))
        off += sz * cnt
    return fields


FIELDS = layout()


def field_at(off):
    for n, o, sz, _e in FIELDS:
        if o <= off < o + sz: return n
    return '?'


def cand_features(fn):
    b = fn['body']
    mentioned = set(re.findall(r'__GXData->(\w+)', b))
    ras = len(re.findall(r'GX_WRITE_RAS_REG', b))
    xf = set()
    for m in re.finditer(r'GX_WRITE_XF_REG(?:_F|_2|_F_)?\(\s*(0x[0-9a-fA-F]+|\d+)', b):
        xf.add(int(m.group(1), 0) + 0x1000)
    for m in re.finditer(r'GX_WRITE_XF_REG[A-Z_]*\(\s*\w+', b):
        pass
    lits = set()
    for m in re.finditer(r'0x([0-9a-fA-F]{2})[0-9a-fA-F]{6}\b', b): lits.add(int(m.group(1), 16))
    for m in re.finditer(r'\(\s*(0x[0-9a-fA-F]{2}|\d+)\s*<<\s*24\)', b): lits.add(int(m.group(1), 0) & 0xff)
    mtx = 'GX_WRITE_MTX_ELEM' in b or 'MTX' in fn['params']
    counts = set()
    for m in re.finditer(r'0x([0-9a-fA-F]{1,2})0000\b', b):
        counts.add(int(m.group(1), 16) + 1)
    texaddr = '0x500' in b or '- 64' in b or 'DUALMTX' in b
    calls = set(re.findall(r'\b(\w+)\s*\(', b))
    return {'fields': mentioned, 'ras': ras, 'xf': xf, 'lits': lits, 'mtx': mtx, 'size': len(b), 'xfcounts': counts, 'texaddr': texaddr, 'calls': calls}


def closure(feats):
    # fold in what called GX functions touch (GXInit calls __GXInitGX, ...)
    for it in range(4):
        for n, c in feats.items():
            for cal in c['calls']:
                d = feats.get(cal)
                if d is None or cal == n: continue
                c['fields'] |= d['fields']; c['xf'] |= d['xf']; c['lits'] |= d['lits']; c['ras'] += d['ras']; c['mtx'] |= d['mtx']
                c['xfcounts'] |= d['xfcounts']; c['texaddr'] |= d['texaddr']


def load_probe(path):
    j = json.load(open(path))
    return j


def decode_fifo(seq):
    """seq: [(size,value)...] -> (bp_ids, xf_addrs, xf_counts, cp_regs, raw_sizes) ; tries to parse commands, else raw."""
    bp = []; xf = []; cp = []; raw = []
    i = 0
    n = len(seq)
    while i < n:
        sz, v = seq[i]
        if sz == 1 and v == 0x61 and i + 1 < n and seq[i + 1][0] == 4:
            bp.append(seq[i + 1][1] >> 24); i += 2
        elif sz == 1 and v == 0x10 and i + 1 < n and seq[i + 1][0] == 4:
            h = seq[i + 1][1]; cnt = (h >> 16) + 1; xf.append((h & 0xffff, cnt)); i += 2 + cnt
        elif sz == 1 and v == 0x08 and i + 1 < n:
            cp.append(seq[i + 1][1] & 0xff if seq[i + 1][0] == 1 else v); i += 3
        elif sz == 1 and v == 0:
            i += 1
        else:
            raw.append(sz); i += 1
    return bp, xf, cp, raw


def observed(rec):
    f = set(); bpids = set(); xfa = set(); xfl = set(); cps = set(); raw = collections.Counter(); hw = set()
    for s in rec['sigs']:
        for o in s['mem']: f.add(field_at(o))
        bp, xf, cp, rw = decode_fifo([tuple(x) for x in s['fifo']])
        bpids |= set(bp); xfa |= set(a + 0x1000 if False else a for a, c in xf); xfl |= set(xf); cps |= set(cp)
        raw[tuple(rw)] += s['n']
        for a, v in s['hw']: hw.add(a)
    return {'fields': f, 'bp': bpids, 'xf': xfa, 'xfload': xfl, 'cp': cps, 'raw': raw, 'hw': hw}


# id <-> field map from this DOL's gx struct (top byte of each shadow register)
ID2FIELD = {}


def score(obs, cand, fn):
    s = 0.0; why = []
    noise = {'bpSentNot', 'vNumNot', 'vNum', 'vLim', 'dirtyState', 'dirtyVAT', 'inDispList'}
    of = obs['fields'] - noise
    miss = of - cand['fields']
    # fields that are written through a local copy are still mentioned; allow array sub-names
    s -= 3 * len(miss)
    hit = of & cand['fields']
    s += 2 * len(hit)
    if cand['fields'] - noise:
        s -= 0.25 * len((cand['fields'] - noise) - of)
    for b in obs['bp']:
        fld = ID2FIELD.get(b)
        if (fld and fld in cand['fields']) or b in cand['lits']:
            s += 2; why.append('bp%02X' % b)
        elif cand['ras']:
            s -= 1
        else:
            s -= 3
    if obs['bp'] and not cand['ras']: s -= 3
    if cand['ras'] and not obs['bp'] and not obs['xf']: s -= 1
    for a in obs['xf']:
        if a in cand['xf'] or (cand['mtx'] and a < 0x1000):
            s += 2; why.append('xf%04X' % a)
        else:
            s -= 2
    for a, c in obs['xfload']:
        if c in cand['xfcounts']: s += 2; why.append('xfn%d' % c)
        elif cand['xfcounts']: s -= 2
        if a < 0x1000:
            tex = (0x78 <= a < 0x100) or a >= 0x500
            if tex == cand['texaddr']: s += 1.5
            else: s -= 1.5
    return s, hit, why


def main():
    ap = sys.argv[1:]
    probe = R + '/build/port/gx_probe.json'
    validate = '--validate' in ap
    if '--probe' in ap: probe = ap[ap.index('--probe') + 1]
    fns = parse_sources()
    feats = {n: cand_features(f) for n, f in fns.items() if not f['inline']}
    closure(feats)
    pr = load_probe(probe)
    # reconstruct ID2FIELD from the 2004 field list using shadow-register defaults is not possible statically; use the DOL dump
    idmap = json.load(open(R + '/build/port/gx_idmap.json')) if os.path.exists(R + '/build/port/gx_idmap.json') else {}
    ID2FIELD.update({int(k): v for k, v in idmap.items()})
    syms = {}
    for l in open(R + '/config/G2FE78/symbols.txt'):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);.*type:function', l)
        if m: syms[int(m.group(2), 16)] = m.group(1)
    rows = []
    for key, rec in pr.items():
        if key.startswith('inline'): continue
        a = int(key, 16)
        obs = observed(rec)
        sig = bool(obs['fields'] - {'bpSentNot', 'vNumNot', 'vNum', 'vLim', 'dirtyState', 'dirtyVAT', 'inDispList'} or obs['bp'] or obs['xf'] or obs['cp'])
        known = syms.get(a, '')
        known = '' if known.startswith('fn_') else known
        scored = []
        if sig:
            for n, c in feats.items():
                sc, hit, why = score(obs, c, fns[n])
                scored.append((sc, n, why))
            scored.sort(reverse=True)
        rows.append((a, known, rec, obs, sig, scored))
    ok = bad = 0
    out = []
    taken = collections.Counter()
    for a, known, rec, obs, sig, scored in sorted(rows):
        top = scored[:3]
        if sig and top:
            best = top[0]
            second = top[1][0] if len(top) > 1 else -99
            margin = best[0] - second
            conf = 'high' if margin >= 3 and best[0] >= 4 else ('medium' if best[0] >= 2 and margin >= 1 else 'low')
            guess = best[1]
        else:
            conf = 'none'; guess = ''; best = (0, '', [])
        if known and validate and sig:
            if guess == known: ok += 1
            else: bad += 1
            print('VALIDATE %08X %-24s -> %-24s %s score %.1f margin %.1f  alt %s' % (a, known, guess, conf, best[0], (best[0] - top[1][0]) if len(top) > 1 else 0, [t[1] for t in top[1:]]))
        out.append((a, known, guess, conf, best[0], [t[1] for t in top], sorted(obs['fields'])[:8], sorted(obs['bp']), sorted(obs['xf']), dict(obs['raw']), rec['calls']))
    if validate:
        print('anchors with signal: correct %d, wrong %d' % (ok, bad))
        return
    with open(R + '/build/port/gx_signal.tsv', 'w') as fo:
        fo.write('address\tdtk_name\tguess\tconfidence\tscore\talternatives\tfields_written\tbp_ids\txf_addrs\traw_fifo_writes\tcalls\n')
        for o in out:
            fo.write('%08X\t%s\t%s\t%s\t%.1f\t%s\t%s\t%s\t%s\t%s\t%d\n' % (o[0], o[1], o[2], o[3], o[4], ','.join(o[5][1:]), ','.join(o[6]), ','.join('%02X' % b for b in o[7]), ','.join('%04X' % x for x in o[8]), json.dumps({str(k): v for k, v in o[9].items()}), o[10]))
    print('wrote', len(out))


if __name__ == '__main__':
    main()
