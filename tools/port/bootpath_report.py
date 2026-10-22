# bootpath_report.py - turn the boot_trace.py call log into docs/port/boot_path.md, priority.tsv and boot_sdk_calls.tsv.
# usage (repo root): python3 tools/port/bootpath_report.py build/port/all.tsv
import sys, os, re, csv, collections, subprocess

R = os.getcwd()
rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[1])]   # step target name caller kind depth
rows = [(int(r[0]), int(r[1], 16), r[2], int(r[3], 16), r[4]) for r in rows]

# ---- symbols / sizes ----
fsize = {}
fname = {}
for l in open(R + '/config/G2FE78/symbols.txt'):
    m = re.match(r'(\S+) = \.[A-Za-z0-9.]+:0x([0-9A-Fa-f]+);(.*)', l)
    if not m: continue
    ad = int(m.group(2), 16)
    fname.setdefault(ad, m.group(1))
    if 'type:function' in m.group(3):
        sz = re.search(r'size:0x([0-9A-Fa-f]+)', m.group(3))
        fsize[ad] = int(sz.group(1), 16) if sz else 0

# ---- units (splits.txt) and their status (configure.py) ----
status_of_path = {}
for m in re.finditer(r'Object\((\w+), "((?:game|zlib)/[^"]+)"\)', open(R + '/configure.py').read()):
    status_of_path[m.group(2)] = m.group(1)
units = []   # (start, end, path, status)
cur = None
for l in open(R + '/config/G2FE78/splits.txt'):
    m = re.match(r'((?:game|zlib)/\S+):', l)
    if m: cur = m.group(1); continue
    m = re.match(r'\s+\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', l)
    if m and cur:
        units.append((int(m.group(1), 16), int(m.group(2), 16), cur, status_of_path.get(cur, 'Matching')))
        cur = None
units.sort()
import bisect
ustart = [u[0] for u in units]


def unit_of(a):
    i = bisect.bisect_right(ustart, a) - 1
    if i >= 0 and units[i][0] <= a < units[i][1]: return units[i]
    return None


# ---- decomp logs: Deferred notes ----
deferred = {}
logstat = {}
for f in ('address_order_log.tsv', 'address_order_log_b.tsv', 'address_order_log_c.tsv'):
    for l in open(R + '/docs/' + f):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 6 and c[0].startswith('fn_'):
            logstat[c[0]] = (c[2], c[3], c[5])
            if c[2] == 'Deferred': deferred[c[0]] = c[5]

# ---- csv subsystem of SDK/library targets ----
sub = {}
for row in csv.DictReader(open(R + '/tools/port/data/sdk_calls.csv')):
    sub[int(row['address'], 16)] = (row['subsystem'], row['best_guess'])

# Game ranges: CLAUDE.md says 0x800034A0-0x80188000 and 0x801B0000-0x80300000, but the application code (main, System, the
# pad/disk watchdog thread, ...) starts right after the AI driver ends (__AI_SRC_INIT, 0x801AA164+0x1E4 = 0x801AA348).
GAME = lambda a: 0x800034A0 <= a < 0x80188000 or 0x801AA348 <= a < 0x8030B54C
hle_targets = {}
if os.path.exists(R + '/build/port/hle_targets.tsv'):
    for l in open(R + '/build/port/hle_targets.tsv'):
        c = l.rstrip('\n').split('\t'); hle_targets[int(c[0], 16)] = c[1]


def classify(a):
    """-> (category, status, unit)"""
    u = unit_of(a)
    if u and u[2].startswith('zlib/'): return ('zlib', u[3], u[2])
    if GAME(a):
        if u: return ('game', u[3], u[2])
        return ('game', 'Not decompiled' + (' (deferred)' if fname.get(a, '') in deferred else ''), '')
    s = sub.get(a)
    if a < 0x80003500: return ('crt0', 'SN runtime / startup asm', '')
    if a in hle_targets: return ('sdk', 'SDK / replaced by a stub in this run', '')
    if s and s[0] in ('libc', 'math'): return (s[0], 'library (run natively / host libc)', '')
    return ('lib', 'library code that ran natively (libc/libm/MSL/SN runtime)', '')


# ---- cut points ----
cut = None
for r in rows:
    if r[3] == 0x80052FC0:
        cut = r[0]; break
