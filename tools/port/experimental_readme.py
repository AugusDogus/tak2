#!/usr/bin/env python3
# experimental_readme.py: build/port/experimental/README.md from the experimental build's measured results (build/port/experimental_build.json,
# build/port/experimental_build.log, the last opening run's log).
import os, json, re, time, subprocess
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
E = os.environ.get('EXP_DIR', R + '/build/port/experimental')   # write into the work folder before publish_dir switches it in
j = json.load(open(R + '/build/port/experimental_build.json'))
last = j['last']; enabled = j['enabled']; disabled = j['disabled']
log = open(R + '/build/port/experimental_build.log').read()
out = open(last['dir'] + '/log.txt', errors='replace').read() if os.path.exists(last['dir'] + '/log.txt') else ''
commit = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], cwd=R, capture_output=True, text=True).stdout.strip()
opens = re.findall(r'^\[gate\] open f(\d+) ax \d+ (\S+\.dbu)', out, re.M)
levels = []
for f, n in opens:
    if not levels or levels[-1][1] != n: levels.append((int(f), n))
movies = re.findall(r'^\[movie\] done \S+/(\S+)\.bik presented (\d+) of (\d+)', out, re.M)
lines = ['# Tak 2 port - EXPERIMENTAL build (decompiled code running natively)', '',
         'Built %s from commit %s. Separate from `build/port/stable/` (which runs with native overrides OFF and passed the release gate).' % (time.strftime('%Y-%m-%d %H:%M'), commit), '',
         ] + ([open(R + '/docs/port/experimental_notes.md').read().rstrip('\n'), ''] if os.path.exists(R + '/docs/port/experimental_notes.md') else []) + [
         '## What it is', '',
         'The same emulator/port binary as stable, started with native overrides ON: **%d game functions run as host-compiled code built from the decompilation** instead of the interpreted original.' % last['active'],
         'Each of them was verified live: the native version ran inside the game against the original on the same inputs and matched on at least 12 calls (strict comparison: RAM, result, every callee call and argument), on a binary whose conversion of that function is the current one. Everything else still runs the original PowerPC code in the interpreter.', '',
         'It includes the save-state fixes (instant loads with the correct first picture, no audio click).', '',
         '## How to run', '',
         '```', './tak2 --dol <main.dol> --env env --iso <the disc image> --overrides --fps', '```', '',
         '`runtime/overrides_enabled.txt` lists the native functions; `runtime/overrides_disabled.txt` the ones kept off. With `--fps`, the corner shows the frame rate and **"decomp: N functions on, M native calls this frame"**, so you can see the decompiled code running.', '',
         '## What it gets through (measured)', '',
         'Tested once on the release gate\'s opening route under real-clock, human-paced conditions (boot, logo movies, intro, title, menu, New Adventure, tutorial, first dream world), muted, memory card on:', '',
         '- result: **%s** (%s frames of %d, %s)' % ('reached control in the first dream world' if last['ok'] else 'did NOT reach the end of the route', last['frames'], 16500, ('halt: ' + last['halt']) if last['halt'] else 'no halt'),
         '- level files loaded on the way: %s' % (', '.join('%s (f%d)' % (n, f) for f, n in levels) or '-'),
         '- movies played: %s' % (', '.join('%s %s/%s' % m for m in movies) or '-'),
         '- Tak moved under input in the first dream world: %s' % last['moved'], '',
         'Not tested with overrides on: the rest of the game (later levels, Dinky Games, Extras, saving to the memory card), the full release gate, 16:9. Expect problems there; a function that matched on its verified calls can still differ on inputs it was never given.', '',
         '## What was disabled to get here', '']
import datetime as _dt
today = time.strftime('%Y-%m-%d')
bo = [l[2:].strip() for l in open(R + '/docs/port/bad_overrides.md') if l.startswith('- ') and today in l]
seen = set(); rows = []
for l in bo:
    m = re.match(r'([0-9A-Fa-f]{8})(?:\s*\+\s*([0-9A-Fa-f]{8}))?\S*\s*(.*)', l)
    if not m: continue
    a = m.group(1).upper()
    if a in seen: continue
    seen.add(a); why = re.sub(r'\s*\(?(?:tools/port/\S+\s*)?20\d\d-\d\d-\d\d\)?\.?$', '', m.group(3)).strip(' :;')
    rows.append('- `fn_%s`%s: %s' % (a, (' + `fn_%s`' % m.group(2).upper()) if m.group(2) else '', why[:260]))
if rows:
    lines.append('Kept off: functions that made the opening halt, crash or behave differently from the original. Each was found today by bisection (delta debugging over the enabled list), a crash backtrace, the void-result detector (TAK2_VOIDRET), the cross-unit prototype audit (tools/port/proto_asm.py) or the overrides ON vs OFF comparison (tools/port/ov_compare.py), and is reported to the decomp fixer with the failing input (docs/for_port.md):')
    lines.append('')
    lines += rows
else:
    lines.append('Nothing: the opening ran with every verified function on.')
ovc = R + '/build/port/experimental_ovc.json'   # deterministic ON vs OFF comparisons of this list (tools/port/ov_compare.py), written by the build script
if os.path.exists(ovc):
    lines += ['', '## Checked against the original on the same input', '',
              'Each recorded input below was replayed twice with a deterministic clock, once with these overrides and once with the original code only, and',
              'compared frame by frame: Tak\'s position, the level files loaded, the picture (48-cell means) and the audio counters.', '']
    for t in json.load(open(ovc)):
        lines.append('- %s, %d frames: %s' % (t['tape'], t['frames'], 'identical' if t['pass'] else 'FIRST DIFFERENCE ' + t['first']))
lines += ['', 'The bisection log is in the repository at build/port/experimental_build.log (not part of this folder).', '']
open(E + '/README.md', 'w').write('\n'.join(lines))
print('README written: %d functions, %d disabled, ok=%s' % (last['active'], len(disabled), last['ok']))
