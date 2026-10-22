#!/usr/bin/env python3
# portify.py [--apply] FN... : rewrite src/game/FN.cpp to the portable type layer (include/port/types.h, docs/port/portable_source.md).
#   struct members:  int -> S32, unsigned -> U32, short -> S16, unsigned short -> U16, char -> S8, unsigned char -> U8, float -> F32, double -> F64, T* -> GP(T)
#   pointers to guest scalars (parameters, locals, casts, globals): int* -> S32*, float* -> F32* ... ; globals: extern T x -> extern S32 x, extern T* x -> extern GP(T) x
#   adds #include "port/types.h". Units with virtual/bit-fields/volatile/nested types are skipped (reason printed).
# The result MUST be checked: tools/port/portify_batch.sh scores every rewritten unit against the matching build and reverts any that changed.
import sys, re, os
R = os.getcwd()
SC = [('unsigned short', 'U16'), ('unsigned char', 'U8'), ('unsigned long', None), ('unsigned int', 'U32'), ('unsigned', 'U32'), ('signed char', 'S8'),
      ('short', 'S16'), ('int', 'S32'), ('char', 'S8'), ('float', 'F32'), ('double', 'F64')]
SCN = [a for a, b in SC if b]
MAP = dict((a, b) for a, b in SC if b)
ALT = '|'.join(re.escape(a) for a in SCN)

def port_scalar(t):
    t = re.sub(r'\s+', ' ', t.strip())
    if t in ('char', 'unsigned char', 'signed char'): return None   # one byte: no byte order, keep the native type
    return MAP.get(t)

def rewrite_member_decl(decl):
    # one member declaration without the trailing ';'. returns new text or None to give up
    d = decl.strip()
    if not d: return decl
    if ':' in d and '::' not in d: return None            # bit-field
    if '(' in d:                                         # function pointer member  R (*name)(args)
        m = re.match(r'^(.*?)\(\s*\*\s*(\w+)\s*\)\s*(\(.*\))$', d)
        if not m: return None
        return 'GFN(%s, %s, %s)' % (m.group(1).strip(), m.group(2), m.group(3))
    m = re.match(r'^((?:const\s+)?(?:%s|(?:struct\s+|class\s+)?[A-Za-z_]\w*(?:::\w+)*(?:<[^>]*>)?))(?=[\s*])\s*(.*)$' % ALT, d)   # `struct Widget* next;` too
    if not m: return None
    ty, rest = m.group(1).strip(), m.group(2)
    base = port_scalar(ty.replace('const', ''))
    parts = [x.strip() for x in rest.split(',')]
    if not base and not any(x.startswith('*') for x in parts): return d   # bytes and aggregates by value: unchanged
    out = []
    for part in parts:
        pm = re.match(r'^(\*+)?\s*(\w+)\s*((?:\[[^\]]*\])*)$', part)
        if not pm: return None
        stars, name, arr = pm.groups()
        if stars:
            pointee = base if base else ty
            for _ in range(len(stars) - 1): pointee = 'GP(%s)' % pointee   # T** -> GP(GP(T)): a guest pointer to guest pointers
            out.append('GP(%s) %s%s' % (pointee, name, arr))
        else:
            if base: out.append('%s %s%s' % (base, name, arr))
            elif ty == 'char' or ty == 'unsigned char': out.append('%s %s%s' % (ty, name, arr))
            else: out.append('%s %s%s' % (ty, name, arr))
    # one declaration per line is not required; keep one line
    # merge declarators that share a base type
    if len(out) > 1 and all(o.split()[0] == out[0].split()[0] and not o.startswith('GP(') for o in out):
        return out[0].split()[0] + ' ' + ', '.join(o.split(' ', 1)[1] for o in out)
    return '; '.join(out)

def rewrite_structs(src):
    # find 'struct|class|union Name { ... };' with balanced braces (no nesting)
    out = []; i = 0
    while True:
        m = re.search(r'\b(struct|class|union)\s+(\w+)\s*(?::[^{;]*)?\{', src[i:])
        if not m: out.append(src[i:]); break
        s = i + m.start(); b = i + m.end() - 1
        depth = 0; j = b
        while j < len(src):
            if src[j] == '{': depth += 1
            elif src[j] == '}':
                depth -= 1
                if depth == 0: break
            j += 1
        body = src[b + 1:j]
        if m.group(1) == 'union' or 'volatile' in body: return None
        # a class with virtual slots: its virtual declarations are kept verbatim (tools/port/gmtest/vtab_twin.py turns them into guest-vtable calls on the host side), its data members become portable like any other struct's
        # walk the body: data member declarations (rewritten) and method/constructor definitions (kept verbatim, braces balanced)
        segs = []; k = 0; cur = 0; depth = 0; par = 0; in_def = False
        while k < len(body):
            ch = body[k]
            if ch == '/' and body[k:k + 2] == '//':
                e = body.find('\n', k); k = len(body) if e < 0 else e; continue
            if ch == '(': par += 1
            elif ch == ')': par -= 1
            elif ch == '{' and par == 0:
                depth += 1; in_def = True
            elif ch == '}' and par == 0:
                depth -= 1
                if depth == 0 and in_def:   # end of a method body: keep verbatim (a trailing ';' belongs to it)
                    k += 1
                    while k < len(body) and body[k] in ' \t': k += 1
                    if k < len(body) and body[k] == ';': k += 1
                    segs.append(('code', body[cur:k])); cur = k; in_def = False; continue
            elif ch == ';' and depth == 0 and par == 0:
                segs.append(('decl', body[cur:k])); cur = k + 1
            k += 1
        tail = body[cur:]
        newparts = []
        for kind, text in segs:
            if kind == 'code': newparts.append(text); continue
            lead = re.match(r'^(\s*(?://[^\n]*\n\s*)*)', text).group(1)
            core = text[len(lead):]
            core_nc = re.sub(r'//[^\n]*', '', core)
            if '(' in re.sub(r'\(\s*\*[^)]*\)\s*\([^)]*\)', '', core_nc): newparts.append(text + ';'); continue   # a method declaration without body (or an already portable GP(T) member): keep, with its ';' (lost before: 118 units reverted)
            nr = rewrite_member_decl(core_nc)
            if nr is None: return None
            newparts.append(lead + nr + ';')
        newparts.append(tail)
        out.append(src[i:b + 1] + ''.join(newparts) + '}')
        i = j + 1
    return ''.join(out)

