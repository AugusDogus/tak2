# aurora_cov.py - which SDK functions on the boot path does Aurora provide? Reads docs/port/boot_sdk_calls.tsv (from bootpath_report.py),
# docs/port/aurora_symbols.txt (nm of the Aurora libs built on this Mac), the research CSV (best guesses) and dtk names.
import csv, re, sys, os, collections
sys.path.insert(0, os.path.dirname(__file__))
import hle
R = os.getcwd()
aur = set(l.strip() for l in open(R + '/docs/port/aurora_symbols.txt'))
guess = {}
for row in csv.DictReader(open(R + '/tools/port/data/sdk_calls.csv')):
    a = int(row['address'], 16)
    g = row['best_guess'].strip()
    guess[a] = (row['subsystem'], g, row['confidence'])
gxnames = {}
if os.path.exists(R + '/docs/port/gx_names.tsv'):
    for l in list(open(R + '/docs/port/gx_names.tsv'))[1:]:
        c = l.rstrip('\n').split('\t')
        if c[4] in ('diff-exact', 'diff+order', 'order', 'dtk', 'signal', 'asm', 'manual') and c[3]: gxnames[int(c[0], 16)] = (c[3], c[4])
rows = []
for l in list(open(R + '/docs/port/boot_sdk_calls.tsv'))[1:]:
    c = l.rstrip('\n').split('\t')
    rows.append(c)
out = []
cnt = collections.Counter()
for c in rows:
    a = int(c[0], 16); name = c[1]
    sub, g, conf = guess.get(a, ('', '', ''))
    if a in hle.EXTRA_NAMES: name = hle.EXTRA_NAMES[a]; g = name; conf = 'source comment'
    ident = name if not name.startswith('fn_') else (g if re.match(r'^[A-Za-z_]\w+$', g) and conf == 'source comment' else '')
    method = ''
    if not ident and a in gxnames: ident, method = gxnames[a]
    if not sub:
        # address-range guess for functions the research CSV did not list
        if 0x8031D000 <= a < 0x8032A000: sub = 'GX(range)'
        elif 0x8030E338 <= a < 0x80317000: sub = 'AR/ARQ(range)'
        elif 0x80317000 <= a < 0x8031D000: sub = 'CARD(range)'
        elif 0x8019 <= (a >> 16) < 0x801B: sub = 'OS/VI/DVD/PAD(range)'
        else: sub = 'other'
    if ident:
        prov = 'yes' if (ident in aur or 'C_' + ident in aur or 'PS' + ident in aur) else 'no'   # MTX* are macros for PSMTX*/C_MTX*
    else:
        prov = 'unidentified'
    out.append((c[0], name, ident, sub, prov, c[3], c[4], c[5], method or guess.get(a, ('', g if (a in guess) else '', ''))[1][:60]))
    cnt[(sub.split('(')[0], prov)] += 1
with open(R + '/docs/port/aurora_coverage.tsv', 'w') as fo:
    fo.write('address\tdtk_name\tidentified_as\tsubsystem\taurora_provides\tphase\tcalls_first_frame\tcalls_total\tresearch_note\n')
    for o in out: fo.write('\t'.join(str(x) for x in o) + '\n')
tot = collections.Counter(p for *_, p, _a, _b, _c, _d in [(o[0], o[4], 0, 0, 0, 0) for o in out])
print('boot-path SDK functions:', len(out))
for k, v in sorted(cnt.items()): print(k, v)
