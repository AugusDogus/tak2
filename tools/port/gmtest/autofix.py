"""autofix.py - error-driven type repairs of a generated host unit (hybrid_scan runs it when unit.cpp does not compile).

Every repair turns a HOST scalar view of guest data into the big-endian cell type the receiving side already uses (F32* / S32* / GPtr<T>*). The errors
name the line and both types: "no known conversion from 'A' to 'B' for Nth argument" (after "no matching function for call"), "cannot initialize a
variable / return object of type 'B' with an rvalue of type 'A'", "comparison of distinct pointer types", "incompatible pointer types assigning".
Repairs, on the reported line only:
  &F(float, p, off)               -> &F(F32, p, off)          (before, the callee got a host float* over big-endian guest bytes: wrong values)
  &F(void*, p, off)               -> &F(GP(void), p, off)     (pointer to a guest pointer cell)
  (const float*)gm_fromguest(x)   -> (const F32*)gm_fromguest(x)
  B v = <guest pointer>;          -> B v = (B)(<init>);       only when the initialiser is a guest call (fn_X(...)), gm_fromguest(...) or F(...): a view of guest memory
  argument NAME, a local `float NAME[N]` / `float* NAME` declared in the unit -> declared with the cell type (F32 NAME[N]): same values, only the storage order
A round is kept when the error count does not grow and the reported problems changed; anything else is rolled back. The unit still has to pass live
verification like every other unit (a repair that changed behaviour fails there).
"""
import re

CELL = {'float': 'F32', 'int': 'S32', 'unsigned int': 'U32', 'short': 'S16', 'unsigned short': 'U16', 'long': 'S32', 'unsigned long': 'U32'}
TO_ELEM = {'F32': 'float', 'Be<float>': 'float', 'S32': 'int', 'Be<int>': 'int', 'Be<int32_t>': 'int', 'U32': 'unsigned int', 'Be<unsigned int>': 'unsigned int',
           'Be<uint32_t>': 'unsigned int', 'S16': 'short', 'Be<short>': 'short', 'Be<int16_t>': 'short', 'U16': 'unsigned short', 'Be<unsigned short>': 'unsigned short',
           'Be<uint16_t>': 'unsigned short'}
T = r"'([^']*)'(?: \(aka '[^']*'\))?"


def _args(line, col):
    """(start, end, text) of each argument of the call whose name starts at 1-based column col"""
    i = line.find('(', col - 1)
    if i < 0: return []
    d = 0; st = i + 1; out = []
    for j in range(i + 1, len(line)):
        ch = line[j]
        if ch in '([{': d += 1
        elif ch in ')]}':
            if d == 0: out.append((st, j, line[st:j])); return out
            d -= 1
        elif ch == ',' and d == 0: out.append((st, j, line[st:j])); st = j + 1
    return out


def problems(stderr, path):
    """(kind, line, col, arg index or None, from type, to type)"""
    out = []; cur = None; base = path.split('/')[-1]
    stderr = re.sub(r"'((?:const )?T_\w+_ ?(?:\*|\[\d*\]))' \(aka '([^']*)'\)", r"'\2'", stderr)   # stack_locals aliases (T_r_ *): use the real cell type
    for l in stderr.split('\n'):
        m = re.match(r'^(.*?):(\d+):(\d+): error: (.*)$', l)
        if m:
            cur = None
            if not m.group(1).endswith(base): continue
            ln, col, msg = int(m.group(2)), int(m.group(3)), m.group(4)
            if msg.startswith('no matching function for call to'): cur = (ln, col); continue
            if msg.startswith("no viable overloaded '='"): cur = ('asg', ln, col); continue
            mm = re.match(r'cannot initialize (?:a variable|return object) of type %s with an [rl]value of type %s' % (T, T), msg)
            if mm: out.append(('init', ln, col, None, mm.group(2), mm.group(1))); continue
            mm = re.match(r"conditional expression is ambiguous; %s can be converted to %s and vice versa" % (T, T), msg)
            if mm: out.append(('cond', ln, col, None, mm.group(1), mm.group(2))); continue
            mm = re.match(r"no viable conversion from (?:'std::conditional_t[^']*' \(aka )?'Ref<((?:const )?[a-z ]+) \*>'\)? to %s" % T, msg)
            if mm: out.append(('refptr', ln, col, None, mm.group(1), mm.group(2))); continue
            mm = re.match(r"non-const lvalue reference to type %s cannot bind to a value of unrelated type %s" % (T, T), msg)
            if mm: out.append(('refbind', ln, col, None, mm.group(2), mm.group(1))); continue
            mm = re.match(r"no viable conversion from (?:returned value of type )?%s to (?:function return type )?%s" % (T, T), msg)
            if mm and mm.group(1).startswith('Be<') and mm.group(2).startswith('Be<'): out.append(('beconv', ln, col, None, mm.group(1), mm.group(2))); continue
            mm = re.match(r'comparison of distinct pointer types \(%s and %s\)' % (T, T), msg)
            if mm: out.append(('line', ln, col, None, mm.group(2), mm.group(1))); continue
            mm = re.match(r'incompatible pointer types assigning to %s from %s' % (T, T), msg)
            if mm: out.append(('line', ln, col, None, mm.group(2), mm.group(1))); continue
            continue
        m = re.search(r"no known conversion from %s to %s for (\d+)(?:st|nd|rd|th) argument" % (T, T), l)
        if m and cur and cur[0] == 'asg': out.append(('asg', cur[1], cur[2], None, m.group(1), m.group(2))); cur = None; continue
        if m and cur: out.append(('arg', cur[0], cur[1], int(m.group(3)) - 1, m.group(1), m.group(2))); cur = None
    return out


