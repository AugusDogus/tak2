"""stack_locals.py - locals whose address is handed to a guest callee live on the GUEST stack in the host build.

A host stack object is not addressable by guest code. For a function-level local `T x;` / `T x = e;` / `T x[N];` that appears as `&x` (or, for arrays, as a bare name)
in the arguments of a call to another game function, the declaration is rewritten to a reference into memory carved out of the guest stack (GmStackScope in gm.h:
r1 is lowered for the duration of the function, so nested guest calls use the stack below). Scalars and pointers become big-endian cells (port::Ty), structs of
portable members stay as they are. Declarations inside nested blocks are carved at the point of declaration (not inside loops). Anything else (loop bodies, brace initialisers) raises ValueError and the function stays interpreted.
"""
import re

CTOR = re.compile(r'^(\s*)((?:const\s+)?(?:Vec2f|Vec3f|Vec4f|Mtx33|Mtx34|Mtx44|Quat|Box))\s+([A-Za-z_]\w*)\s*\(((?![^;{}]*\b(?:const|struct)\b)(?![^;{}]*&\s*[A-Za-z_]\w*\s*[,)])[^;{}]+)\)\s*;\s*(//.*)?$')   # `Vec3f p(x, y, z);` constructor-call form of a math local
DECL = re.compile(r'^(\s*)((?:unsigned\s+|signed\s+|const\s+|struct\s+)*[A-Za-z_]\w*(?:\s*\*+)?)\s*\b([A-Za-z_]\w*)\s*(\[([^\]]*)\](?:\s*\[[^\]]*\])*)?\s*(?:=\s*(\{[^{}]*\}|[^;{]*?))?\s*;\s*(//.*)?$')   # [N] or [N][M]... (group 5: the first dimension)
CALL = re.compile(r'\bfn_[0-9A-F]{8}\s*\(')
GUEST_METHODS = set()   # names of virtual methods (set by xform from the original source): calls to them go through the guest vtable, like fn_X
KEYWORDS = {'return', 'delete', 'new', 'goto', 'else', 'case', 'typedef', 'extern', 'static'}