def rewrite_ptrptr(src):
    # T** (parameters, locals, casts): the pointed-to pointers live in guest memory -> GP(T)*
    return re.sub(r'(?<![\w)])((?:const\s+)?(?:unsigned\s+)?[A-Za-z_]\w*)(\s*)\*\*(?!\*)', lambda m: 'GP(%s)*' % m.group(1).strip() if m.group(1).strip() not in ('return',) else m.group(0), src)


def rewrite_rest(src):
    # pointers to scalars -> portable pointee; extern globals
    def ptr(m):
        pre, ty, stars = m.group(1), m.group(2), m.group(3)
        b = port_scalar(ty.replace('const', ''))
        if not b or ty.replace('const', '').strip() in ('char', 'unsigned char', 'signed char'): return m.group(0)   # byte pointers need no change
        return pre + ('const ' if 'const' in ty else '') + b + stars
    # not for `(float*)&local` (the address of a HOST local: it must keep the plain type, a portable pointer would byte-swap it; FIXER 2026-10-07)
    src = re.sub(r'(^|[^\w])((?:const\s+)?(?:%s))(\s*\*+)(?!\s*\)\s*&\s*(?!lbl_)[A-Za-z_]\w*\s*(?![\w\[.\-]))' % ALT, ptr, src, flags=re.M)
    src = re.sub(r'\bextern\s+((?:const\s+)?(?:%s|[A-Za-z_]\w*))\s*\*\s*(lbl_[0-9A-F]{8}(?:\[[^\]]*\])*)\s*;' % ALT,
                 lambda m: 'extern GP(%s) %s;' % (port_scalar(m.group(1).replace('const', '')) or m.group(1), m.group(2)), src)
    # declarator lists too (`extern const float lbl_A[], lbl_B[];` stayed plain: FIXER 2026-10-07)
    src = re.sub(r'\bextern\s+((?:const\s+)?(?:%s))\s+(lbl_[0-9A-F]{8}(?:\[[^\]]*\])*(?:\s*,\s*lbl_[0-9A-F]{8}(?:\[[^\]]*\])*)*)\s*;' % ALT,
                 lambda m: 'extern %s%s %s;' % ('const ' if 'const' in m.group(1) else '', port_scalar(m.group(1).replace('const', '')) or m.group(1).replace('const', '').strip(), m.group(2)), src)
    return src

def virtual_only(src):
    """Units whose structs are all `char pad[N]` + virtual slots (host twin: tools/port/gmtest/vtab_twin.py calls through the guest vtable): nothing to convert in the
    structs, only globals and pointer parameters; the portable header makes the scan treat the unit as portable."""
    clean = re.sub(r'//[^\n]*', '', src)
    try:
        import sys; sys.path.insert(0, __file__.rsplit('/', 1)[0] + '/gmtest')
        import vtab_twin; vtab_twin.transform(src)
    except ValueError as e: return None, 'vtab twin: %s' % e
    t = rewrite_structs(src)   # the other (plain) structs of the unit get portable members; a virtual struct with data members makes this None
    if t is None: return None, 'struct shape not handled'
    t = rewrite_ptrptr(rewrite_rest(t))
    return '#include "port/types.h"\n' + t, None

def portify(src):
    if re.search(r'\btemplate\b', src): return None, 'template'   # volatile locals (matching idioms) are fine: every rewrite is score-checked
    if re.search(r'\bvirtual\b', src): return virtual_only(src)
    t = rewrite_structs(src)
    if t is None: return None, 'struct shape not handled'
    # struct bodies were rewritten; globals/pointers outside
    t = rewrite_ptrptr(rewrite_rest(t))
    return '#include "port/types.h"\n' + t, None

if __name__ == '__main__':
    for fn in sys.argv[1:]:
        p = R + '/src/game/%s.cpp' % fn
        s = open(p).read()
        if 'port/types.h' in s: print(fn, 'already portable'); continue
        t, why = portify(s)
        if t is None: print(fn, 'skipped:', why); continue
        open(p, 'w').write(t)
        print(fn, 'rewritten')
