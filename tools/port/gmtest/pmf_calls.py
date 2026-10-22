import re

# `(obj->*pmf)(args)`: a GCC 2.95 pointer-to-member call whose 8-byte member pointer lives in guest memory -> gm_pmf_call<R>(obj, &(pmf), args)
# (gm.h walks the guest layout). R comes from the unit's `typedef R (T::*NAME)(...)`: the typedef named in F(NAME, ...)/PORT_F(NAME, ...) when the
# member expression is such a view, else the unit's only PMF typedef. Shapes it cannot type are left alone (the scan then flags them).
_TYPEDEF = re.compile(r'typedef\s+([\w\s\*]+?)\s*\(\s*(\w+)\s*::\s*\*\s*(\w+)\s*\)\s*\(([^)]*)\)\s*;')

def _match_back(s, i):   # s[i] == ')'... no: index of the '(' that encloses position i at depth 0, or -1
    d = 0
    for k in range(i - 1, -1, -1):
        if s[k] == ')': d += 1
        elif s[k] == '(':
            if d == 0: return k
            d -= 1
    return -1

def _match_fwd(s, i):   # s[i] == '(' -> index after the matching ')', or -1
    d = 0
    for k in range(i, len(s)):
        if s[k] == '(': d += 1
        elif s[k] == ')':
            d -= 1
            if d == 0: return k + 1
    return -1

def rewrite_pmf_calls(text):
    if '->*' not in text: return text
    tds = {m.group(3): m.group(1).strip() for m in _TYPEDEF.finditer(text)}
    out = text; pos = 0
    while True:
        i = out.find('->*', pos)
        if i < 0: break
        if re.match(r'\s*//', out[out.rfind('\n', 0, i) + 1:i]): pos = i + 3; continue
        o = _match_back(out, i)
        if o < 0: pos = i + 3; continue
        c = _match_fwd(out, o)
        if c < 0 or out[c:c + 1] != '(': pos = i + 3; continue
        a = _match_fwd(out, c)
        if a < 0: pos = i + 3; continue
        obj = out[o + 1:i].strip(); mem = out[i + 3:c - 1].strip(); args = out[c + 1:a - 1].strip()
        m = re.match(r'(?:PORT_)?F\s*\(\s*(\w+)\s*,', mem)
        ret = tds.get(m.group(1)) if m else (next(iter(tds.values())) if len(tds) == 1 else None)
        if ret is None: pos = i + 3; continue
        rep = 'gm_pmf_call<%s>(%s, &(%s)%s)' % (ret, obj, mem, (', ' + args) if args else '')
        out = out[:o] + rep + out[a:]; pos = o + len(rep)
    return out

def host_pmf_types(text):
    """`typedef R (T::*NAME)(...)` -> `typedef GmPmf NAME;` (8 bytes, the guest layout): a host member pointer is 16 bytes, so a PMF field in a
    guest struct put every later member at the wrong offset (fn_801860C4, FIXER 2026-10-07). Calls were already rewritten to gm_pmf_call, which
    takes the guest address; any `->*` left over now fails to compile instead of running on a host-sized member pointer."""
    return _TYPEDEF.sub(lambda m: 'typedef GmPmf %s;   // was: %s' % (m.group(3), re.sub(r'\s+', ' ', m.group(0))), text)