assert cut, 'first frame marker (call from 0x80052FC0) not found'
first = collections.OrderedDict()
for r in rows:
    first.setdefault(r[1], r)

hdr = ['fn_%08X' % 0]
rec = []   # (seq, addr, name, caller, kind, phase, cat, status, unit, step)
seq = 0
for a, r in first.items():
    seq += 1
    cat, st, un = classify(a)
    nm = fname.get(a, 'fn_%08X' % a)
    rec.append((seq, a, nm, r[3], r[4], 'first-frame' if r[0] < cut else 'post-frame', cat, st, un, r[0]))

# SDK stubs actually called (from the ordered rows, counting)
callcount = collections.Counter()
ccount_first = collections.Counter()
for r in rows:
    callcount[r[1]] += 1
    if r[0] < cut: ccount_first[r[1]] += 1

outdir = R + '/docs/port'
os.makedirs(outdir, exist_ok=True)


def cnt(phase):
    c = collections.Counter()
    for x in rec:
        if x[5] == phase or phase == 'all':
            key = x[6] + ' / ' + (x[7] if x[6] == 'game' or x[6] == 'zlib' else 'n/a')
            c[key] += 1
    return c


# priority.tsv: game functions with no unit, in call order
with open(outdir + '/priority.tsv', 'w') as fo:
    fo.write('order\taddress\tfunction\tinstrs\tphase\tfirst_called_from\tcall_kind\tcalls_first_frame\tcalls_total\tnote\n')
    k = 0
    for x in rec:
        if x[6] == 'game' and x[7].startswith('Not decompiled'):
            k += 1
            nm = x[2]
            instrs = fsize.get(x[1], 0) // 4
            note = deferred.get(nm, '')
            if x[4] in ('blrl', 'bctrl'): note = ('virtual call target; ' + note).strip('; ')
            elif x[4] == 'tail' or x[4] == 'tail-ind': note = ('tail jump; ' + note).strip('; ')
            fo.write('%d\t%08X\t%s\t%d\t%s\t%08X\t%s\t%d\t%d\t%s\n' % (k, x[1], nm, instrs, x[5], x[3], x[4], ccount_first[x[1]], callcount[x[1]], note))

# SDK calls list
sdk_rows = [x for x in rec if x[6] in ('sdk',)]
with open(outdir + '/boot_sdk_calls.tsv', 'w') as fo:
    fo.write('address\tname\tsubsystem_guess\tphase\tcalls_first_frame\tcalls_total\tfirst_called_from\n')
    for x in sdk_rows:
        s = sub.get(x[1], ('', ''))
        fo.write('%08X\t%s\t%s\t%s\t%d\t%d\t%08X\n' % (x[1], x[2], s[0], x[5], ccount_first[x[1]], callcount[x[1]], x[3]))

# boot_path.md
tot = len(rec)
ff = [x for x in rec if x[5] == 'first-frame']
pf = [x for x in rec if x[5] == 'post-frame']


def table(lst):
    out = ['| # | address | function | called from | how | class | status | unit |', '|---:|---|---|---|---|---|---|---|']
    for x in lst:
        out.append('| %d | %08X | %s | %08X | %s | %s | %s | %s |' % (x[0], x[1], x[2], x[3], x[4], x[6], x[7], x[8]))
    return '\n'.join(out)


def summary(lst):
    c = collections.Counter()
    for x in lst:
        if x[6] in ('game', 'zlib'):
            c[(x[6], x[7].split(' (')[0])] += 1
        else:
            c[(x[6], '')] += 1
    return c


