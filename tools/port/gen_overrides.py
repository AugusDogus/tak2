# gen_overrides.py - turn decompiled functions into host-built overrides for the C++ runtime.
# For each FN: tools/port/gmtest/xform.py makes the guest-memory version (unit/stubs/invoke), then everything is renamed so
# several functions can live in one library (host_fn_XXXXXXXX), callee stubs are merged, and overrides.cpp registers each
# function at its guest address. usage: gen_overrides.py [FN ...]   (default: the 11 functions verified by gmtest)
import sys, os, re, json, subprocess, shutil
R = os.getcwd()
DEFAULT = ['fn_8000FBA0', 'fn_80052DA4', 'fn_80055420', 'fn_8003C8D8', 'fn_8003C968', 'fn_8003C2E8', 'fn_80053F78', 'fn_801BF868', 'fn_801B9AC8', 'fn_801C33E8', 'fn_80070FA0']
OVERRIDE = {'fn_801C33E8', 'fn_801B9AC8', 'fn_80070FA0'}
args = sys.argv[1:]
if args and args[0] == '--list':   # --list FILE: one function per line (e.g. the ok rows of build/port/hybrid_scan.tsv)
    fns = [l.split('\t')[0].strip() for l in open(args[1]) if l.strip() and (len(l.split('\t')) < 2 or l.split('\t')[1].strip() == 'ok')]
else:
    fns = args or DEFAULT
GLUE = {'CARDInit', 'PADInit', 'VIFlush', 'VIInit'} | set(re.findall(r'extern "C" [\w\*\s]+? ([A-Z]\w+)\(', open(R + '/runtime/src/gm_glue.cpp').read()))
out = R + '/runtime/generated'
# The scan (tools/port/hybrid_scan.py / rescan_list.py) already ran xform for every listed unit and left build/port/gm/FN/{unit,stubs,invoke}.cpp + meta.json;
# those are reused (--list). xform is re-run only for the hand-written overrides and for units without a meta.json. A unit whose xform fails is SKIPPED with a
# message, never the whole generation (2026-10-06: one failing unit emptied runtime/generated, cmake then dropped the override library and every chain
# copied a stale binary). The output directory is replaced only after every unit is in.
metas = {}; skipped = []
for fn in list(fns):
    d = R + '/build/port/gm/%s' % fn
    if fn in OVERRIDE or not os.path.exists(d + '/meta.json') or not args or args[0] != '--list':
        cmd = ['python3', R + '/tools/port/gmtest/xform.py', fn]
        if fn in OVERRIDE: cmd += ['--override', R + '/tools/port/gmtest/overrides/%s.cpp' % fn]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode: skipped.append((fn, (r.stderr.strip().splitlines() or ['?'])[-1][:120])); fns.remove(fn); continue
    try: metas[fn] = json.load(open(d + '/meta.json'))
    except (OSError, ValueError) as e: skipped.append((fn, 'no meta: %s' % e)); fns.remove(fn)
for fn, why in skipped: print('skipped', fn, why)
if not fns: raise SystemExit('no units to generate')
os.makedirs(out, exist_ok=True)
def put(path, text):   # write only when the content changed, so ninja recompiles only the units that changed (a full regeneration used to touch 16k files)
    try:
        if open(path).read() == text: return
    except OSError: pass
    open(path, 'w').write(text)
wanted = set()
# callee signature conflicts: two units may declare the same callee with different parameter/return classes (int vs pointer, void vs int ...). Each distinct signature gets
# its own stub name (fn_X for the first, fn_X_s1, fn_X_s2 ... for the others) and the unit that uses a variant is compiled with the callee renamed; all of them call the same guest address.
variants = {}   # callee -> {sigkey: index}
rename = {}     # fn -> {callee: new name}
for fn in fns:
    rename[fn] = {}
    for c, v in metas[fn]['callees'].items():
        # an SDK function called by name (PADRead, CARDUnmount ...) is reached through a guest-call stub like any fn_X; the shell links its own host
        # implementation under the same name, so the stub and the unit's references are renamed gm_sdk_<Name> (the hand-written glue names stay)
        if not c.startswith('fn_') and c[:1].isupper() and c not in GLUE: rename[fn][c] = 'gm_sdk_' + c; continue
        key = (v['ret'].replace(' ', ''), tuple(v['classes']))
        vs = variants.setdefault(c, {})
        if key not in vs: vs[key] = len(vs)
        if vs[key] > 0: rename[fn][c] = '%s_s%d' % (rename[fn].get(c, c), vs[key])
