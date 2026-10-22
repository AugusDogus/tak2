import re

# `(char*)x` where x may hold a GUEST address as an integer (a callee result declared int, `(int)` round trips through
# locals, table entries, 0): wrap the cast operand in gm_fromguest(), which is from_guest() for integers (and integer
# Be<>/Ref<> cells) and a pass-through for pointers. Scalar pointer casts only; typed-struct pointer casts are judged elsewhere.
I2P_CAST = re.compile(r'\(\s*(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:char|short|int|long|void|float|u8|u16|u32|s8|s16|s32|U8|S8|U16|S16|U32|S32|F32)\s*\*\s*\)')
_TYPEWORD = re.compile(r'^(?:const\s+)?(?:unsigned|signed|int|char|short|long|float|double|void|u8|u16|u32|s8|s16|s32|U8|S8|U16|S16|U32|S32|F32)(?:\s+(?:int|char|short|long))?\s*\**$|^\w+\s*\*+$')

def _group(l, i, o, c):   # l[i] == o; index after the matching c, or -1
    d = 0
    for k in range(i, len(l)):
        if l[k] == o: d += 1
        elif l[k] == c:
            d -= 1
            if d == 0: return k + 1
    return -1

def _operand_end(l, i):
    # the cast operand starting at l[i]: [unary prefixes] [more casts] primary postfix*; returns the end index or -1
    n = len(l)
    while i < n and l[i] == ' ': i += 1
    while i < n and l[i] in '*&-~!': i += 1
    while i < n and l[i] == ' ': i += 1
    if i >= n: return -1
    if l[i] == '(':
        j = _group(l, i, '(', ')')
        if j < 0: return -1
        inner = l[i + 1:j - 1].strip()
        k = j
        while k < n and l[k] == ' ': k += 1
        if _TYPEWORD.match(inner) and k < n and (l[k].isalnum() or l[k] in '_(&*~!'):   # another cast: keep going
            return _operand_end(l, j)
        i = j
    elif l[i].isalpha() or l[i] == '_':
        m = re.match(r'\w+', l[i:]); i += m.end()
        if m.group(0) == 'operator':   # (char*)operator new(0x28) / operator new[](n)
            m2 = re.match(r'\s*(?:new|delete)\s*(?:\[\s*\])?', l[i:])
            if not m2: return -1
            i += m2.end()
        if l[i:i + 1] == '<' and re.match(r'<[\w\s*,]+>', l[i:]):   # gm_new_obj<T>( / gm_new_arr<T>(
            i += re.match(r'<[\w\s*,]+>', l[i:]).end()
    elif l[i].isdigit():
        m = re.match(r'[0-9][\w.]*', l[i:]); i += m.end()
    else:
        return -1
    while i < n:   # postfix
        if l[i] == '(': j = _group(l, i, '(', ')')
        elif l[i] == '[': j = _group(l, i, '[', ']')
        elif l[i] == '.' and i + 1 < n and (l[i + 1].isalpha() or l[i + 1] == '_'): j = i + 1 + re.match(r'\w+', l[i + 1:]).end()
        elif l[i:i + 2] == '->' and i + 2 < n and (l[i + 2].isalpha() or l[i + 2] == '_'): j = i + 2 + re.match(r'\w+', l[i + 2:]).end()
        elif l[i:i + 2] in ('++', '--'): j = i + 2   # postfix increment: `(char*)(*t)++` casts the incremented value
        else: break
        if j < 0: return -1
        i = j
    return i

def _rewrite(code):
    res = ''; i = 0
    while True:
        m = I2P_CAST.search(code, i)
        if not m: res += code[i:]; break
        j = _operand_end(code, m.end())
        op = code[m.end():j].strip() if j > 0 else ''
        if j < 0 or not op or op == 'this' or op.startswith('gm_fromguest') or op.startswith('&'):
            res += code[i:m.end()]; i = m.end(); continue
        res += code[i:m.end()] + 'gm_fromguest(' + _rewrite(op) + ')'; i = j   # casts nested in the operand are wrapped too
    return res

# Struct pointer casts `(T*)expr` are left alone (a struct pointer is usually a host pointer already), EXCEPT when the operand is visibly integer
# address arithmetic: it contains an integer cast ((int), (unsigned), (U32), ...) or a shift. Such an operand holds a GUEST address (gm_addr(),
# a pointer field cast to int, a table base + index * size), and casting it straight to T* made a host pointer out of a guest address:
# fn_802D2DE0 `(Frame*)((idx << 4) + (int)t->frames)` crashed the experimental opening (signal 11 at the guest address 0x816E3A3E).
STRUCT_CAST = re.compile(r'\(\s*(?:const\s+)?(?:struct\s+)?[A-Za-z_]\w*\s*\*\s*\)')
INTISH = re.compile(r'\((?:\s*(?:unsigned\s+)?(?:int|long|u32|U32|S32|s32|unsigned)\s*)\)|<<|>>')
def _rewrite_struct(code):
    res = ''; i = 0
    while True:
        m = STRUCT_CAST.search(code, i)
        if not m: res += code[i:]; break
        pre = code[max(0, m.start() - 7):m.start()]
        j = _operand_end(code, m.end()) if not (I2P_CAST.match(code, m.start()) or re.search(r'\w$', pre) or pre.endswith('sizeof')) else -1
        op = code[m.end():j].strip() if j > 0 else ''
        if j < 0 or not op or 'gm_fromguest' in op or op.startswith('&') or not INTISH.search(op):
            res += code[i:m.end()]; i = m.end(); continue
        res += code[i:m.end()] + 'gm_fromguest(' + op + ')'; i = j
    return res

def fix_int_to_pointer_casts(text):
    out = []
    for l in text.split('\n'):
        if re.match(r'\s*(#|//)', l): out.append(l); continue
        code, comment = l, ''
        m = re.search(r'//', re.sub(r'"(?:[^"\\]|\\.)*"', lambda s: ' ' * len(s.group(0)), l))
        if m: code, comment = l[:m.start()], l[m.start():]
        out.append(_rewrite_struct(_rewrite(code)) + comment)
    return '\n'.join(out)
