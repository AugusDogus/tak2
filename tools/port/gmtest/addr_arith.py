import re
# The table-address idiom `T* e = (T*)(i * size); e += (int)table;` (the original's mult-first add, CLAUDE.md "Table entry address") computes a
# GUEST address in two steps. Converted literally, the first step turned a small integer into a host pointer and the second added a guest address
# (or, written `(long)table`, a 64-bit host pointer) to it: a host pointer 4 GB off (fn_802C5490, fn_80283FE4, fn_801CA6EC, fn_802C8C60 crashed
# live). The pair is merged into one guest computation, translated once: `T* e = (T*)gm_fromguest((u32)(i * size) + (u32)gm_addr((void*)(table)));`
DECL = re.compile(r'^(\s*)((?:const\s+)?[A-Za-z_][\w\s]*?\*+)\s*([A-Za-z_]\w*)\s*=\s*\(\s*(?:const\s+)?[A-Za-z_][\w\s]*\*+\s*\)\s*(.+?);\s*(//.*)?$')
ADD = re.compile(r'^\s*([A-Za-z_]\w*)\s*\+=\s*\(\s*(?:int|long|unsigned(?:\s+int)?|unsigned\s+long|u32|U32|S32)\s*\)\s*(.+?);\s*(//.*)?$')
def merge_address_arith(lines):
    out = []; i = 0; n = 0
    while i < len(lines):
        m = DECL.match(lines[i])
        if m and i + 1 < len(lines):
            a = ADD.match(lines[i + 1])
            if a and a.group(1) == m.group(3) and not m.group(4).strip().startswith(('gm_', '&')):
                ind, ty, name, expr = m.group(1), m.group(2).strip(), m.group(3), m.group(4)
                out.append('%s%s %s = (%s)gm_fromguest((u32)(%s) + (u32)gm_addr((void*)(%s)));   // guest address arithmetic (addr_arith.py)' % (ind, ty, name, ty, expr, a.group(2)))
                i += 2; n += 1; continue
        out.append(lines[i]); i += 1
    return out, n