nvar = sum(1 for c, vs in variants.items() if len(vs) > 1)
print('callees with more than one signature: %d (stub variants)' % nvar)
def apply_rename(fn, text):
    for c, nn in rename[fn].items(): text = re.sub(r'\b' + c + r'\b', nn, text)
    return text
names = set(fns)
# Only a unit's OWN function is renamed (host_fn_X). Calls between overridden functions go through the stubs (gm_call -> the guest address -> the override hook), exactly
# like any guest call: a direct host-to-host call would hand a guest address to a function that expects a host pointer (the decompiled prototypes disagree on pointer vs int).
ren_for = lambda fn: (lambda t: re.sub(r'\b' + fn + r'\b', 'host_' + fn, t))
stub_defs = {}
# A callee prototype with a BY-VALUE cell parameter (`int fn_802C1648_s1(S32, void*, Vec3f*)`) passes the cell's raw big-endian bytes, while the
# stub is defined with the plain type (`int a0`): both are extern "C", so nothing catches the mismatch and the guest got a byte-swapped value
# (fn_8016A7B4 handed a swapped handle to fn_802C1648: halts in three levels of the 3433 publish, 2026-10-12). Prototypes get the plain type;
# the call then converts the cell to its value. The unit's own definition keeps its types (its invoke bridge declares the same ones).
_CELL_PLAIN = {'S32': 'int', 'U32': 'unsigned', 'F32': 'float', 'S16': 'short', 'U16': 'unsigned short', 'S8': 'signed char', 'U8': 'unsigned char', 'F64': 'double'}
def plain_cell_params(t):
    def fix_params(m):
        parts = [x for x in re.split(r',(?![^()<>]*[)>])', m.group(2))]
        out = []
        for x in parts:
            mm = re.match(r'^(\s*)(const\s+)?(S32|U32|F32|S16|U16|S8|U8|F64)(\s+\w+)?(\s*)$', x)
            out.append((mm.group(1) + (mm.group(2) or '') + _CELL_PLAIN[mm.group(3)] + (mm.group(4) or '') + mm.group(5)) if mm else x)
        return m.group(1) + ','.join(out) + m.group(3)
    return re.sub(r'(\bfn_[0-9A-F]{8}(?:_s\d+)?\s*\()([^;{}()]*)(\)\s*;)', fix_params, t)
def plain_cell_defs(t):
    """the same rewrite on stub DEFINITIONS (`extern "C" void fn_8013DBD8_s2(char* a0, char* a1, U32 a2) {`): stub variants were grouped with S32 and
    int as one signature, so a stub could keep U32 while another unit's prototype said unsigned (or the reverse) - plain types everywhere"""
    def fix(m):
        out = []
        for x in re.split(r',(?![^()<>]*[)>])', m.group(2)):
            mm = re.match(r'^(\s*)(const\s+)?(S32|U32|F32|S16|U16|S8|U8|F64)(\s+\w+)?(\s*)$', x)
            out.append((mm.group(1) + (mm.group(2) or '') + _CELL_PLAIN[mm.group(3)] + (mm.group(4) or '') + mm.group(5)) if mm else x)
        return m.group(1) + ','.join(out) + m.group(3)
    return re.sub(r'(\bfn_[0-9A-F]{8}(?:_s\d+)?\s*\()([^;{}()]*)(\)\s*\{)', fix, t)
