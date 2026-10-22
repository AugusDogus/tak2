#!/usr/bin/env python3
# hybrid_scan.py [--list FILE] : run the gmtest source transformer on every candidate function and syntax-check the host unit with clang++.
# Writes build/port/hybrid_scan.tsv (fn, status, note). status: ok / xform-fail / compile-fail.
import sys, os, subprocess, concurrent.futures as cf
R = os.getcwd()
lst = R + '/build/port/hybrid_candidates.txt'
if '--list' in sys.argv: lst = sys.argv[sys.argv.index('--list') + 1]
fns = [l.strip() for l in open(lst) if l.strip()]

import re, json
PTR_OK = {'char', 'void', 'unsigned char', 'signed char', 'const char', 'const void', 'const unsigned char'}

def typed_memory(fn, d):
    # Universal checks (portable units included): host objects must not reach guest code.
    raw = open(R + '/src/game/%s.cpp' % fn).read()
    src = re.sub(r'//[^\n]*', '', re.sub(r'/\*.*?\*/', '', raw, flags=re.S))
    src = re.sub(r'(?m)^\s*#define\s+F\s*\(.*$', '', src)   # the F(T, p, off) accessor macro is replaced by gm.h's byte-swapping one
    # host stack objects cannot be handed to guest code (the guest would see a truncated host address): reject units that pass &local or a local array/struct to a callee
    # locals whose address goes to a callee are placed on the guest stack by xform (tools/port/gmtest/stack_locals.py); what it cannot handle is rejected here
    sys.path.insert(0, R + '/tools/port/gmtest')
    import stack_locals
    try: handled = stack_locals.transform(raw.split('\n'), fn)
    except ValueError as e: return 'passes the address of a local that cannot live on the guest stack (' + str(e) + ')'
    if handled is None:
        # names whose address IS a guest address: guest views (F()/PORT_F()), globals, PORT_TEMP/PORT_TEMP0 locals (guest stack), reference parameters
        safe = {'F', 'PORT_F'} | set(re.findall(r'\bPORT_TEMP0?\s*\(\s*(?:[^,()]|\([^()]*\))+,\s*(\w+)', src))   # the type may be GP(T)
        for m in re.finditer(r'\bfn_[0-9A-F]{8}\s*\(([^{]*)\)\s*\{', src): safe |= set(re.findall(r'&\s*(\w+)\s*(?:,|$)', m.group(1)))
        ptr_params = set()
        for m in re.finditer(r'\b%s\s*\(([^{;]*)\)\s*\{' % fn, src):
            for prm in m.group(1).split(','):
                pm = re.search(r'(\*|\bGP\s*\([^()]*\))\s*([A-Za-z_]\w*)\s*$', prm.strip())
                if pm: ptr_params.add(pm.group(2))
        safe |= set(re.findall(r'&\s*(\w+)\s*[,)=]', ' '.join(re.findall(r'\b\w+\s*\(([^;{}()]*)\)\s*(?:const\s*)?[{:]', src))))   # reference parameters of any function or constructor: they alias the caller's (guest) object
        for m in re.finditer(r'\bfn_[0-9A-F]{8}\s*\(([^;]*)\)', src):
            for a in re.findall(r'(?:^|[(,=+\-*/<>!|?:])\s*&\s*([A-Za-z_]\w*)\b(?!\s*->)(?!\s*\[)', m.group(1)) + [x for x in re.findall(r'(?:^|[(,=+\-*/<>!|?:])\s*&\s*([A-Za-z_]\w*)\s*\[', m.group(1)) if x not in ptr_params]:   # &p[i] of a pointer parameter is guest memory   # &p->field is inside the object p points to (guest memory)   # `x & m` (an operand before the &) is a bitwise and
                if not a.startswith('lbl_') and a not in safe: return 'passes the address of a local (' + a + ') to a callee'
        # local arrays: declarations inside the function body only (a struct member `char d[0x198];` is not a local)
        body = src
        hm = re.search(r'\b%s\s*\([^;{]*\)\s*\{' % fn, src)
        if hm:
            dep = 1; k = hm.end()
            while k < len(src) and dep: dep += (src[k] == '{') - (src[k] == '}'); k += 1
            body = src[hm.end():k]
        for m in re.finditer(r'(?m)^\s*(?:unsigned\s+|signed\s+|const\s+)*([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*\[[^\]]*\]\s*(?:=[^;]*)?;', body):
            if m.group(1) in ('return', 'delete', 'else', 'goto', 'case', 'throw'): continue   # `return rec[i];` is not a declaration
            if re.search(r'\bfn_[0-9A-F]{8}\s*\([^;]*\b' + m.group(2) + r'\b(?!\s*\[)', body): return 'passes a local array (' + m.group(2) + ') to a callee'   # `v[1]` passes an element's value
    # new/delete expressions are rewritten by xform.py (gm_new_obj ...); leftovers are reported there
    # (void forwarders are accepted since 2026-10-04: the host wrapper of a void function returns the last callee's r3, gm_last_r3)
    if 'port/types.h' in raw:   # written against the portable type layer: struct access is byte-order aware - unless portify only added the include and left plain members
        for sm in re.finditer(r'\b(?:struct|class)\s+\w+\s*(?::[^{]*)?\{((?:[^{}]|\{[^{}]*\})*)\}', src):
            body = re.sub(r'\b(?:operator\s*[^\s(]+|\w+)\s*\([^)]*\)\s*(?:const\s*)?\{(?:[^{}]|\{[^{}]*\})*\}', '', sm.group(1))   # drop inline methods (name, parameters and body: `int Ready() {..}` is not an int member)
            for stmt in body.split(';'):
                mm = re.match(r'^\s*((?:unsigned\s+|signed\s+|const\s+|struct\s+)*[A-Za-z_]\w*(?:\s*\*+)?)\s*\b\w+\s*(?:\[[^\]]*\])?\s*(?:,\s*\w+\s*)*$', stmt)
                if not mm: continue
                ty = mm.group(1).strip()
                if ty.split()[0] in ('return', 'delete', 'else', 'goto', 'case', 'throw'): continue   # a statement left from a method body, not a member
                if re.search(r'\*', ty) or ty in ('int', 'unsigned', 'unsigned int', 'short', 'unsigned short', 'long', 'float', 'double'):
                    return 'portable header included but a struct still has plain member type: ' + ty
        return None
    meta = json.load(open(d + '/meta.json'))
    for t in meta['params']:
        t2 = re.sub(r'\bconst\b', '', t).strip()
        ma = re.match(r'^(.*?)\s*\(\s*\*\s*\)\s*\[', t2)   # pointer to array `float (*)[4]`: the element type decides, like T*
        if ma: t2 = ma.group(1).strip() + '*'
        if t2.endswith('*'):
            base = t2.rstrip('*').strip()
            if t2.count('*') > 1 or base not in PTR_OK and base.replace('const ', '') not in PTR_OK: return 'typed pointer parameter: ' + t
    if re.search(r'->', src): return 'member access through a pointer'
    if re.search(r'\bstruct\b|\bclass\b|\bvirtual\b', src): return 'struct/class in the unit'
    for m in re.finditer(r'\(\s*((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*)\s*\*+\s*\)', src):
        if m.group(1).strip() not in PTR_OK: return 'cast to typed pointer: ' + m.group(0)
    return None

