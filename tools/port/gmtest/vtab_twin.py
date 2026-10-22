"""vtab_twin.py - host twin of the region-B virtual-slot classes (include/game/vtab.h).

The matching build declares dummy virtuals (VS8(a) virtual void Click(); ...) so that g++ 2.95 places each real virtual at the original vtable
entry. The host build cannot have virtuals (its vptr is 8 bytes and lives in host memory), so each class is rewritten into a plain struct whose
`virtual` methods become inline calls through the GUEST vtable: gvcall<R>(this, vptr_offset, slot, args...) (tools/port/gmtest/gm.h).
  * slot  = number of virtual declarations before the method (a VSn(x) invocation counts n)
  * vptr_offset = bytes of data before the first virtual (only `char pad[N];` members are understood; anything else -> not twinned)
Returns the rewritten source, or None when the unit has no vtab classes; raises ValueError for shapes it does not understand.
"""
import re

SCALAR_RET = {'void', 'int', 'unsigned', 'unsigned int', 'float', 'char', 'unsigned char', 'short', 'unsigned short', 'bool', 'long', 'unsigned long'}


def split_params(p):
    p = p.strip()
    if p in ('', 'void'): return []
    out = []; d = 0; cur = ''
    for ch in p:
        if ch == '(': d += 1
        elif ch == ')': d -= 1
        if ch == ',' and d == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    out.append(cur.strip())
    return out


def name_params(params):
    """-> (declaration list with names, call-argument names)"""
    decl, args = [], []
    for i, p in enumerate(params):
        if '(*' in p:   # function-pointer parameter
            if re.search(r'\(\s*\*\s*\w+\s*\)', p): nm = re.search(r'\(\s*\*\s*(\w+)\s*\)', p).group(1); decl.append(p); args.append(nm)
            else: decl.append(p.replace('(*', '(*a%d' % i, 1)); args.append('a%d' % i)
            continue
        toks = re.findall(r'\*|&|\w+', p)
        kw = {'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed', 'void', 'const', 'bool'}
        if len(toks) >= 2 and toks[-1] not in kw and toks[-1] not in ('*', '&') and re.match(r'\w+$', toks[-1]) and toks[-2] != 'unsigned' and toks[-2] != 'signed' or (len(toks) >= 2 and toks[-1] not in kw and toks[-1] not in ('*', '&') and any(t in ('*', '&') or t in kw for t in toks[:-1])):
            decl.append(p); args.append(toks[-1])
        else:
            decl.append('%s a%d' % (p, i)); args.append('a%d' % i)
    return decl, args


def transform(src):
    if 'game/vtab.h' not in src:
        if not re.search(r'\bvirtual\b', src): return None
        src = '#include "game/vtab.h"\n' + src   # plain virtual classes (dummy virtual slots without VSn): same twin, slots counted per declaration
    out = src.replace('#include "game/vtab.h"', '#include "game/vtab_host.h"')
    changed = False
    # struct bodies (no nested braces inside the class heads used by vtab units, method bodies are rare; handle one level)
    slots = {}   # class name -> number of virtual slots (a derived class continues the numbering), and whether it carries the vptr slot
    def class_repl(m):
        nonlocal changed
        kind, name, base, body = m.group(1), m.group(2), m.group(3), m.group(4)
        if base: base = re.sub(r'\b(public|protected|private|virtual)\b', '', base).strip()
        if 'virtual' not in body and not re.search(r'\bVS[1-8]\(', body):
            if base in slots: slots[name] = slots[base]
            return m.group(0)
        if base and base not in slots: raise ValueError('derived from %s whose slots are unknown' % base)
        slot = slots[base][0] if base else 0; seen_virtual = bool(base) and slots[base][1]; res = []; last = 0
        # walk the body left to right, keeping text order: data members stay (portable types keep their guest sizes), the first virtual becomes the
        # 4-byte guest vptr slot `char __vptr[4];` (so members declared after the virtuals keep their guest offsets) and every virtual becomes an inline
        # call through the guest vtable at offsetof(Class, __vptr) (inherited from the base when the base already has it)
        has_vdtor = False
        for t in re.finditer(r'(VS([1-8])\(\w+\))|(virtual\s+([\w\s\*]+?)\s*\b(\w+)\s*\(((?:[^()]|\([^()]*\))*)\)\s*(const)?\s*;)|(virtual\s+~\s*(\w+)\s*\(\s*(?:void)?\s*\)\s*;)', body):
            res.append(body[last:t.start()]); last = t.end()
            if not seen_virtual: res.append('char __vptr[4]; '); seen_virtual = True
            if t.group(1):
                slot += int(t.group(2))
            elif t.group(8):   # virtual destructor: one slot; GCC 2.95 passes an in-charge flag (3 = destroy and free, as `delete p` does)
                res.append('~%s() noexcept(false) { gvcall<void>((void*)this, (int)offsetof(%s, __vptr), %d, 3); } static constexpr bool gm_virtual_dtor = true;' % (name, name, slot))
                has_vdtor = True; slot += 1
            else:
                ret = t.group(4).strip()
                decl, args = name_params([re.sub(r'^(const\s+)?(?:unsigned\s+|signed\s+)?(?:int|short|float|long|S32|U32|S16|U16|F32)\s*\*(?!\*)', lambda m_: (m_.group(1) or '') + 'void*', x) for x in split_params(t.group(6))])   # scalar pointers: guest cells (stack_locals, Be<T>) convert to void*, the guest gets the address
                if ret in SCALAR_RET or ret.endswith('*'):
                    res.append('%s %s(%s) { return gvcall<%s>((void*)this, (int)offsetof(%s, __vptr), %d%s); }' % (ret, t.group(5), ', '.join(decl), ret, name, slot, ''.join(', ' + a for a in args)))
                else:   # returned by value: the guest passes the result slot in r3 and `this` in r4 (gvcall_sret)
                    res.append('%s %s(%s) { return gvcall_sret<%s>((void*)this, (int)offsetof(%s, __vptr), %d%s); }' % (ret, t.group(5), ', '.join(decl), ret, name, slot, ''.join(', ' + a for a in args)))
                slot += 1
        res.append(body[last:])
        slots[name] = (slot, seen_virtual)
        changed = True
        return '%s %s%s {%s};' % (kind, name, (' : ' + m.group(3).strip()) if m.group(3) else '', ''.join(res))
    out = re.sub(r'\b(struct|class)\s+(\w+)\s*(?::\s*([^{;]+?))?\s*\{((?:[^{}]|\{[^{}]*\})*)\}\s*;', class_repl, out)
    if '#include "game/vtab_host.h"' not in out: return None
    return out if changed else out