def _cell(to):
    """(host element type, cell spelling) for a receiving pointer type: 'const F32 *' -> ('float', 'F32'); 'GPtr<void> *' -> ('void*', 'GP(void)')"""
    t = re.sub(r'^const\s+', '', to.strip()); t = re.sub(r'\s*\*$', '', t).strip()
    if t in TO_ELEM: e = TO_ELEM[t]; return e, CELL[e]
    m = re.match(r'^GPtr<(.*)>$', t)
    if m: return m.group(1).strip() + '*', 'GP(%s)' % m.group(1).strip()
    return None, None


def _rewrite(text, elem, cell):
    t = re.sub(r'&\s*F\(\s*%s\s*,' % re.escape(elem).replace(r'\*', r'\s*\*'), '&F(%s,' % cell, text)
    if not elem.endswith('*'):
        t = re.sub(r'\(\s*(const\s+)?%s\s*\*\s*\)\s*gm_fromguest\(' % re.escape(elem), lambda m: '(%s%s*)gm_fromguest(' % (m.group(1) or '', cell), t)
    return t


def repair(src, probs):
    L = src.split('\n'); changed = False
    for kind, ln, col, k, a, b in probs:
        if kind == 'cond':   # `c ? cell : plain`: both branches to the plain type (the one that is not Be<T>/F32/S32..)
            plain = a if _cell(a + ' *')[0] is None else b
            if _cell(plain + ' *')[0] is not None or plain in CELL.values(): continue
            line = L[ln - 1]; q = col - 1
            if q >= len(line) or line[q] != '?': continue
            d = 0; c = None
            for j in range(q + 1, len(line)):
                ch = line[j]
                if ch in '([{': d += 1
                elif ch in ')]}': d -= 1
                elif ch == '?' and d == 0: d += 100   # nested ternary: give up on this line
                elif ch == ':' and d == 0: c = j; break
            if c is None: continue
            d = 0; e = len(line)
            for j in range(c + 1, len(line)):
                ch = line[j]
                if ch in '([{': d += 1
                elif ch in ')]}':
                    if d == 0: e = j; break
                    d -= 1
                elif ch in ',;' and d == 0: e = j; break
            t1, t2 = line[q + 1:c], line[c + 1:e]
            L[ln - 1] = line[:q + 1] + ' (%s)(%s) ' % (plain, t1.strip()) + ':' + ' (%s)(%s)' % (plain, t2.strip()) + line[e:]; changed = True; continue
        if kind == 'refptr':   # `T* p = F(float*, o, off)`: the cell holds a guest pointer to big-endian floats -> F(GP(F32), o, off)
            elem, cell = _cell(b)
            if not elem or elem.endswith('*'): continue
            line = L[ln - 1]
            new = re.sub(r'\bF\(\s*(const\s+)?%s\s*\*\s*,' % re.escape(elem), lambda m: 'F(GP(%s%s),' % (m.group(1) or '', cell), line)
            if new != line: L[ln - 1] = new; changed = True
            continue
        if kind == 'asg':   # `cell_ptr = gm_new_arr<int>(n)`: allocate the cell type (same size, guest byte order)
            elem, cell = _cell(b)
            if not elem or elem.endswith('*'): continue
            line = L[ln - 1]; new = re.sub(r'\bgm_new_arr<\s*%s\s*>' % re.escape(elem), 'gm_new_arr<%s>' % cell, line)
            if new != line: L[ln - 1] = new; changed = True
            continue
        if kind == 'refbind':   # `unsigned& r = <guest cell>;` -> `U32& r = ...` (a reference to the big-endian cell)
            elem, cell = _cell(a + ' *')
            if not elem: continue
            line = L[ln - 1]
            if elem.endswith('*'):   # `Item*& operator[](int i) { return data[i]; }` over a GP(Item) array: a reference to the guest pointer cell
                new = re.sub(r'\b%s\s*\*\s*&' % re.escape(elem[:-1].strip()), cell + '&', line, count=1)
                if new != line: L[ln - 1] = new; changed = True
                continue
            new = re.sub(r'^(\s*)(?:const\s+)?(?:unsigned\s+int|unsigned|int|float|short|unsigned\s+short)\s*&', lambda m: m.group(1) + cell + '&', line, count=1)
            if new != line: L[ln - 1] = new; changed = True
            continue
        if kind == 'beconv':   # Be<short> -> Be<int>: through the plain value
            pa = TO_ELEM.get(a.replace('int16_t', 'short').replace('int32_t', 'int'), TO_ELEM.get(a))
            if not pa: continue
            line = L[ln - 1]
            new = re.sub(r'\((S16|U16|S32|U32|S8|U8|F32)\)', lambda m: '(%s)' % {'S16': 'short', 'U16': 'unsigned short', 'S32': 'int', 'U32': 'unsigned', 'S8': 'signed char', 'U8': 'unsigned char', 'F32': 'float'}[m.group(1)], line)
            if new == line:
                m = re.match(r'^(.*\breturn\s+)(.+?)(;\s*\}?\s*)$', line)
                if m: new = m.group(1) + '(%s)(%s)' % (pa, m.group(2)) + m.group(3)
            if new == line:   # `S32 seg = F(S16, s, 0x64);`: through the plain value
                m = re.match(r'^(\s*(?:const\s+)?(?:S32|U32|S16|U16|F32)\s+\w+\s*=\s*)(.+?)(;\s*(?://.*)?)$', line)
                if m: new = m.group(1) + '(%s)(%s)' % (pa, m.group(2)) + m.group(3)
            if new != line: L[ln - 1] = new; changed = True
            continue
        if kind == 'line' and re.match(r'^(?:const\s+)?(?:float|int|unsigned int|short|unsigned short)\s*\*$', b.strip()):
            ea, ca = _cell(a)   # `p = &v[i].x;` (F32*) into `float* p`: the variable takes the cell type
            mv = re.match(r'^\s*([A-Za-z_]\w*)\s*=', L[ln - 1][max(0, col - 1):]) or re.search(r'\b([A-Za-z_]\w*)\s*=[^=]', L[ln - 1])
            if ea and mv and re.sub(r'^const\s+', '', b.strip()).rstrip('*').strip() == ea:
                nm = mv.group(1); hit = False
                for i in range(ln - 1, -1, -1):
                    d = L[i]; nd = re.sub(r'^(\s*(?:const\s+)?)%s(\s*\*\s*%s\b)' % (re.escape(ea), re.escape(nm)), lambda m: m.group(1) + ca + m.group(2), d, count=1)
                    if nd != d: L[i] = nd; changed = hit = True; break
                if hit: continue
        if kind == 'init':
            line = L[ln - 1]
            ea, ca = _cell(re.sub(r'\s*\[\d*\]$', ' *', a.strip()))   # `float* ri = r + i * 4;` where r is a cell pointer (F32*) or a cell array (F32[3]): ri takes the cell type
            if ea and not ea.endswith('*') and re.sub(r'^const\s+', '', b.strip()).rstrip('*').strip() == ea:
                new = re.sub(r'^(\s*(?:const\s+)?)%s(\s*\*)' % re.escape(ea), lambda m: m.group(1) + ca + m.group(2), line, count=1)
                if new != line: L[ln - 1] = new; changed = True; continue
            eb, cb = _cell(b)   # `S32* p = gm_new_obj<int>();`: allocate the cell type (same size, guest byte order)
            if eb and not eb.endswith('*'):
                new = re.sub(r'\bgm_new_(obj|arr)<\s*%s\s*>' % re.escape(eb), lambda m: 'gm_new_%s<%s>' % (m.group(1), cb), line)
                if new != line: L[ln - 1] = new; changed = True; continue
        elem, cell = _cell(b)
        if not elem: continue
        line = L[ln - 1]
        if kind == 'arg':
            args = _args(line, col)
            if k >= len(args): continue
            s, e, arg = args[k]; new = _rewrite(arg, elem, cell)
            if new != arg: L[ln - 1] = line[:s] + new + line[e:]; changed = True; continue
            if a.startswith('BeArr<') and re.match(r'^\s*lbl_[0-9A-F]{8}\s*$', arg):   # a guest array global (BeArr view) to a cell pointer: the same guest bytes
                L[ln - 1] = line[:s] + '(%s%s*)gm_fromguest(%s)' % ('const ' if b.strip().startswith('const') else '', cell, arg.strip()) + line[e:]; changed = True; continue
            m = re.match(r'^\s*&\s*([A-Za-z_]\w*)\s*$', arg)   # `&x` of a scalar local handed to an inline helper's F32* out-parameter: x becomes a cell (host stack: the helper is host code)
            if m and not elem.endswith('*') and not re.match(r'^\s*fn_[0-9A-F]{8}\b', line[max(0, col - 1):]):
                nm = m.group(1)
                for i, d in enumerate(L):
                    dm = re.match(r'^(\s*)%s(\s+)%s(\s*(?:=[^;]*)?;)\s*(//.*)?$' % (re.escape(elem), re.escape(nm)), d)
                    if dm: L[i] = dm.group(1) + cell + dm.group(2) + nm + d[dm.end(2) + len(nm):]; changed = True; break
                continue
            m = re.match(r'^\s*([A-Za-z_]\w*)\s*$', arg)
            if m and not elem.endswith('*'):
                nm = m.group(1)
                for i, d in enumerate(L):   # the declaration: `float NAME[...]` or `float* NAME` / `float *NAME` (one declarator per line after stack_locals)
                    dm = re.match(r'^(\s*)((?:const\s+)?)%s(\s*\*?\s*)%s(\s*(?:\[|=|;))' % (re.escape(elem), re.escape(nm)), d)
                    if dm:
                        star = '*' if '*' in dm.group(3) else ''
                        L[i] = dm.group(1) + dm.group(2) + cell + star + ' ' + nm + d[dm.end(3) + len(nm):]; changed = True; break
            continue
        new = _rewrite(line, elem, cell)
        if new != line: L[ln - 1] = new; changed = True; continue
        if kind == 'init' and not elem.endswith('*'):   # `F32* p = X;` with X a local `float X[N]` of the unit: the array takes the cell type
            mi = re.match(r'^.*?=\s*([A-Za-z_]\w*)\s*;', line)
            if mi:
                nm = mi.group(1); hit = False
                for i, d in enumerate(L):
                    dm = re.match(r'^(\s*)((?:const\s+)?)%s(\s+)%s(\s*\[)' % (re.escape(elem), re.escape(nm)), d)
                    if dm: L[i] = dm.group(1) + dm.group(2) + cell + ' ' + nm + d[dm.end(3) + len(nm):]; changed = hit = True; break
                if hit: continue
        if kind == 'init':   # `B v = init;` with a guest-memory initialiser: cast to the declared pointer type
            m = re.match(r'^(.*?=\s*)(.+?)(;\s*(?://.*)?)$', line) if '=' in line else re.match(r'^(\s*return\s+)(.+?)(;\s*(?://.*)?)$', line)
            if m and re.search(r'\bfn_[0-9A-F]{8}\s*\(|\bgm_fromguest\s*\(|\bF\s*\(', m.group(2)) and '*' in b:
                L[ln - 1] = m.group(1) + '(%s)(%s)' % (b.strip(), m.group(2)) + m.group(3); changed = True
    return '\n'.join(L), changed