def _transform(lines, fn, reflow=False):
    # locate the function head and body
    head = next((i for i, l in enumerate(lines) if re.search(r'\b%s\s*\(' % fn, l) and 'extern "C"' in l and not l.rstrip().endswith(';')), None)
    if head is None:   # a definition inside an `extern "C" { ... }` block: a return type before the name, not a prototype, not a call
        head = next((i for i, l in enumerate(lines) if re.match(r'^\s*(?:static\s+|inline\s+)*[A-Za-z_][\w\s\*&:<>]*?[\s\*&]%s\s*\(' % fn, l) and not l.rstrip().endswith(';') and not re.match(r'^\s*(return|if|while|for)\b', l)), None)
    if head is None: return None
    ob = head
    while '{' not in lines[ob]: ob += 1
    depth = 0; end = None
    for i in range(ob, len(lines)):
        depth += lines[i].count('{') - lines[i].count('}')
        if depth == 0 and i >= ob: end = i; break
    if end is None: return None
    if reflow and end > ob:   # one statement per line inside the body: join statements spread over lines, split lines holding several statements / one-line blocks
        body_ = _reflow(lines[ob + 1:end])
        if body_ is None: return None
        lines = lines[:ob + 1] + body_ + lines[end:]; end = ob + 1 + len(body_)
    if end == ob and reflow:
        l = lines[ob]; o = l.index('{'); c = l.rindex('}')
        body_ = _reflow([l[o + 1:c]])
        if body_ is None or len(body_) < 2: return None
        lines = lines[:ob] + [l[:o + 1]] + body_ + [l[c:]] + lines[ob + 1:]; end = ob + 1 + len(body_)
    if end == ob:   # the whole function on one line: reflow its body into one statement per line so the per-line matchers below see the declarations
        l = lines[ob]; o = l.index('{'); c = l.rindex('}')
        inner = l[o + 1:c]; stmts = []; cur = ''; d = 0; q = False
        for ch in inner:
            if ch == '"' and not cur.endswith('\\'): q = not q
            if not q:
                if ch in '({[': d += 1
                elif ch in ')}]': d -= 1
            cur += ch
            if ch in ';}' and d == 0 and not q: stmts.append(cur.strip()); cur = ''
        if cur.strip(): stmts.append(cur.strip())
        if len(stmts) < 2: return None
        lines = lines[:ob] + [l[:o + 1]] + ['    ' + x for x in stmts] + [l[c:]] + lines[ob + 1:]
        end = ob + 1 + len(stmts) + 0; end = ob + len(stmts) + 1
    # `T a, *b, c[4] = {..}, d = e;` -> one declaration per line (pointer stars and array suffixes stay with their declarator); a multi-name line was
    # skipped by the matchers below, so an out-parameter declared beside another local stayed on the host stack (fn_80244D8C `int v20, v24`, FIXER 2026-10-07)
    def _split_top(t):
        out, d, cur = [], 0, ''
        for ch in t:
            if ch in '([{': d += 1
            elif ch in ')]}': d -= 1
            if ch == ',' and d == 0: out.append(cur); cur = ''
            else: cur += ch
        out.append(cur); return [x.strip() for x in out]
    k = ob + 1
    _one = re.compile(r'^\s*(?:unsigned\s+|signed\s+|const\s+|struct\s+|volatile\s+)*[A-Za-z_][\w:<>]*(?:\([^()]*\))?\s+\**\s*[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*(?:=[^;{}]*)?$')
    while k < end:   # `struct Hit { ... } h;` -> `struct Hit { ... };` + `Hit h;` (the declaration alone is then carved like any local)
        mh = re.match(r'^(\s*)struct\s+([A-Za-z_]\w*)\s*(\{[^{}]*\})\s*([A-Za-z_]\w*)\s*;\s*(//.*)?$', lines[k])
        if mh:
            lines = lines[:k] + ['%sstruct %s %s;' % (mh.group(1), mh.group(2), mh.group(3)), '%s%s %s;%s' % (mh.group(1), mh.group(2), mh.group(4), ('   ' + mh.group(5)) if mh.group(5) else '')] + lines[k + 1:]
            end += 1; k += 2; continue
        k += 1
    k = ob + 1
    _list = re.compile(r'^\s*(?:unsigned\s+|signed\s+|const\s+)*[A-Za-z_]\w*\s+\**\s*[A-Za-z_]\w*(?:\s*,\s*\**\s*[A-Za-z_]\w*)+\s*$')   # `float a, b` (split further below)
    while k < end:   # `int a; int b;` on one line (FIXER's splits of `int a, b;`, 2026-10-07): one declaration per line
        code, _, cm_ = lines[k].partition('//')
        pieces = [x for x in code.split(';')]
        if len(pieces) >= 3 and not pieces[-1].strip() and all((_one.match(x) or (reflow and _list.match(x))) and x.split()[0] not in KEYWORDS and x.split()[0] not in ('return', 'goto', 'else') for x in pieces[:-1]):
            ind = re.match(r'^(\s*)', lines[k]).group(1)
            new_l = [ind + x.strip() + ';' for x in pieces[:-1]]
            if cm_: new_l[-1] += '   //' + cm_
            lines = lines[:k] + new_l + lines[k + 1:]; end += len(new_l) - 1
        k += 1
    k = ob + 1
    while k < end:
        mm = re.match(r'^(\s*)((?:unsigned\s+|signed\s+|const\s+|struct\s+|volatile\s+)*[A-Za-z_][\w:<>]*(?:\([^()]*\))?)\s+([^;]+);\s*(//.*)?$', lines[k])
        parts = _split_top(mm.group(3)) if mm else []
        ok = mm and len(parts) >= 2 and mm.group(2).split()[0] not in KEYWORDS and mm.group(2).strip() not in ('return', 'goto', 'else') and \
            all(re.match(r'^\**\s*[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*(?:=.*)?$', x, re.S) for x in parts)
        if ok:
            ind, ty, cm = mm.group(1), mm.group(2), mm.group(4) or ''
            new_l = ['%s%s %s;' % (ind, ty, x) for x in parts]
            if cm: new_l[-1] += '   ' + cm
            lines = lines[:k] + new_l + lines[k + 1:]
            end += len(parts) - 1; k += len(parts)
        else: k += 1
    body = lines[ob + 1:end]
    text = '\n'.join(body)
    # names whose address escapes into a game-function call
    esc = set(); bare = set()
    # any `&local` whose value can reach guest memory: as a call argument, stored (`lbl = &w`, the display-list writer), or handed to an inline helper
    for m in re.finditer(r'(?:^|[(,=+\-*/<>!|?:{;]|return)\s*&\s*([A-Za-z_]\w*)', text):   # `x & m` (an operand before the &) is a bitwise and
        # inside the argument list of a call to a host inline helper (not fn_X): the helper gets a host pointer, fine
        d = 0; k = m.start(1); callee = None
        while k > 0:
            k -= 1
            if text[k] == ')': d += 1
            elif text[k] == '(':
                if d == 0:
                    mm = re.search(r'([A-Za-z_]\w*)\s*$', text[:k]); callee = mm.group(1) if mm else None; break
                d -= 1
            elif text[k] in ';{}': break
        if callee and not callee.startswith('fn_') and callee not in GUEST_METHODS and callee not in ('if', 'while', 'for', 'return', 'switch'): continue
        esc.add(m.group(1))
    call_re = re.compile(r'\b(?:fn_[0-9A-F]{8}' + ''.join('|' + re.escape(g) for g in sorted(GUEST_METHODS)) + r')\s*\(')
    for m in call_re.finditer(text):
        i = m.end(); d = 1; j = i
        while j < len(text) and d: d += (text[j] == '(') - (text[j] == ')'); j += 1
        args = text[i:j - 1]
        for a in re.findall(r'&\s*([A-Za-z_]\w*)', args): esc.add(a)
        for a in re.findall(r'(?<![\w&.>])([A-Za-z_]\w*)(?=\s*(?:,|$|\+))', args): bare.add(a)   # bare names count only for arrays (they decay to a pointer)
    def dm(l):
        m = DECL.match(l)
        if m: return m
        c = CTOR.match(l)
        if not c: return None
        class M:   # the same groups DECL exposes: 1 indent, 2 type, 3 name, 4 array, 5 n, 6 init
            def __init__(s, g): s.g = g
            def group(s, i): return s.g[i]
        return M({1: c.group(1), 2: c.group(2), 3: c.group(3), 4: None, 5: None, 6: c.group(4)})
    decls = {m.group(3) for l in body for m in [dm(l)] if m}
    for m in CALL.finditer(text):   # `fn(local.member, ...)` / `fn(&local.member)`: a member (array) of a local object escapes with the object
        i = m.end(); d = 1; j = i
        while j < len(text) and d: d += (text[j] == '(') - (text[j] == ')'); j += 1
        for a in re.findall(r'(?<![\w.>])([A-Za-z_]\w*)\s*\.\s*\w+', text[i:j - 1]):
            if a in decls: esc.add(a)
    arrays = {m.group(3) for l in body for m in [dm(l)] if m and m.group(4)}
    esc |= bare & arrays
    # an array that decays to a pointer ANYWHERE (passed to a host helper or inline function, assigned, returned) may end up stored in guest memory:
    # fn_80252904 passed `char M[0x14]` to an inline helper that linked it into a global pool list (pool+0x30 = M), so the guest list held a truncated
    # host stack address (bad reads at ...FFC in the opening, f4788). Moving an array to the guest stack is always safe (a reference to an array keeps sizeof).
    char_arrays = {m.group(3) for l in body for m in [dm(l)] if m and m.group(4) and m.group(2).split()[-1] in ('char', 'u8', 'U8', 's8', 'S8')}   # byte records (F() access): moving them changes no types
    for nm in char_arrays:
        for mm in re.finditer(r'(?<![\w.>&])' + re.escape(nm) + r'\b(?!\s*\[)', text):
            if re.search(r'sizeof\s*\(\s*$', text[:mm.start()]): continue
            esc.add(nm); break
    if not esc: return None
    out = list(lines); changed = False
    body_indent = None
    # enclosing block headers per body line: a declaration inside a loop would carve a new guest stack slot on every iteration
    in_loop = []; stack = []; prev = ''
    for l in body:
        in_loop.append(any(re.search(r'\b(for|while|do)\b', h) for h in stack))
        for ch_i, ch in enumerate(l):
            if ch == '{': stack.append(l[:ch_i].strip() or prev)
            elif ch == '}' and stack: stack.pop()
        if l.strip() and l.strip() != '{': prev = l.strip()
    for k, l in enumerate(body):
        m = dm(l)
        if not m or m.group(3) not in esc or m.group(2).split()[0] in KEYWORDS: continue
        ind, ty, name, isarr, n, init = m.group(1), m.group(2).strip(), m.group(3), m.group(4), m.group(5), m.group(6)
        if body_indent is None: body_indent = len(ind)
        blk = ('GmStackScope gm_blk_%s_; ' % name) if in_loop[k] else ''   # per-iteration scope: the carve-out is released at the end of the loop body
        if ty.split()[-1] in ('char',) or ty.strip() in ('U8', 'S8', 'u8', 's8', 'const U8', 'const S8'): ty_expr = ty   # one byte: no byte order (a Be<u8> cell would not convert to U8*)
        else: ty_expr = 'typename port::Ty<%s>::type' % ty
        if isarr:
            dims = re.findall(r'\[([^\]]*)\]', isarr); dd = ''.join('[%s]' % x for x in dims); cnt = ' * '.join('(%s)' % x for x in dims)
            if init is not None and not (init.startswith('{') and len(dims) == 1 and dims[0].strip()): raise ValueError('array %s with initialiser' % name)
            new = '%sT_%s_ (&%s)%s = *(T_%s_(*)%s)GmStackScope::alloc(sizeof(T_%s_) * %s);' % (ind, name, name, dd, name, dd, name, cnt)
            if init is not None:   # `T a[N] = {x, y}`: zero the carve-out, then copy the listed elements (C aggregate semantics)
                new += ' memset(&%s, 0, sizeof(%s)); { const T_%s_ i_%s_[] = %s; for (unsigned k_ = 0; k_ < sizeof(i_%s_) / sizeof(i_%s_[0]); k_++) %s[k_] = i_%s_[k_]; }' % (name, name, name, name, init, name, name, name, name)
            pre = '%susing T_%s_ = %s;' % (ind, name, ty_expr)
            out[ob + 1 + k] = ind + blk + pre.lstrip() + ' ' + new.lstrip()
        else:
            pre = '%susing T_%s_ = %s;' % (ind, name, ty_expr)
            ctor = (init if init.startswith('{') else '(%s)' % init) if init else ''   # `T x = {..}`: aggregate initialisation in place
            out[ob + 1 + k] = '%s%s T_%s_& %s = *new (GmStackScope::alloc(sizeof(T_%s_))) T_%s_%s;' % (ind + blk + pre.lstrip(), '', name, name, name, name, ctor)
        changed = True
    if not changed: return None
    out.insert(ob + 1, '    GmStackScope gm_scope;')
    return out