with open(outdir + '/boot_path.md', 'w') as fo:
    fo.write('# Tak 2 boot path: startup to the first rendered frame\n\n')
    fo.write('Generated by `tools/port/boot_trace.py` + `tools/port/bootpath_report.py` (2026-10-03, branch `port`, based on `first-build` @ %s).\n\n' % subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], capture_output=True, text=True).stdout.strip())
    fo.write('## Method\n\n')
    fo.write('The original `main.dol` is executed from its entry point (`fn_80003100`, SN crt0) in a PowerPC interpreter (`tools/port/dolemu.py`, '
             'a whole-program interpreter written for this task; the matching-side `tools/match/ppcemu.py` only runs single functions). '
             'Every `bl`, `bctrl`, `blrl` and tail `b` into a function start is recorded, so virtual calls are followed through the real vtables, '
             'not guessed. The Dolphin SDK is replaced by high-level stubs (`tools/port/hle.py`): OS threads/mutexes/message queues, tick clock, '
             'VI retrace + post-retrace callback, DVD (reads the real files from the disc image FST), GX draw-sync token; every other SDK/GX/AX/AR/PAD/CARD '
             'entry point is a recording stub returning 0. libc/libm/zlib run natively.\n\n')
    fo.write('**First rendered frame** is defined as the return of the first `fn_80299188` (the per-frame render/present routine, which ends in the frame swap `fn_802B328C`) '
             'inside the intro-logo loop of `fn_80052EAC` (call site 0x80052FB8; the marker is the next instruction, call site 0x80052FC0, at emulated step %d). '
             'Everything first seen before that step is `first-frame`; functions first seen later up to the end of the run are `post-frame` (they are listed because the decomp agents need them next: '
             'Game construction, `Game::Init/Start`, the main loop).\n\n' % cut)
    fo.write('## What this does and does not prove\n\n')
    fo.write('- It is ONE execution, not a call-graph closure: functions on branches this run did not take (error paths, other languages, other boot flags) are absent. '
             'Treat `priority.tsv` as the must-have set for this path, not all of the boot code.\n')
    fo.write('- The SDK is stubbed, so the run is only as faithful as the stubs: controller input is zero, no memory card, no audio, GX draws are no-ops. '
             'Where a stub returned a wrong value the path could differ from real hardware; the known deviations are listed in the last section.\n')
    fo.write('- Game code ranges used for the Matching/Equivalent/not-decompiled split: 0x800034A0-0x80188000 and **0x801AA348**-0x8030B54C. CLAUDE.md gives 0x801B0000 as the start of the second range, but the application code (`main` fn_801AC710, `fn_801AC900` system init, the pad/disk watchdog thread fn_801AC9EC, the System constructor fn_801AB7C4, ...) begins right after the AI driver ends (__AI_SRC_INIT ends at 0x801AA348), so about 30 boot-path functions the research CSV counted as SDK are game code that nobody has attempted (the decomp logs start at 0x801B0000 / fn_801BD8DC). The upper end 0x8030B54C comes from ../tak2-port-research/report.md. '
             '"Matching"/"Equivalent" come from the units registered in configure.py/splits.txt at the base commit (a function inside a multi-function unit takes its unit status); '
             '"Not decompiled" means no unit exists yet (the three logs\' `Deferred` rows are flagged).\n\n')
    c1, c2 = summary(ff), summary(pf)
    fo.write('## Summary\n\n| class | first-frame | post-frame |\n|---|---:|---:|\n')
    keys = sorted(set(c1) | set(c2))
    for k in keys:
        fo.write('| %s%s | %d | %d |\n' % (k[0], (' - ' + k[1]) if k[1] else '', c1.get(k, 0), c2.get(k, 0)))
    fo.write('| **total distinct functions** | **%d** | **%d** |\n\n' % (len(ff), len(pf)))
    nd = [x for x in rec if x[6] == 'game' and x[7].startswith('Not decompiled')]
    nd1 = [x for x in nd if x[5] == 'first-frame']
    fo.write('Not-yet-decompiled game functions on this path: **%d** before the first frame, **%d** after (see `priority.tsv`, in call order).\n\n' % (len(nd1), len(nd) - len(nd1)))
    ms = [(0x80003100, 'crt0 entry (fn_80003100)'), (0x801AC710, 'main(argc, argv)'), (0x801AC900, 'system init: OSInit/DVDInit/VIInit/PADInit/CARDInit/ARInit, creates the pad/disk watchdog thread'),
          (0x80052EAC, 'front-end boot (fonts, icon, settings, intro-logo loop)'), (0x80299188, 'first call of the per-frame render/present routine (logo loop)'),
          (0x8003C2E8, 'title/front-end Game object constructor'), (0x8003C968, 'title screen frame (state machine: logo/copyright/menu)'),
          (0x801ABE04, 'Game main loop entry'), (0x80053388, 'game mode switch (1 title, 2 game, 4 movies)'), (0x8003CA9C, 'mode 2 object constructor (0x46A08 bytes: the in-game world)')]
    fo.write('## Timeline (emulated instruction counts)\n\n| step | event |\n|---:|---|\n')
    for a, txt in ms:
        if a in first: fo.write('| %d | %s (%08X) |\n' % (first[a][0], txt, a))
    fo.write('| %d | **first rendered frame (cut used for `first-frame`)** |\n' % cut)
    fo.write('| %d | end of this trace |\n\n' % rows[-1][0])
    fo.write('No `.bik` file is opened and no Bink function runs anywhere in this trace; the movie path is mode 4 of `fn_80053388` (BinkLogo/avlogo/THQ/Nick logos, intro), which this run does not reach. See plan.md for what that means for the first screen.\n\n')
    fo.write('## Thread structure seen\n\n')
    fo.write('- main thread (`fn_801AC710` = `main(argc, argv)`) -> `fn_801AC900` (OSInit/DVDInit/VIInit/PADInit/CARDInit/ARInit, game heap on top of the VM region at 0x7E000000, creates the pad/disk watchdog thread `fn_801AC9EC`, prio 1) -> game `System` init -> `fn_80052EAC` (front-end boot).\n')
    fo.write('- `fn_80055868` creates the streaming thread (`fn_80055B00`, prio 14) and the HUD thread (`fn_80053DDC`, prio 3).\n\n')
    fo.write('## First-frame path (call order of first appearance)\n\n')
    fo.write(table(ff) + '\n\n')
    fo.write('## After the first frame (through Game construction, Init/Start and the main loop entry)\n\n')
    fo.write(table(pf) + '\n\n')
    fo.write('''## Known deviations of the stubbed environment

- Controller: `PADRead` is a recording stub (all-zero input, no status written). The pad thread loop still runs.
- GX: every GX entry point is a no-op except the draw-sync token (`GXSetDrawSync`/`GXReadDrawSync`, with a one-read GPU lag); `GXInit` returns 0 rather than a FIFO object, `GXGetTexBufferSize` returns 0. Nothing is rasterised, so the trace shows what the game submits, not what it looks like.
- Timing: `OSGetTime` advances 200000 ticks (about 5 ms) per call and every `VIWaitForRetrace` with no other runnable thread is one vblank (the game's post-retrace callback is run). Threads are cooperative: a thread runs until it blocks, except that waking a higher-priority thread preempts at once.
- DVD: `DVDConvertPathToEntrynum`/`DVDFastOpen`/`DVDReadAsyncPrio`/`DVDReadPrio` read the real disc image; completion callbacks run deferred and never nested. Paths the game probes that are not on the disc return -1 (the game tries `DATA_GCN/...` first, then `DATA/...`; most `.dbl` files come out of `DBUS/preload.dbu` instead, which is read in one 2.6 MB read).
- `fn_80196E34` (`sc; blr`, an SN debugger call) is a no-op.
- Run length: the trace stops after 80,000,000 emulated instructions (about 690 vblanks) with the game inside its real main loop (title/front-end state machine, `fn_8003CC08` -> `fn_801AB854` ...); it is a time cut, not a crash. An earlier version of this trace ended in the shutdown path after a few frames; the cause was in the harness, not the game: the research CSV (sdk_calls.csv) classifies 0x801AA348-0x801B0000 as SDK because CLAUDE.md puts the game range start at 0x801B0000, so `boot_trace.py` stubbed `fn_801ABE04` (the Game main loop) and its neighbours (`main` is `fn_801AC710`, `System` init `fn_801AC900`, the Game constructor/`Run` family `fn_801AB7C4`..`fn_801AEE5C`) as returning 0. That range is application code and is now excluded from stubbing.
- The game keeps a 12 MB heap in a virtual-memory region at 0x7E000000 (Dolphin SDK VM style, ARAM-backed; set up via `fn_803279A8`/`fn_80327F9C`). The interpreter maps it as plain RAM. A port needs the same region as ordinary host memory (see memory-model.md).
''')
print('wrote', outdir, 'rec', tot, 'first-frame', len(ff), 'post', len(pf), 'not decompiled', len(nd), len(nd1), 'cut step', cut)