def errors(stderr): return sum(1 for l in stderr.split('\n') if ': error:' in l)


def run(path, compile_fn, rounds=20):
    """compile_fn(path) -> (returncode, stderr). Repairs path in place; returns (returncode, stderr, rounds applied)."""
    rc, err = compile_fn(path); applied = 0
    def _pre(cond, fix):   # one-shot textual repair, kept only if the error count drops
        nonlocal rc, err, applied
        if not (rc and cond(err)): return
        src = open(path).read(); new = fix(src)
        if new == src: return
        open(path, 'w').write(new); rc2, err2 = compile_fn(path)
        if rc2 == 0 or errors(err2) < errors(err): rc, err = rc2, err2; applied += 1
        else: open(path, 'w').write(src)
    # `argument type 'P8' is incomplete`: a one-line `struct P8 {...};` defined below its first use (a twinned virtual method's parameter): move it up
    def _mv(t):
        for name in sorted(set(re.findall(r"argument type '(?:struct )?(\w+)' is incomplete", err))):
            L = t.split('\n')
            di = next((i for i, l in enumerate(L) if re.match(r'^\s*struct\s+%s\s*\{[^{}]*\}\s*;\s*(//.*)?$' % name, l)), None)
            ui = next((i for i, l in enumerate(L) if re.search(r'\b%s\b' % name, l) and i != di), None)
            if di is None or ui is None or ui > di: continue
            k = ui
            while k > 0 and not re.match(r'^\s*(struct|class)\b', L[k]): k -= 1   # before the enclosing struct of the first use
            d = L.pop(di); L.insert(k, d); t = '\n'.join(L)
        return t
    _pre(lambda e: 'is incomplete' in e, _mv)
    # section attributes of unit-owned constants (the matching build's .rodata placement) mean nothing on the host
    _pre(lambda e: "'section' attribute" in e, lambda t: re.sub(r'__attribute__\s*\(\(\s*section\s*\([^()]*\)\s*\)\)', '', t))
    # libc functions re-declared with the console's types (`void* memset(void*, int, unsigned);`) conflict with the host headers: drop the declaration
    for lib in ('memset', 'memcpy', 'memmove', 'strlen', 'strcpy', 'strcmp', 'memcmp', 'strncpy', 'strcat'):
        _pre(lambda e, lib=lib: "conflicting types for '%s'" % lib in e, lambda t, lib=lib: re.sub(r'(?m)(^|[;{])[ \t]*(?:extern[ \t]+(?:"C"[ \t]+)?)?(?:const[ \t]+)?(?:void|int|char|unsigned|size_t|long)\b[\w \t]*\*?[ \t]*\*?[ \t]*\b%s[ \t]*\([^()]*\)[ \t]*;' % lib, r'\1', t))
    if rc and ("expanded from macro 'F'" in err or "macro 'F' defined here" in err):   # 3 parameters: the macro expands; any other count: 'too many/few arguments' at the macro   # a virtual method named F (vtab twin) collides with the F(T, p, off) access macro: rename it
        src = open(path).read()
        if re.search(r'gvcall[^\n]*', src) and re.search(r'\b(?:void|int|S32|U32|float|F32|char\*)\s+F\s*\(', src):
            new = re.sub(r'(\b(?:void|int|S32|U32|float|F32|char\*)\s+)F(\s*\([^;{]*\)\s*\{\s*return\s+gvcall)', r'\1F_vm\2', src)
            new = re.sub(r'(->|\.)\s*F\s*\(', r'\1F_vm(', new)
            if new != src:
                open(path, 'w').write(new); rc2, err2 = compile_fn(path)
                if rc2 == 0 or errors(err2) < errors(err): rc, err = rc2, err2; applied += 1
                else: open(path, 'w').write(src)
    orig = open(path).read(); rc0, err0, applied0 = rc, err, applied   # all or nothing: the repairs are kept only if the unit ends up compiling
    seen = set()
    for _ in range(rounds):
        if rc == 0: break
        src = open(path).read(); p0 = problems(err, path)
        new, ch = repair(src, p0)
        if not ch or new in seen: break
        seen.add(new)
        open(path, 'w').write(new)
        rc, err = compile_fn(path); applied += 1
    if rc != 0: open(path, 'w').write(orig); rc, err, applied = rc0, err0, applied0
    return rc, err, applied