def _reflow(body):
    """statements one per line: join a statement whose parentheses span lines, split after `;` / block braces outside parentheses,
    brace initialisers and struct bodies; None when the text is not understood (unbalanced)"""
    text = '\n'.join(body)
    out = []; cur = ''; par = 0; stack = []; q = None; i = 0
    while i < len(text):
        ch = text[i]
        if q:
            cur += ch
            if ch == '\\' and i + 1 < len(text): cur += text[i + 1]; i += 2; continue
            if ch == q: q = None
            i += 1; continue
        if ch in '"\'': q = ch; cur += ch; i += 1; continue
        if text.startswith('//', i):
            j = text.find('\n', i); j = len(text) if j < 0 else j
            cur += text[i:j]; i = j; continue
        if ch == '\n':
            if par == 0 and not any(k_ != 'b' for k_ in stack) and cur.strip() == '': cur = ''
            elif par == 0 and not any(k_ != 'b' for k_ in stack) and re.search(r'(//.*|[;{}])\s*$', cur): out.append(cur); cur = ''
            else: cur += ' '
            i += 1; continue
        if ch == '(': par += 1
        elif ch == ')': par -= 1
        if par < 0: return None
        if ch == '{':
            plain = cur.rstrip()
            kind = 'n' if (par > 0 or plain.endswith('=') or plain.endswith(',') or plain.endswith('{') and stack and stack[-1] != 'b' or re.search(r'\b(struct|class|union|enum)\b[^;{}()]*$', plain)) else 'b'
            stack.append(kind); cur += ch
            if kind == 'b' and par == 0 and not any(k_ != 'b' for k_ in stack[:-1]): out.append(cur); cur = ''
            i += 1; continue
        if ch == '}':
            if not stack: return None
            kind = stack.pop()
            if kind == 'b' and par == 0 and not any(k_ != 'b' for k_ in stack):
                if cur.strip(): out.append(cur)
                cur = '}'
                j = i + 1
                while j < len(text) and text[j] in ' \t': j += 1
                if text.startswith('//', j) or j >= len(text) or text[j] == '\n': pass
                else: out.append(cur); cur = ''
                i += 1; continue
            cur += ch; i += 1; continue
        cur += ch
        if ch == ';' and par == 0 and not any(k_ != 'b' for k_ in stack):
            j = i + 1
            while j < len(text) and text[j] in ' \t': j += 1
            if not text.startswith('//', j): out.append(cur); cur = ''
        i += 1
    if cur.strip(): out.append(cur)
    if par or stack or q: return None
    base = min((len(l) - len(l.lstrip()) for l in body if l.strip()), default=4)
    return [(' ' * base) + l.strip() if not l.startswith(' ') else (' ' * base) + l.strip() for l in out if l.strip()]