import glob as _glob
sys.path.insert(0, R + '/tools/port/gmtest'); import autofix
HEADER_DEFS = set(n for h in _glob.glob(R + '/include/game/*.h') + _glob.glob(R + '/include/math/*.h') for n in re.findall(r'#define\s+(lbl_[0-9A-F]{8})', open(h).read()))
def one(fn):
    r = subprocess.run(['python3', R + '/tools/port/gmtest/xform.py', fn], capture_output=True, text=True)
    if r.returncode: return fn, 'xform-fail', (r.stderr.strip().splitlines() or ['?'])[-1][:120]
    d = R + '/build/port/gm/' + fn
    ut = open(d + '/unit.cpp').read()
    if re.search(r'\bvirtual\b', re.sub(r'//[^\n]*', '', ut)): return fn, 'xform-fail', 'virtual class left with a host vtable (not twinned)'
    # hardware registers (0xCC00xxxx: the GX write-gather pipe, VI, PI, DSP...) are reached by the interpreter's MMIO handlers, not by a host pointer
    # (fn_802B8FE0 wrote vertex indices to (volatile U16*)0xCC008000: a host crash at 0xcc008000 in the all-on opening, 2026-10-11)
    if re.search(r'0x[Cc][Cc]0[0-9A-Fa-f]{5}\b', re.sub(r'//[^\n]*', '', ut)): return fn, 'xform-fail', 'hardware register access (0xCC00xxxx; not bridged)'   # a host vtable on a guest object: the call reads the guest vptr as a host pointer
    # bit-field members: the console allocates bits from the MSB of a big-endian word, clang on the host from the LSB of a host-order word (FIXER
    # 2026-10-07: fn_8012F9F0, fn_8015DEA0, fn_802AF940, fn_802752C4, fn_80274B68). Since 2026-10-11 xform rewrites runs of 32-bit bit-fields into BeBits
    # unions (gm.h, MSB-first over a big-endian word); what is left here are shapes it does not handle, which stay interpreted
    if re.search(r'(?m)^[^?/\n]*\b(?:unsigned|signed|int|char|short|long|U8|S8|U16|S16|U32|S32|u8|u16|u32|s8|s16|s32)\s+\w*\s*:\s*\d+\s*[;,]', re.sub(r'//[^\n]*', '', ut)):
        return fn, 'xform-fail', 'bit-field member (MSB-first big-endian layout on the console; not bridged)'
    # int -> pointer casts: xform wraps every scalar-pointer cast operand in gm_fromguest() (int_ptr_casts.py); one it could not parse would dereference a guest address as a host pointer
    if re.search(r'\(\s*(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:char|short|int|long|void|float|u8|u16|u32|s8|s16|s32|U8|S8|U16|S16|U32|S32|F32)\s*\*\s*\)\s*(?!gm_fromguest|this|&)[A-Za-z_(0-9]', re.sub(r'(?m)^\s*#define[^\n]*|//[^\n]*', '', ut)):
        return fn, 'typed-memory', 'integer/pointer round trip (a scalar-pointer cast whose operand int_ptr_casts.py could not wrap in gm_fromguest)'
    # `(T*)<int>`: a guest address turned into a host pointer without mapping (sign-extended: crash / garbage); wrap the operand in gm_fromguest (2026-10-10)
    _w = lambda path: subprocess.run(['clang++', '-std=c++17', '-fsyntax-only', '-Wno-everything', '-Wint-to-pointer-cast', '-I', R + '/tools/port/gmtest', '-I', R + '/include', '-include', 'stdarg.h', path], capture_output=True, text=True).stderr
    if autofix.int_to_ptr(d + '/unit.cpp', _w): open(d + '/autofix.txt', 'a').write('int_to_ptr\n')
    _ast = lambda path: subprocess.run(['clang++', '-std=c++17', '-fsyntax-only', '-Wno-everything', '-Xclang', '-ast-dump', '-fno-color-diagnostics', '-I', R + '/tools/port/gmtest', '-I', R + '/include', '-include', 'stdarg.h', path], capture_output=True, text=True).stdout
    if autofix.float_to_unsigned(d + '/unit.cpp', _ast): open(d + '/autofix.txt', 'a').write('float_to_unsigned\n')   # PowerPC semantics for negative floats (2026-10-11)
    for f in ('unit.cpp', 'stubs.cpp', 'invoke.cpp'):
        c = subprocess.run(['clang++', '-std=c++17', '-fsyntax-only', '-Wno-everything', '-Werror=address-of-temporary', '-I', R + '/tools/port/gmtest', '-I', R + '/include', '-include', 'stdarg.h', d + '/' + f], capture_output=True, text=True)
        if c.returncode and f == 'unit.cpp':   # host scalar views of guest cells handed to F32*/GPtr<T>* parameters: typed repairs (tools/port/gmtest/autofix.py), 2026-10-10
            def _cc(path):
                r = subprocess.run(['clang++', '-std=c++17', '-fsyntax-only', '-Wno-everything', '-Werror=address-of-temporary', '-Werror=class-varargs', '-I', R + '/tools/port/gmtest', '-I', R + '/include', '-include', 'stdarg.h', path], capture_output=True, text=True)
                return r.returncode, r.stderr
            rc, err, n = autofix.run(d + '/unit.cpp', _cc)
            if rc == 0: c = subprocess.CompletedProcess(c.args, 0, '', ''); open(d + '/autofix.txt', 'w').write('%d rounds\n' % n)
        if c.returncode:
            e = [l for l in c.stderr.splitlines() if 'error' in l]
            return fn, 'compile-fail', (f + ': ' + (e[0] if e else '?'))[-160:]
    # external symbols that nothing in the host library defines (SDK functions called by their real names, C++ runtime hooks...) would be bound at run time
    # by dynamic_lookup and crash; only fn_XXXXXXXX callees (stubbed into gm_call), gm_*, and libc mem/str functions are allowed
    undef = set(); dfn = set()
    for f in ('unit.cpp', 'stubs.cpp', 'invoke.cpp'):
        subprocess.run(['clang++', '-std=c++17', '-c', '-Wno-everything', '-Werror=address-of-temporary', '-I', R + '/tools/port/gmtest', '-I', R + '/include', '-include', 'stdarg.h', d + '/' + f, '-o', d + '/' + f + '.o'], capture_output=True)
        o = subprocess.run(['nm', '-g', d + '/' + f + '.o'], capture_output=True, text=True).stdout.split('\n')
        for l in o:
            t = l.split()
            if len(t) == 2 and t[0] == 'U': undef.add(t[1].lstrip('_'))
            elif len(t) == 3: dfn.add(t[2].lstrip('_'))
    bad = sorted(u for u in undef - dfn if not (u.startswith(('fn_', 'gm_', 'mem', 'str', 'stack_chk', 'builtin_new', 'builtin_vec_new', 'builtin_delete', 'builtin_vec_delete')) or u in ('gm_mem', 'g_gm_want_ret') or u.startswith(('Z', 'cxa', 'gxx')) or u in ('bzero', 'Unwind_Resume', 'chkstk_darwin', 'port_alloc', 'port_free', 'port_temp')))
    if bad: return fn, 'external-symbol', ','.join(bad)[:100]
    tm = typed_memory(fn, d)
    if tm: return fn, 'typed-memory', tm
    txt = open(d + '/unit.cpp').read() + open(d + '/stubs.cpp').read()
    defined = set(re.findall(r'#define\s+(lbl_[0-9A-F]{8})', txt)) | HEADER_DEFS | set(re.findall(r'\b(lbl_[0-9A-F]{8})\s*(?:\[[^\]]*\])?\s*=\s*\{', txt))   # + read-only constants the unit owns (its .rodata in the matching build): a host copy with the same value   # macros from the portable headers (include/game/*.h TAK2_HOST blocks) count as defined
    used = set(re.findall(r'\blbl_[0-9A-F]{8}\b', re.sub(r'/\*.*?\*/', ' ', re.sub(r'//[^\n]*', ' ', txt), flags=re.S)))   # code only: a label named in a comment is not used
    miss = sorted(used - defined)
    if miss: return fn, 'unresolved-lbl', miss[0] + ' (declared in a header)'
    return fn, 'ok', ''

with cf.ThreadPoolExecutor(int(os.environ.get('SCAN_JOBS', '2'))) as ex: res = list(ex.map(one, fns))
with open(R + '/build/port/hybrid_scan.tsv', 'w') as f:
    for r in res: f.write('\t'.join(r) + '\n')
from collections import Counter
print(Counter(r[1] for r in res))