def _operand_end(line, i):
    """end index of the unary expression starting at i: an identifier / literal / parenthesised group, then calls, subscripts, . and -> members"""
    n = len(line)
    while i < n and line[i] == ' ': i += 1
    if i < n and line[i] == '(':
        d = 0
        while i < n:
            d += (line[i] == '(') - (line[i] == ')'); i += 1
            if d == 0: break
    else:
        m = re.match(r'[A-Za-z_]\w*(?:::\w+)*|0[xX][0-9A-Fa-f]+[uUlL]*|\d+[uUlL]*', line[i:])
        if not m: return None
        i += m.end()
    while i < n:
        if line[i] in '([':
            close = ')' if line[i] == '(' else ']'; d = 0
            while i < n:
                d += (line[i] in '([') - (line[i] in ')]'); i += 1
                if d == 0: break
        elif line.startswith('->', i) or (line[i] == '.' and i + 1 < n and (line[i + 1].isalpha() or line[i + 1] == '_')):
            i += 2 if line[i] == '-' else 1
            m = re.match(r'[A-Za-z_]\w*', line[i:])
            if not m: break
            i += m.end()
        else: break
    return i


def int_to_ptr(path, warn_fn, rounds=6):
    """`(T*)<int expression>` makes a HOST pointer from a guest address (sign-extended, then dereferenced: crash or garbage). clang's
    -Wint-to-pointer-cast names each such cast; its operand is wrapped in gm_fromguest(), which maps the guest address. Returns the number wrapped."""
    total = 0
    for _ in range(rounds):
        err = warn_fn(path)
        sites = sorted({(int(m.group(1)), int(m.group(2))) for m in re.finditer(r':(\d+):(\d+): warning: cast to .* from smaller integer type', err)}, reverse=True)
        if not sites: break
        L = open(path).read().split('\n'); done = 0
        for ln, col in sites:
            line = L[ln - 1]; c = col - 1
            if c >= len(line) or line[c] != '(': continue
            d = 0; j = c
            while j < len(line):
                d += (line[j] == '(') - (line[j] == ')'); j += 1
                if d == 0: break
            e = _operand_end(line, j)
            if e is None or line[j:e].strip().startswith('gm_fromguest'): continue
            cast = line[c:j]; mp = re.match(r'^\(\s*((?:const\s+)?[A-Za-z_]\w*)\s*\*\s*\*\s*\)$', cast)
            if mp: cast = '(GP(%s)*)' % mp.group(1)   # a pointer stored in guest memory is a 4-byte guest cell, not a host T*
            L[ln - 1] = line[:c] + cast + 'gm_fromguest(' + line[j:e].strip() + ')' + line[e:]; done += 1
        if not done: break
        open(path, 'w').write('\n'.join(L)); total += done
    return total