def transform(lines, fn):
    """the plain per-line pass; the reflowed pass (one statement per line) is used only when it puts MORE locals on the guest stack, so units
    that already convert keep their exact output. Static inline helpers of the unit get the same treatment (fn_8001FDC4: `Mtx44 R` in
    ScaleModel goes to fn_8000FBA0 by address); the helper's own GmStackScope releases its carve-outs when the helper returns."""
    out = _transform_one(lines, fn)
    cur = out if out is not None else list(lines)
    for h in _helpers(cur, fn):
        r = _transform_one(cur, h)
        if r is not None: cur = r; out = r
    return out


def _helpers(lines, fn):
    text = '\n'.join(lines); names = []
    for m in re.finditer(r'(?m)^\s*static\s+(?:inline\s+)?[A-Za-z_][\w\s\*&:<>,]*?[\s\*&]([A-Za-z_]\w*)\s*\([^;{]*\)\s*(?:const\s*)?\{', text):
        n = m.group(1)
        if n != fn and n not in names and n not in ('if', 'while', 'for', 'switch', 'return') and len(re.findall(r'(?m)^\s*static\s[^;{]*\b%s\s*\(' % n, text)) == 1: names.append(n)
    return names


def _transform_one(lines, fn):
    a = _transform(list(lines), fn, False)
    try: b = _transform(list(lines), fn, True)
    except ValueError: b = None
    carved = lambda x: set(re.findall(r'using T_(\w+)_ =', '\n'.join(x))) if x else set()
    return b if len(carved(b)) > len(carved(a)) else a
