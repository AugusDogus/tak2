#!/usr/bin/env python3
# fixer_requests.py: from build/port/verify_state.tsv (cumulative live-verification state) write docs/for_port.md: every function whose host (native)
# version disagreed with the original in the live game, grouped by cause, with the failing call's arguments the verifier recorded, so the FIXER
# (decomp side) can reproduce it. Functions are listed by address with their unit file.
import os, re, collections, time
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
rows = []
for l in open(R + '/build/port/verify_state.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 4 and int(p[3]) == 1: rows.append((p[0], int(p[1]), int(p[2]), p[4] if len(p) > 4 else ''))
def cause(why):
    if why.startswith('probe: '): return 'PROBE-DRIVEN call (sandboxed, inputs = a reached sibling/caller\'s entry registers; the original completed on them): ' + cause(why[7:])
    if 'host version crashed' in why or 'host version hung' in why or 'crashed or hung' in why: return 'host version crashed or hung (garbage pointer, infinite loop): the conversion reads something the original does not'
    if 'bad read' in why or 'bad write' in why: return 'host version touched unmapped memory (bad read / bad write)'
    if 'f1 orig' in why and why.startswith('0 bytes'): return 'float result differs (beyond 1e-5 relative)'
    if 'bytes differ' in why: return 'RAM differs after the call (not float noise)'
    if 'callee call count' in why: return 'different callee calls (not explained by inlining: an HLE/SDK callee differs)'
    if 'target orig' in why: return 'calls a different function'
    if 'arg r' in why: return 'passes a different integer argument to a callee'
    if 'float arg' in why: return 'passes a different float argument to a callee (beyond 1e-5 relative)'
    if 'did not return' in why: return 'original did not return'
    if 'unimplemented opcode' in why: return 'interpreter: unimplemented opcode inside the original'
    return 'other'
groups = collections.defaultdict(list)
for a, ps, cs, why in rows: groups[cause(why)].append((a, ps, cs, why))
out = ['# Functions whose native version failed live verification (for the FIXER)', '', 'Generated %s by tools/port/fixer_requests.py from build/port/verify_state.tsv. "Verified" = native == original on >= 12 live calls (RAM, result, callee calls). A failure here is one call where they differed; the arguments are the entry registers of that call (r3.. and f1/f2). Reproduce with the level/menu save states under build/port/states (tools/port/verify_states.sh ROUTE with TAK2_VERIFY_ONLY=ADDR) or with tools/match/ppcdiff.py on the unit.' % time.strftime('%Y-%m-%d %H:%M'), '',
       '| cause | functions |', '|---|---|']
for k in sorted(groups, key=lambda k: -len(groups[k])): out.append('| %s | %d |' % (k, len(groups[k])))
out.append('')
for k in sorted(groups, key=lambda k: -len(groups[k])):
    out.append('## %s (%d)' % (k, len(groups[k]))); out.append('')
    for a, ps, cs, why in sorted(groups[k]):
        out.append('- `fn_%s` (src/game/fn_%s.cpp): %d of %d calls passed before the failure; %s' % (a, a, ps, cs, why.replace('|', '/')))
    out.append('')
import glob as _g   # persistent sections from the other checks (static audits, ON vs OFF runs): docs/port/for_port_extra/*.md, appended as they are
for _p in sorted(_g.glob(R + '/docs/port/for_port_extra/*.md')): out += ['', open(_p).read().rstrip('\n')]
open(R + '/docs/for_port.md', 'w').write('\n'.join(out))
print('for_port.md: %d functions in %d causes' % (len(rows), len(groups)))