def float_to_unsigned(path, ast_fn):
    """`(unsigned)f` with a NEGATIVE float: GCC 2.95 on PowerPC converts through a signed fctiwz (wraps), clang on arm64 uses fcvtzu (clamps
    to 0). When clang's AST shows any float->unsigned conversion in the unit, every explicit unsigned cast becomes gm_ucast<T>(x) (gm.h:
    floats go through int, integers convert as before), which is exact by type, also inside macro arguments. Returns the casts rewritten."""
    dump = ast_fn(path)
    if not any('<FloatingToIntegral>' in l and re.search(r"'(?:const )?(?:unsigned [a-z ]+|unsigned|U8|U16|U32|u8|u16|u32)'", l) for l in dump.split('\n')): return 0
    L = open(path).read().split('\n'); n = 0
    for i, line in enumerate(L):
        if line.lstrip().startswith('#') or line.lstrip().startswith('//'): continue
        out = ''; k = 0
        for m in re.finditer(r'(?<![\w>])\((\s*(?:unsigned(?:\s+(?:int|char|short))?|U8|U16|U32|u8|u16|u32)\s*)\)(?!\s*\(\s*int\s*\))', line):
            if m.start() < k: continue
            e = _operand_end(line, m.end())
            if e is None: continue
            out += line[k:m.start()] + 'gm_ucast<%s>(%s)' % (m.group(1).strip(), line[m.end():e].strip()); k = e; n += 1
        if k: L[i] = out + line[k:]
    if n: open(path, 'w').write('\n'.join(L))
    return n