for fn in fns:
    d = R + '/build/port/gm/' + fn
    ren = ren_for(fn)
    ut = apply_rename(fn, ren(open(d + '/unit.cpp').read()))
    if rename[fn]:   # a callee declared by a header keeps its name there: declare the variant stub name explicitly (the unit's own declaration types)
        decls = ''.join('extern "C" %s %s(%s);\n' % (metas[fn]['callees'][c]['ret'], nn, ', '.join(metas[fn]['callees'][c]['params'])) for c, nn in rename[fn].items() if c in metas[fn]['callees'])
        # placed right before the unit's function definition: every type the callee prototypes mention is declared by then
        m = re.search(r'(?m)^[^\n]*\bhost_%s\s*\([^;{]*\{' % fn, ut)
        ut = (ut[:m.start()] + decls + ut[m.start():]) if m else ut.replace('#include "gm.h"\n', '#include "gm.h"\n' + decls, 1)
    ut = plain_cell_params(ut)
    put('%s/%s_unit.cpp' % (out, fn), ut)
    inv = ren(open(d + '/invoke.cpp').read()).replace('gm_invoke', 'gm_invoke_' + fn)
    put('%s/%s_invoke.cpp' % (out, fn), inv)
    wanted.add('%s_unit.cpp' % fn); wanted.add('%s_invoke.cpp' % fn)
    st = plain_cell_defs(apply_rename(fn, open(d + '/stubs.cpp').read()))   # stub definitions take plain types too: both sides of every extern "C" call agree
    for m in re.finditer(r'extern "C" [^\n]*? ((?:fn_[0-9A-F]{8}|gm_sdk_[A-Z][A-Za-z0-9]+|[A-Z][A-Za-z0-9]+)(?:_s\d+)?)\(.*?\n\}\n', st, re.S):
        if not m.group(1).startswith('fn_') and m.group(1) in GLUE: continue   # SDK stubs written by hand in runtime/src/gm_glue.cpp
        stub_defs.setdefault(m.group(1), m.group(0))
put(out + '/stubs.cpp', '#include "gm.h"\n' + '\n'.join(stub_defs.values()) + '\n')
reg = ['#include "gm.h"', '#include "ppc.h"', '#include "gm_rec.h"', '#include <vector>', '#include <utility>', '']
for fn in fns: reg.append('extern GmRet gm_invoke_%s(const u32*, const double*);' % fn)
reg += ['', 'void install_host_overrides(Cpu& cpu) {', '    auto mk = [](GmRet (*f)(const u32*, const double*), int kind) {',
        '        return [f, kind](Cpu& e) -> HleRet {',
        '            u32 ii[16]; double ff[8];',
        '            for (int k = 0; k < 8; k++) { ii[k] = e.r[3 + k]; ff[k] = e.f[1 + k]; ii[8 + k] = e.mem.rd32(e.r[1] + 8 + 4 * k); }',
        '            gm_last_reset();',
        '            GmRet r = f(ii, ff);',
        '            if (kind == 1) return HleRet{true, r.r3};',
        '            if (kind == 0) { bool any; u32 v = gm_last_r3(&any); if (any) e.r[3] = v; }   // a void function that ends in a call leaves the callee result in r3 (tail forwarding)',
        '            if (kind == 2) { e.f[1] = r.f1; return HleRet{false, 0}; }',
        '            return HleRet{false, 0};',
        '        };', '    };']
for fn in fns:
    k = {'int': 1, 'ptr': 1, 'float': 2, 'void': 0}[metas[fn]['ret_class']]
    reg.append('    cpu.set_hle(0x%s, mk(gm_invoke_%s, %d));' % (fn[3:], fn, k))
reg.append('}')
reg.append('std::vector<std::pair<unsigned, int>> host_override_kinds() { return {' + ', '.join('{0x%s, %d}' % (fn[3:], {'int': 1, 'ptr': 1, 'float': 2, 'void': 0}[metas[fn]['ret_class']]) for fn in fns) + '}; }')
reg.append('std::vector<unsigned> host_override_addrs() { return {' + ', '.join('0x' + fn[3:] for fn in fns) + '}; }')
put(out + '/overrides.cpp', '\n'.join(reg) + '\n')
for f in os.listdir(out):   # units no longer in the list
    if f.endswith('.cpp') and f not in wanted and f not in ('stubs.cpp', 'overrides.cpp'): os.remove(out + '/' + f)
print('generated', len(fns), 'overrides,', len(stub_defs), 'callee stubs into', out)
