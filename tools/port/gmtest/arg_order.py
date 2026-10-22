import re

# g++ 2.95 evaluates call / constructor arguments RIGHT TO LEFT; clang evaluates them left to right. When one statement passes the result of the
# SAME callee more than once (stack pops: `Vec3f A(pop(o), pop(o), pop(o))` pops z first, fn_801DBD1C, FIXER 2026-10-07) the order is visible.
# Such a statement is split: the arguments go into temporaries declared in right-to-left order, then the call/declaration uses them.
# Only single-line statements whose top-level arguments are all calls of one repeated function are rewritten (pure getters like sin/cos
# called with different arguments are left alone: their order does not matter).
STMT = re.compile(r'^(\s*)((?:[A-Za-z_][\w:<>]*\s+)?)([A-Za-z_][\w.\->]*)\s*\((.*)\)\s*;(\s*(?://.*)?)$')

def _split_top(s):
    out, d, cur = [], 0, ''
    for ch in s:
        if ch in '([{': d += 1
        elif ch in ')]}': d -= 1
        if ch == ',' and d == 0: out.append(cur); cur = ''
        else: cur += ch
    out.append(cur)
    return [x.strip() for x in out]

def fix_arg_order(lines):
    out, n = [], 0
    for l in lines:
        m = STMT.match(l)
        if m and m.group(3) not in ('if', 'while', 'for', 'switch', 'return', 'sizeof'):
            args = _split_top(m.group(4))
            heads = [re.match(r'^([A-Za-z_]\w*)\s*\(.*\)$', a) for a in args]
            if len(args) >= 2 and all(heads) and len(set(args)) == 1 and not re.match(r'^(?:F|PORT_F|K|GP|GFN|__builtin\w*|sizeof|offsetof)$', heads[0].group(1)):   # the SAME call repeated: a stateful pop/read
                ind = m.group(1); k = n; n += 1
                for i in reversed(range(len(args))): out.append('%sauto argo%d_%d = %s;   // right-to-left like g++ 2.95 (arg_order.py)' % (ind, k, i, args[i]))
                out.append('%s%s%s(%s);%s' % (ind, m.group(2), m.group(3), ', '.join('argo%d_%d' % (k, i) for i in range(len(args))), m.group(5)))
                continue
        out.append(l)
    return out, n
