# xform.py - mechanical source transform for the guest-memory proof: src/game/fn_X.cpp -> host-buildable unit.
#   - drops the unit's own `#define F(...)` (gm.h supplies the byte-swapping one) and libc prototypes
#   - `extern T lbl_XXXXXXXX...;` -> `#define lbl_XXXXXXXX <typed view of guest address 0xXXXXXXXX>`
#   - emits stubs.cpp (every fn_XXXXXXXX callee becomes a call into gm_call) and invoke.cpp (entry wrapper)
# usage: xform.py FN [--override FILE]   (writes build/port/gm/FN/{unit,stubs,invoke}.cpp and meta.json)
import sys, os, re, json

R = os.getcwd()
LIBC = {'memset', 'memcpy', 'memmove', 'strcpy', 'strlen', 'strcmp', 'strcat', 'strncpy'}
SCALARS = {'char', 'signed char', 'unsigned char', 'short', 'unsigned short', 'int', 'unsigned', 'unsigned int', 'float', 'double', 'long', 'unsigned long'}
BYTE = {'char', 'signed char', 'unsigned char'}


def _load_sdk():
    out = {}
    try:
        for l in open(R + '/config/G2FE78/symbols.txt'):
            m = re.match(r'^([A-Za-z_]\w*) = \.text:0x([0-9A-Fa-f]{8});.*type:function', l)
            if m and not m.group(1).startswith(('fn_', 'lbl_', 'zz_')) and len(m.group(1)) > 3: out[m.group(1)] = m.group(2).upper()
    except OSError: pass
    return out
SDK = _load_sdk()   # SDK functions that carry real names (found by signature matching): callable by name through gm_call
CALLEE = r'(?:fn_[0-9A-F]{8}|' + '|'.join(sorted((re.escape(k) for k in SDK), key=len, reverse=True)) + r')' if SDK else r'fn_[0-9A-F]{8}'
def addr_of(name): return name[3:] if name.startswith('fn_') else SDK[name]

def is_proto(ret, params):
    """a callee PROTOTYPE, not a statement that happens to end in a call: the return part is a type (no `return`, no trailing operator operand) and
    every parameter is a type (not a global, a literal or an expression)"""
    r = ret.strip()
    if not r or re.search(r'\b(return|do|else|case|goto|throw|new|delete|sizeof|typedef)\b', r) or re.search(r'[=+\-/<>!&|?:]', r) or re.search(r'\w\s*\*\s*\w', r): return False
    for t in split_params(params):
        t = re.sub(r'=.*$', '', t.replace('...', '')).strip()   # default argument
        if not t: continue
        tt = t
        for _ in range(3): tt = re.sub(r'<[^<>]*>', '', tt)   # template arguments: Array<char*>*
        tt = re.sub(r'\b[A-Za-z_]\w*\s*\([^()]*\)', 'T', tt)   # macro types: GP(S32)*
        if re.match(r'^(lbl_|0x|\d)', t) or (re.search(r'->|[()\.=+/<>]', tt.replace('(*', '').replace('[', '').replace(']', '')) and '(*' not in t): return False
    return True

def scan_protos(text):
    # prototypes of fn_XXXXXXXX callees anywhere in the text (also inside one-line `extern "C" { ... }` blocks, with function-pointer parameters)
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = re.sub(r'//[^\n]*', ' ', text)
    out = {}
    for m in re.finditer(r'(?:^|[;{}])\s*(?:extern\s+(?:"C"\s+)?)?((?:const\s+)?(?:GP\([\w\s\*]*\)|[A-Za-z_])[\w\s\*]*?)\s*\b(' + CALLEE + r')\s*\(', text, re.M):
        i = m.end(); depth = 1; j = i
        while j < len(text) and depth:
            depth += (text[j] == '(') - (text[j] == ')'); j += 1
        k = j
        while k < len(text) and text[k].isspace(): k += 1
        if k < len(text) and text[k] == ';':
            ret = m.group(1).strip()
            if ret and ret.split()[-1] not in ('return', 'else', 'delete') and is_proto(ret, text[i:j - 1]):
                out[m.group(2)] = (ret, text[i:j - 1].strip())
    return out


def classify(t):
    t = re.sub(r'\bconst\b', '', t).strip()
    t = re.sub(r'\s+', ' ', t)
    if t.endswith('*') or '(*' in t: return 'ptr'
    if t == 'float': return 'float'
    if t == 'double': return 'double'
    if t == 'void': return 'void'
    return 'int'


KW = {'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed', 'void', 'const'}


BUILTIN_BASE = {'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed', 'void', 'const', 'bool', 'size_t',
                'S8', 'U8', 'S16', 'U16', 'S32', 'U32', 'F32', 'F64'}


floaty = set()   # struct names whose members are all floats (filled by struct_sizes)
SRET_SIZES = {'Vec2f': 8, 'Vec3f': 12, 'Vec4f': 16, 'Quat': 16, 'Mtx33': 36, 'Mtx34': 48, 'Mtx44': 64}
def struct_sizes(text):
    """sizes of the unit's own simple structs (scalar / portable members, arrays, nested known structs); unknown shapes are left out"""
    sz = dict(SRET_SIZES); floaty.clear(); floaty.update(SRET_SIZES); base = {'F32': 4, 'S32': 4, 'U32': 4, 'float': 4, 'int': 4, 'unsigned': 4, 'S16': 2, 'U16': 2, 'short': 2, 'S8': 1, 'U8': 1, 'char': 1, 'F64': 8, 'double': 8,
            'unsigned char': 1, 'signed char': 1, 'u8': 1, 's8': 1, 'unsigned short': 2, 'u16': 2, 's16': 2, 'unsigned int': 4, 'u32': 4, 's32': 4, 'long': 4, 'unsigned long': 4}
    def _bodies(t):   # (name, data-member text) of each `struct Name { ... }`; member functions (a `(` before their body or `;`) and their bodies dropped
        for m in re.finditer(r'\bstruct\s+(\w+)\s*\{', t):
            i = m.end(); d = 1; out = ''; cur = ''
            while i < len(t) and d:
                ch = t[i]
                if ch == '{':
                    if d == 1: cur = ''   # a member function body: drop its declarator too
                    d += 1
                elif ch == '}':
                    d -= 1
                    if d == 1: cur = ''; i += 1; continue
                elif d == 1:
                    cur += ch
                    if ch == ';':
                        if '(' not in cur: out += cur
                        cur = ''
                i += 1
            if d == 0: yield m.group(1), out
    for name_, body_ in _bodies(re.sub(r'//[^\n]*', '', text)):
        total = 0; align = 1; ok = True; allf = True
        for st in body_.split(';'):
            st = st.strip()
            if not st: continue
            mm = re.match(r'^((?:unsigned\s+|signed\s+)?\w+)\s+(\w+(?:\s*\[[^\]]*\])?(?:\s*,\s*\w+(?:\s*\[[^\]]*\])?)*)$', st)
            if not mm or mm.group(1) in ('virtual', 'return'): ok = False; break
            ty = mm.group(1); unit = base.get(ty, sz.get(ty))
            if ty not in ('F32', 'float') and ty not in floaty: allf = False
            if unit is None: ok = False; break
            al = min(unit, 4) if ty in base else 4
            for d in mm.group(2).split(','):
                d = d.strip(); n = 1
                am = re.match(r'^\w+\s*\[([^\]]*)\]$', d)
                if am:
                    try: n = int(eval(am.group(1), {}, {}))
                    except Exception: ok = False; break
                total = (total + al - 1) // al * al + unit * n; align = max(align, al)
            if not ok: break
        if ok and total:
            sz[name_] = (total + align - 1) // align * align
            if allf: floaty.add(name_)
    return sz
def abi_type(t):
    # Types in invoke.cpp / stubs.cpp: only the calling convention matters, so any pointer to a unit-local type becomes void*
    t = re.sub(r'\s+', ' ', t.strip())
    if '(*' in t:   # a callback parameter: pointers to unit-local types inside its signature become void* (only the ABI matters to the trampoline)
        return re.sub(r'\b([A-Za-z_]\w*)(\s*\*)', lambda m: m.group(0) if m.group(1) in BUILTIN_BASE else 'void' + m.group(2), t)
    ids = set(re.findall(r'[A-Za-z_]\w*', t))
    if ids <= BUILTIN_BASE: return t
    if '*' in t: return 'void*'
    if '&' in t: return 'void*'
    return 'int'   # an enum-like scalar typedef; by-value structs are not expected in these signatures


def split_params(s):
    s = s.strip()
    if s in ('', 'void'): return []
    out = []; parts = []; d = 0; cur = ''
    for ch in s:   # split at top-level commas only: `int (*)(const void*, const void*)` is one parameter
        if ch == '(': d += 1
        elif ch == ')': d -= 1
        if ch == ',' and d == 0: parts.append(cur); cur = ''
        else: cur += ch
    parts.append(cur)
    for p in parts:
        p = re.sub(r'=.*$', '', p)   # default argument
        p = re.sub(r'\(\s*\*\s*\w+\s*\)', '(*)', p)   # named function-pointer parameter
        toks = re.findall(r'\*|&|\w+', p)   # `const Vec3f&` (no name): the last token is '&', nothing to strip
        if len(toks) >= 2 and toks[-1] not in KW and toks[-1] not in ('*', '&') and re.match(r'[A-Za-z_]', toks[-1]) and p.rstrip().endswith(toks[-1]):   # `float (*)[4]`: the 4 is an array bound, not a name
            p = p[:p.rindex(toks[-1])]
        out.append(re.sub(r'\s+', ' ', p.strip()).replace(' *', '*'))
    return out


MULTI = re.compile(r'^(\s*)(extern\s+(?:"C"\s+)?)(const\s+)?([A-Za-z_][\w\s\*]*?)\s+(\*?\s*lbl_[0-9A-F]{8}(?:\[[^\]]*\])?(?:\s*,\s*\*?\s*lbl_[0-9A-F]{8}(?:\[[^\]]*\])?)+)\s*;(.*)$')


def expand_multi(line):
    if re.search(r';\s*extern\b', line) and line.count('{') == line.count('}') and not re.match(r'^\s*extern\s+"C"\s*\{', line):   # `extern char a[]; extern char* b;`: one declaration per line
        ind = re.match(r'^(\s*)', line).group(1)
        return [x for part in re.split(r'(?<=;)\s*(?=extern\b)', line) for x in expand_multi(ind + part.strip())]
    mb = re.match(r'^(\s*)extern "C"\s*\{(.*)\}\s*$', line)
    if mb and 'lbl_' in mb.group(2):
        out = [mb.group(1) + 'extern "C" {']
        for d in mb.group(2).split(';'):
            if d.strip(): out += expand_multi(mb.group(1) + d.strip() + ';')
        return out + [mb.group(1) + '}']
    fm = re.match(r'^(\s*)((?:extern\s+"C"\s+)?)((?:const\s+)?[A-Za-z_][\w\s\*]*?)\s+((?:\*\s*)?fn_[0-9A-F]{8}\s*\([^()]*\)(?:\s*,\s*(?:\*\s*)?fn_[0-9A-F]{8}\s*\([^()]*\))+)\s*;(.*)$', line)
    if fm:   # `void fn_A(), fn_B(int);`: one prototype per function (the prototype matchers read one per line)
        ind, ext, ty, decls, rest = fm.groups()
        parts = re.findall(r'(?:\*\s*)?fn_[0-9A-F]{8}\s*\([^()]*\)', decls)
        return ['%s%s%s %s;%s' % (ind, ext, ty, d.strip(), rest if i == 0 else '') for i, d in enumerate(parts)]
    m = MULTI.match(line)
    if not m: return [line]
    ind, ext, const, ty, decls, rest = m.groups()
    return ['%s%s%s%s %s;%s' % (ind, ext, const or '', ty, d.strip(), rest if i == 0 else '') for i, d in enumerate(decls.split(','))]


def conv_global(line):
    m = re.match(r'^(\s*)(?:extern\s+"C"\s+|extern\s+)(const\s+)?((?:GP\((?:[^()]|\([^()]*\))*\))|[A-Za-z_][\w\s\*]*?)\s*(\*?)\s*(?:\bconst\s+)?(lbl_([0-9A-F]{8}))((?:\[[^\]]*\])*)\s*;(.*)$', line)
    if not m: return None
    ind, const, ty, star, name, addr, arr, rest = m.groups()
    ty = ty.strip() + (' *' if star else '')
    ty = ty.replace(' *', '*').strip()
    a = '0x' + addr
    if arr:
        dims = re.findall(r'\[([^\]]*)\]', arr)
        inner = ''.join('[%s]' % d for d in dims[1:])
        if inner:   # multi-dimensional: pointer to an array of the inner dimensions, so lbl[i][j] works
            expr = '((%s(*)%s)GM(%s))' % (ty, inner, a)
        elif ty in BYTE or ty not in SCALARS and not ty.endswith('*'):
            expr = '((%s*)GM(%s))' % (ty, a)
        else:
            expr = '(BeArr<%s>(%s))' % (ty, a)
    else:
        if ty in SCALARS or ty.endswith('*'):
            expr = '(Ref<%s>(GM(%s)))' % (ty, a)
        else:
            expr = '(*(%s*)GM(%s))' % (ty, a)
    return '%s#define %s %s%s' % (ind, name, expr, rest)


def fix_pointer_casts(path):
    # `(int)ptr` / `(unsigned)ptr` truncate a 64-bit host pointer: wrap the operand in gm_addr() wherever clang reports it
    import subprocess
    txt = open(path).read()
    if not re.search(r'\((?:unsigned(?:\s+int)?|int|long|unsigned\s+long)\)', txt): return
    for _ in range(8):
        r = subprocess.run(['clang++', '-std=c++17', '-fsyntax-only', '-Wno-everything', '-I', R + '/tools/port/gmtest', '-I', R + '/include', '-include', 'stdarg.h', path], capture_output=True, text=True)
        lines = r.stderr.split('\n'); fixes = []
        for i, l in enumerate(lines):
            m = re.match(r'^[^:]+:(\d+):(\d+): error: cast from pointer to smaller type', l)
            if m and i + 2 < len(lines):
                caret = lines[i + 2]
                if '|' in caret: caret = caret.split('|', 1)[1]   # clang 15+ prefixes snippets with a "  NN | " gutter
                n = len(caret.strip())
                fixes.append((int(m.group(1)), int(m.group(2)), n))
        if not fixes: return
        src = open(path).read().split('\n')
        for ln, col, n in sorted(set(fixes), reverse=True):
            line = src[ln - 1]; seg = line[col - 1: col - 1 + n]
            mm = re.match(r'^\(([\w\s]+)\)\s*(.+)$', seg)
            if not mm: return
            src[ln - 1] = line[:col - 1] + '(%s)gm_addr(%s)' % (mm.group(1), mm.group(2)) + line[col - 1 + n:]
        open(path, 'w').write('\n'.join(src))


PORTABLE = [False]   # set per unit: the unit uses port/types.h (GP() available)
def rewrite_newdelete(l):
    # new/delete EXPRESSIONS allocate from the game's heap (gm_new_obj & co. in gm.h); operator new/delete function definitions are renamed elsewhere
    if re.match(r'\s*//', l) or re.search(r'operator\s+(new|delete)', l): return l
    l = re.sub(r'\bdelete\s*\[\s*\]\s*([^;]+?)\s*;', r'gm_delete_arr(\1);', l)
    l = re.sub(r'\bdelete\s+(?!\[)(\(?[^;{}]+?\)?)\s*;', r'gm_delete_obj(\1);', l)
    def _arr(m):   # an array of POINTERS in guest memory holds 4-byte guest pointers: GP(T) cells (a host T* is 8 bytes and the wrong type)
        t = m.group(1).strip()
        if PORTABLE[0] and t.endswith('*'):
            base = t[:-1].strip()
            t = 'GP(%s)' % base
        return 'gm_new_arr<%s>(%s)' % (t, m.group(2))
    l = re.sub(r'\bnew\s+((?:unsigned\s+|const\s+)*[A-Za-z_]\w*(?:\s*\*)*)\s*\[([^\]]*)\]', _arr, l)
    l = re.sub(r'\bnew\s+([A-Za-z_]\w*(?:<[^<>;]*>)?)\s*\(', r'gm_new_obj<\1>(', l)
    l = re.sub(r'\bnew\s+([A-Za-z_]\w*)\b(?!\s*[\(\[<])', r'gm_new_obj<\1>()', l)
    return l


def main():
    sys.path.insert(0, R + '/tools/port/gmtest')
    fn = sys.argv[1]
    src = sys.argv[sys.argv.index('--override') + 1] if '--override' in sys.argv else R + '/src/game/%s.cpp' % fn
    out = R + '/build/port/gm/%s' % fn
    os.makedirs(out, exist_ok=True)
    text = open(src).read()
    PORTABLE[0] = 'port/types.h' in text
    def _inline_virtual_headers(t):   # game headers that declare VIRTUAL classes (widget.h ...) are pasted into the unit so the vtable twin rewrites them
        def rep(m):
            if m.group(1) in ('game/vtab.h', 'game/vtab_host.h'): return m.group(0)   # the twin machinery itself
            hp = R + '/include/' + m.group(1)
            try: h = open(hp).read()
            except OSError: return m.group(0)
            if not re.search(r'\bvirtual\b', h): return m.group(0)
            h = re.sub(r'#ifdef TAK2_HOST\s*\n\s*#error[^\n]*\n\s*#endif\s*\n', '', h)
            return '// ---- inlined %s (virtual classes: host twin) ----\n%s\n// ---- end %s ----' % (m.group(1), h, m.group(1))
        return re.sub(r'(?m)^\s*#include\s+"(game/[\w]+\.h)"', rep, t)
    text = _inline_virtual_headers(text)
    text = re.sub(r'"[ \t]*\n[ \t]*"', '', text)   # "abc" <newline> "def": one literal (each line is rewritten on its own)
    if 'game/vtab.h' in text or re.search(r'\bvirtual\b', re.sub(r'//[^\n]*', '', text)):   # virtual-slot classes (vtab.h or plain `virtual`): host twin through the guest vtable (tools/port/gmtest/vtab_twin.py); a host vtable on a guest object would read the guest vptr as a host pointer
        import vtab_twin
        try: text = vtab_twin.transform(text) or text
        except ValueError as e: raise SystemExit('vtab twin: %s' % e)
    text = re.sub(r'__attribute__\s*\(\(\s*section\s*\(\s*"[^"]*"\s*\)\s*\)\)', '', text)   # the matching build's section placement means nothing on the host
    # `typedef R (*Fn)(A);` used as the type of a guest view (F(Fn, p, off)): the cell holds a GUEST code address; calling it as a host function
    # pointer jumps into guest memory (fn_801BA0CC's heap callbacks, 2026-10-11). Such typedefs become GFnPtr<R(A)> (callable, goes through gm_call).
    for m_ in list(re.finditer(r'(?m)^(\s*)typedef\s+([^;()]+?)\s*\(\s*\*\s*(\w+)\s*\)\s*\(([^;]*)\)\s*;', text)):
        nm_ = m_.group(3)
        as_member_ = any(re.search(r'(?:^|[;{])\s*%s\s+\w+' % re.escape(nm_), b_.group(1)) for b_ in re.finditer(r'\bstruct\s+\w+\s*(?::[^{]*)?\{([^{}]*)\}', text))   # a member of a guest-layout struct: 4-byte guest cell, not an 8-byte host pointer
        if as_member_ or re.search(r'\b(?:PORT_)?F\(\s*(?:const\s+)?%s\s*,' % re.escape(nm_), text):
            text = text.replace(m_.group(0), '%stypedef GFnPtr<%s(%s)> %s;' % (m_.group(1), m_.group(2).strip(), m_.group(4).strip(), nm_), 1)
    # `((R (*)(A))PORT_F(void*, p, off))(args)`: a callback read from guest memory and called through a raw HOST function-pointer cast (a jump into
    # guest memory): the guest-callable view PORT_FNAT(R, (A), p, off) instead (2026-10-11)
    text = re.sub(r'\(\(\s*([A-Za-z_][\w \*]*?)\s*\(\s*\*\s*\)\s*\(([^()]*)\)\s*\)\s*(?:PORT_)?F\(\s*void\s*\*\s*,\s*([^,()]+(?:\([^()]*\))?[^,()]*),\s*([^()]+?)\)\s*\)',
                  lambda m: 'PORT_FNAT(%s, (%s), %s, %s)' % (m.group(1).strip(), m.group(2).strip(), m.group(3).strip(), m.group(4).strip()), text)
    # guest GLOBAL function pointers (`extern int (*lbl_X)(P*);`, `extern GFN(void, lbl_X, (short, void*));`): a callable GFnPtr cell at the guest address
    text = re.sub(r'(?m)^(\s*)extern\s+(?:"C"\s+)?([A-Za-z_][\w \*]*?)\s*\(\s*\*\s*(lbl_([0-9A-F]{8}))\s*\)\s*\(([^;]*)\)\s*;',
                  lambda m: '%s#define %s (*(GFnPtr<%s(%s)>*)GM(0x%s))' % (m.group(1), m.group(3), m.group(2).strip(), m.group(5).strip(), m.group(4)), text)
    text = re.sub(r'(?m)^(\s*)extern\s+GFN\(\s*([^,]+?)\s*,\s*(lbl_([0-9A-F]{8}))\s*,\s*\(([^;]*)\)\s*\)\s*;',
                  lambda m: '%s#define %s (*(GFnPtr<%s(%s)>*)GM(0x%s))' % (m.group(1), m.group(3), m.group(2).strip(), m.group(5).strip(), m.group(4)), text)
    lines = text.split('\n')
    try:
        import stack_locals
        stack_locals.GUEST_METHODS = set(re.findall(r'\bvirtual\s+[\w\s\*&]+?\b(\w+)\s*\(', re.sub(r'//[^\n]*', '', open(src).read())))   # guest calls through the vtable
        nl = stack_locals.transform(lines, fn)
        if nl:
            lines = nl
            # scalar arrays moved to the guest stack are big-endian cells now (F32/S32...): the unit's own inline helpers that receive them take cell pointers
            moved = re.findall(r'using T_(\w+)_ = typename port::Ty<(float|int|unsigned|short|unsigned short)>::type; T_\1_ \(&\1\)\[', '\n'.join(lines))
            if moved:
                cell = {'float': 'F32', 'int': 'S32', 'unsigned': 'U32', 'short': 'S16', 'unsigned short': 'U16'}
                txt = '\n'.join(lines)
                def fixsig(m):
                    params = re.sub(r'\b(const\s+)?(float|int|unsigned|short)\s*\*', lambda q: (q.group(1) or '') + cell[q.group(2)] + '*', m.group(2))
                    return m.group(1) + params + m.group(3)
                txt = re.sub(r'(static\s+inline\s+[\w\s\*]+?\b\w+\s*\()([^()]*)(\)\s*\{)', fixsig, txt)
                lines = txt.split('\n')
    except ValueError as e: raise SystemExit('stack locals: %s' % e)
    unit = ['#include "gm.h"']
    _code = re.sub(r'//[^\n]*', '', '\n'.join(lines))   # a method/function named F (any parameter list with fewer than the accessor's two commas): see below
    fclash = any(m.group(1).count(',') < 2 for m in re.finditer(r'\b(?:void|int|float|char|short|unsigned|bool|\w+\*?)\s+F\s*\(([^()]*)\)\s*(?:const\s*)?[{;]', _code))
    if fclash: unit.append('#undef F   /* this unit has a method F(); its accessor uses are PORT_F */')
    callees = {}
    defn = None
    joined = []; k = 0   # `extern char lbl_A[], lbl_B[],\n    lbl_C[];` continues over several lines: join it so every name is converted
    while k < len(lines):
        l = lines[k]
        if re.match(r'^\s*extern\b', l) and 'lbl_' in l and ';' not in l and '{' not in l:
            while ';' not in l and k + 1 < len(lines): k += 1; l = l.rstrip() + ' ' + lines[k].strip()
        joined.append(l); k += 1
    lines = [x for l in joined for x in expand_multi(l)]
    def rewrite_host(l):
        if re.match(r'\s*#\s*define\s+(?!F\s*\()', l):   # helper macros (SAFE_DELETE & co.) hold code: rewrite their new/delete expressions too
            return rewrite_newdelete(l.replace('operator new[]', 'gm_op_new_arr').replace('operator delete[]', 'gm_op_delete_arr').replace('operator new', 'gm_op_new').replace('operator delete', 'gm_op_delete'))
        if re.match(r'\s*(#|//)', l): return l
        if 'extern "C"' in l and not re.search(r'\)\s*(?:const\s*)?\{\s*\S', l): return l   # prototypes / block openers; a one-line definition holds code
        l = l.replace('extern "C"', 'extern @C@')   # the linkage string is not a string literal
        l = l.replace('operator new[]', 'gm_op_new_arr').replace('operator delete[]', 'gm_op_delete_arr').replace('operator new', 'gm_op_new').replace('operator delete', 'gm_op_delete')
        l = rewrite_newdelete(l)
        l = re.sub(r'\bsizeof\s*\(\s*(?:const\s+)?[A-Za-z_][\w ]*?\s*\*+\s*\)', '4', l)   # sizeof(T*) sizes GUEST layout (array growth, memmove counts): a guest pointer is 4 bytes, a host one 8 (FIXER 2026-10-07)
        if PORTABLE[0]: l = re.sub(r'\bArray\s*<\s*((?:const\s+)?[A-Za-z_]\w*)\s*\*\s*>', r'Array<GP(\1)>', l)   # game/array.h: pointer elements are guest pointers
        if PORTABLE[0]:   # functions returning a reference to a scalar or pointer element return the guest cell (S32&, GP(T)&): the storage is portable
            l = re.sub(r'^(\s*(?:static\s+|inline\s+|const\s+)*)([A-Za-z_]\w*)\s*\*\s*&\s*([A-Za-z_]\w*\s*\([^;]*\)\s*(?:const\s*)?\{)', lambda m: m.group(1) + 'GP(%s)& ' % m.group(2) + m.group(3), l)
            l = re.sub(r'^(\s*(?:static\s+|inline\s+)*)(unsigned\s+int|unsigned\s+short|unsigned|int|short|float)\s*&\s*([A-Za-z_]\w*\s*\([^;]*\)\s*(?:const\s*)?\{)', lambda m: m.group(1) + {'unsigned int': 'U32', 'unsigned short': 'U16', 'unsigned': 'U32', 'int': 'S32', 'short': 'S16', 'float': 'F32'}[re.sub(r'\s+', ' ', m.group(2))] + '& ' + m.group(3), l)
        if PORTABLE[0]: l = re.sub(r'\b(unsigned\s+int|unsigned\s+short|unsigned|int|short|float)\s*&\s*operator\s*\[\]', lambda m: {'unsigned int': 'U32', 'unsigned short': 'U16', 'unsigned': 'U32', 'int': 'S32', 'short': 'S16', 'float': 'F32'}[re.sub(r'\s+', ' ', m.group(1))] + '& operator[]', l)   # index wrappers over portable arrays return the cell
        # inline PowerPC asm in decompiled bodies: empty barriers (`asm volatile ("" : : "r" (x))`, `asm__("" : "+f"(x))`) mean nothing on the host;
        # `.long 1` is the illegal word the original executes on a fatal path (it stops there): a host trap stops the same way
        l = re.sub(r'\b(?:asm|__asm__|asm__)\s*(?:volatile\s*|__volatile__\s*)?\(\s*""\s*(?::[^;]*)?\)\s*;', '(void)0;', l)
        l = re.sub(r'\b(?:asm|__asm__|asm__)\s*(?:volatile\s*|__volatile__\s*)?\(\s*"\.long 1"\s*\)\s*;', '__builtin_trap();', l)
        # string literals become guest scratch copies, except the label of an `asm("fn_X")` declaration
        l = re.sub(r'\basm\s*\(\s*"([^"]*)"\s*\)', lambda m: 'asm(@S@%s@S@)' % m.group(1), l)
        l = re.sub(r'"(?:[^"\\\n]|\\.)*"', lambda m: 'gm_str(%s)' % m.group(0), l)
        return l.replace('extern @C@', 'extern "C"').replace('@S@', '"')
    lines = [rewrite_host(l) for l in lines]
    # declarations / definitions whose parameter list continues on the next lines: join them (the matchers below work per line)
    joined = []; k = 0
    while k < len(lines):
        l = lines[k]
        if re.match(r'^(?:extern\s+"C"\s+)?[A-Za-z_][\w\s\*]*\bfn_[0-9A-F]{8}\s*\(', l) and l.count('(') > l.count(')'):
            while l.count('(') > l.count(')') and k + 1 < len(lines): k += 1; l += ' ' + lines[k].strip()
        joined.append(l); k += 1
    lines = joined
    SCAL = r'\b(?:unsigned\s+int|unsigned\s+short|unsigned\s+char|signed\s+char|int|unsigned|float|short|u32|s32|u16|s16|F32|S32|U32|S16|U16|char\s*\*|void\s*\*)\s*\*'
    def one_line_block(l):   # `extern "C" { int fn_A(void*, float*); void fn_B(int*); }`: several prototypes on one line, callee scalar pointers become void* as below
        if 'extern "C" {' not in l or l.count(';') < 2 or l.rstrip().endswith('{'): return l
        return re.sub(r'(\b' + CALLEE + r'\s*\()([^()]*)(\)\s*;)', lambda m: m.group(1) + (m.group(2) if m.group(0).find(fn + '(') >= 0 else re.sub(SCAL, 'void*', m.group(2))) + m.group(3), l)
    lines = [one_line_block(l) for l in lines]
    def rename_accessor(l):   # F(T, p, off) with three top-level arguments -> PORT_F(T, p, off); F() / F(x) stay
        out = ''; i = 0
        while True:
            m = re.search(r'(?<![\w.>])F\s*\(', l[i:])
            if not m: out += l[i:]; break
            j = i + m.end(); d = 1; k = j; commas = 0
            while k < len(l) and d: 
                if l[k] == '(': d += 1
                elif l[k] == ')': d -= 1
                elif l[k] == ',' and d == 1: commas += 1
                k += 1
            out += l[i:i + m.start()] + ('PORT_F(' if commas == 2 else l[i + m.start():j]); i = j
        return out
    # `extern const char\n    lbl_A[], lbl_B[],\n    lbl_C[];` (a declarator list, possibly over several lines) -> one declaration per global, so conv_global sees each
    _ls = []; k_ = 0
    while k_ < len(lines):
        l = lines[k_]
        mb_ = re.match(r'^(\s*)extern\s+"C"\s*\{(.*)\}\s*;?\s*(//.*)?$', l)   # one-line `extern "C" { extern float lbl_A[], lbl_B[]; int fn_X(int); }`: globals out of the block
        if mb_ and 'lbl_' in mb_.group(2):
            st_ = [x.strip() for x in mb_.group(2).split(';') if x.strip()]
            gl_ = [x for x in st_ if re.match(r'^extern\s+(?!"C")[^()]*\blbl_[0-9A-F]{8}', x) or re.match(r'^extern\s+GP\(', x)]
            if gl_:
                rest_ = [x for x in st_ if x not in gl_]
                lines = lines[:k_] + ['%s%s;' % (mb_.group(1), x) for x in gl_] + (['%sextern "C" { %s; }' % (mb_.group(1), '; '.join(rest_))] if rest_ else []) + lines[k_ + 1:]
                continue
        if re.match(r'^\s*extern\s+(?!"C")', l) and 'lbl_' in l + (lines[k_ + 1] if k_ + 1 < len(lines) else '') and '(' not in l.split('lbl_')[0]:
            j_ = k_; blk = l
            while ';' not in blk and j_ + 1 < len(lines) and j_ - k_ < 400: j_ += 1; blk += ' ' + lines[j_].strip()
            m_ = re.match(r'^(\s*)extern\s+((?:const\s+)?(?:GP\((?:[^()]|\([^()]*\))*\)|[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*?))\s+(\*?\s*lbl_[^;]*);\s*$', blk)
            ds_ = [d.strip() for d in m_.group(3).split(',')] if m_ else []
            if len(ds_) > 1 and all(re.fullmatch(r'\*?\s*lbl_[0-9A-F]{8}(?:\[[^\]]*\])*', d) for d in ds_):
                for d_ in ds_: _ls.append('%sextern %s %s;' % (m_.group(1), m_.group(2).strip(), d_))
                k_ = j_ + 1; continue
        _ls.append(l); k_ += 1
    lines = _ls
    # `void* memset(void*, int, unsigned); void fn_801BC8D4();` - several prototypes on one line: one per line (the prototype readers are per line;
    # fn_801B964C, fn_801BC884, fn_801BD5C4). Only when EVERY segment is `TYPE NAME(params);` (no '=', no body, no keyword statement).
    _PR = re.compile(r'^\s*(?:extern\s+(?:"C"\s+)?)?(?!return\b|else\b|delete\b|new\b|case\b|goto\b)[A-Za-z_][\w\s\*&:<>,()]*?[\s\*&]\**\s*[A-Za-z_]\w*\s*\([^;{}=]*\)\s*$')
    _ls2 = []
    for l in lines:
        body, cm = (l.split('//', 1) + [None])[:2]
        segs = [x for x in body.split(';')]
        if len(segs) >= 3 and not segs[-1].strip() and all(_PR.match(x) for x in segs[:-1]) and '{' not in body:
            ind = re.match(r'^(\s*)', l).group(1)
            _ls2 += [ind + x.strip() + ';' for x in segs[:-1]]
            if cm: _ls2[-1] += ' //' + cm
        else: _ls2.append(l)
    lines = _ls2
    # bit-fields: runs of 32-bit bit-field members become unions of BeBits proxies over one big-endian word, bits allocated from the MSB as GCC does on
    # the console (gm.h). Only 32-bit base types (unsigned/U32/int/S32) whose run starts after a 4-byte-aligned member (not a lone char/short); other
    # shapes keep the native declaration and the scan rejects the unit as before.
    _BF = re.compile(r'(?:\b(?:unsigned\s+int|unsigned|U32|u32|signed\s+int|signed|int|S32|s32)\s+[A-Za-z_]\w*\s*:\s*\d+\s*;\s*)+')
    def _bf(m):
        pre = _txt[:m.start()].rstrip()
        if re.search(r'\b(?:char|short|U8|S8|U16|S16|u8|s8|u16|s16|bool)\s+[\w\s,]*;$', pre) and not re.search(r'\[[^\]]*\]\s*;$', pre): return m.group(0)
        units = []; cur = []; b = 0; k = [0]
        for f in re.finditer(r'\b(unsigned\s+int|unsigned|U32|u32|signed\s+int|signed|int|S32|s32)\s+([A-Za-z_]\w*)\s*:\s*(\d+)\s*;', m.group(0)):
            w = int(f.group(3)); sg = f.group(1) in ('signed int', 'signed', 'int', 'S32', 's32')
            if w == 0 or w > 32: return m.group(0)
            if b + w > 32: units.append(cur); cur = []; b = 0
            cur.append((f.group(2), b, w, sg)); b += w
        units.append(cur)
        out = []
        for u in units:
            k[0] += 1
            out.append('union { U32 bfw_%d_%d; %s }; ' % (m.start(), k[0], ' '.join('BeBits<%s, %d, %d> %s;' % ('s32' if sg else 'u32', o, w, n) for n, o, w, sg in u)))
        return ''.join(out) + ('\n' if m.group(0).endswith('\n') else '')
    _txt = '\n'.join(lines)
    if re.search(r':\s*\d+\s*;', _txt):
        _new = _BF.sub(_bf, _txt)
        if _new != _txt: lines = _new.split('\n')
    # a unit's own `struct S32 {...}` (or another name of the portable type layer) would clash with port/types.h: rename it unit-wide
    _own = [n for n in ('S32', 'U32', 'S16', 'U16', 'S8', 'U8', 'F32', 'F64') if re.search(r'\bstruct\s+%s\s*\{' % n, '\n'.join(lines))]
    if _own: lines = [re.sub(r'\b(%s)\b' % '|'.join(_own), r'\1_u', l) for l in lines]
    for l in lines:
        l = re.sub(r'__attribute__\s*\(\(\s*section\s*\(\s*"[^"]*"\s*\)\s*\)\)', '', l)   # the matching build's section placement means nothing on the host
        if re.match(r'\s*#define\s+F\(T,\s*p,\s*off\)', l): continue
        if fclash: l = rename_accessor(l)
        # PORT_TEMP0(T, name[N]) / PORT_TEMP(T, name[N]): a temporary ARRAY passed by address to a callee lives on the guest stack (the scalar macro cannot take an array name)
        l = re.sub(r'\bPORT_TEMP0?\(\s*([^,()]+?)\s*,\s*(\w+)\s*\[\s*([^\]]+)\s*\]\s*\)', lambda m: 'GmStackScope gm_tmp_%s_; %s (&%s)[%s] = *(%s (*)[%s])GmStackScope::alloc(sizeof(%s) * (%s))' % (m.group(2), m.group(1).strip(), m.group(2), m.group(3), m.group(1).strip(), m.group(3), m.group(1).strip(), m.group(3)), l)
        g = conv_global(l)
        if g is not None:
            unit.append(g); continue
        m = re.match(r'^\s*(?:extern\s+"C"\s+)?([\w\s\*]+?)\s*\b(\w+)\s*\(([^)]*)\)\s*;', l)
        if m and m.group(2) in LIBC and m.group(1).strip() and m.group(1).strip() != 'return':
            continue
        # callee prototypes
        m = re.match(r'^\s*(?:extern\s+"C"\s+|extern\s+)?((?:[\w\s\*]|GP\([\w\s\*]*\))+?)\s*(' + CALLEE + r')\s*\(((?:[^()]|\([^()]*\))*)\)\s*;', l)
        if m and m.group(1).strip() and is_proto(m.group(1), m.group(3)) and not l.lstrip().startswith('//'):
            if m.group(2) != fn:   # scalar pointer parameters of callees become void*: guest-memory cells (Be<int>, GuestStack cells, S32* views) convert to it, plain int* would not
                nparams = re.sub(r'\b(?:unsigned\s+int|unsigned\s+short|unsigned\s+char|signed\s+char|int|unsigned|float|short|u32|s32|u16|s16|F32|S32|U32|S16|U16|char\s*\*|void\s*\*)\s*\*', 'void*', m.group(3))
                if nparams != m.group(3): l = l.replace(m.group(3), nparams, 1); m = re.match(r'^\s*(?:extern\s+"C"\s+|extern\s+)?((?:[\w\s\*]|GP\([\w\s\*]*\))+?)\s*(' + CALLEE + r')\s*\(((?:[^()]|\([^()]*\))*)\)\s*;', l)
            callees[m.group(2)] = (m.group(1).strip(), m.group(3).strip())
        m = re.match(r'^extern "C"\s+([\w\s\*]+?)\s*(fn_[0-9A-F]{8})\s*\(((?:[^()]|\([^()]*\))*)\)\s*\{?', l)
        if m and m.group(2) == fn and not l[m.end(3):].lstrip(') \t').startswith(';'):   # a prototype ends `);`; a one-line body may end with `;` too
            defn = (m.group(1).strip(), m.group(3).strip())
        elif defn is None:   # definition inside an `extern "C" { ... }` block (no extern "C" on the line itself)
            m = re.match(r'^([\w\s\*]+?)\s*\b(fn_[0-9A-F]{8})\s*\(((?:[^()]|\([^()]*\))*)\)\s*(?:\{|$)', l)   # brace on this line or the next
            if m and m.group(2) == fn and m.group(1).strip() and m.group(1).strip() != 'return':
                defn = (m.group(1).strip(), m.group(3).strip())
        unit.append(l)
    if defn is None:
        raise SystemExit('no definition found for ' + fn)
    open(out + '/unit.cpp', 'w').write('\n'.join(unit) + '\n')
    # a game function used as a VALUE (a callback handed to guest code, a comparison against a stored callback) is its GUEST address, not the
    # host stub's: gm_fnval<ADDR>() converts to any function-pointer type as GM(ADDR) and gm_arg() gives ADDR back
    def fnval(l):
        if re.match(r'\s*(#|//)', l): return l
        return re.sub(r'&?\s*\b(fn_([0-9A-F]{8}))\b(?!\s*\()', lambda m: 'gm_fnval<0x%sU>()' % m.group(2), l)
    unit = [fnval(l) for l in unit]
    # other game functions DEFINED in this unit (units spanning several functions for a shared literal pool): calls stay inside the host unit,
    # under a unit-local name (the global name belongs to the guest-call stubs other units use)
    _txt = '\n'.join(unit)
    def _defs(txt):   # names DEFINED here: a return type before the name on its line, balanced parameters, then `{`
        out = set()
        for m in re.finditer(r'(?m)^[ \t]*(?:extern[ \t]+"C"[ \t]+)?(?:static[ \t]+|inline[ \t]+)*[A-Za-z_][\w:<>\* \t&]*?[\s\*&](fn_[0-9A-F]{8})[ \t]*\(', txt):
            if re.search(r'\b(return|if|while|for|switch|else|case)\b|=', txt[m.start():m.start(1)]): continue
            i = m.end(); d = 1
            while i < len(txt) and d: d += (txt[i] == '(') - (txt[i] == ')'); i += 1
            if re.match(r'\s*(?:const\s*)?\{', txt[i:]): out.add(m.group(1))
        return out
    _local = _defs(_txt) - {fn}
    if _local: unit = [re.sub(r'\b(%s)\b' % '|'.join(sorted(_local)), r'hloc_\1', l) if not re.match(r'\s*#', l) else l for l in unit]
    callees = {k: v for k, v in scan_protos('\n'.join(unit)).items() if k not in LIBC}   # libc prototypes (also from multi-declarator lines) are the host's, never guest-call stubs
    if re.search(r'#include\s+"(?!gm\.h)', '\n'.join(unit)):   # prototypes declared in included headers (vec.h's sqrtf, ...) need stubs too
        import subprocess
        pp = subprocess.run(['clang++', '-std=c++17', '-E', '-P', '-Wno-everything', '-I', R + '/tools/port/gmtest', '-I', R + '/include', '-include', 'stdarg.h', out + '/unit.cpp'], capture_output=True, text=True)
        if pp.returncode == 0:
            for k, v in scan_protos(pp.stdout).items():
                if k not in LIBC: callees.setdefault(k, v)   # libc prototypes from headers are the host's too
    callees.pop(fn, None)
    # every fn_X the unit names must be a declared callee (a stub) or the unit itself: a bare `fn_X` passed as a callback value, or a callee declared in a
    # multi-declarator line the matchers do not read, would be an undefined symbol at load time (dyld abort of the whole binary)
    _code = re.sub(r'/\*.*?\*/', '', re.sub(r'//[^\n]*|"(?:[^"\\\n]|\\.)*"', '', '\n'.join(unit)), flags=re.S)
    _missing = sorted(set(re.findall(r'\bfn_[0-9A-F]{8}\b', _code)) - set(callees) - {fn})
    if _missing: raise SystemExit('%s referenced without a prototype (callback value or multi-declarator line; not bridged)' % _missing[0])
    for nm, (rt, pr) in callees.items():
        if '...' in pr and not any('*' in t for t in split_params(pr.replace('...', '').rstrip().rstrip(','))): raise SystemExit('callee %s is variadic without a format-string argument (not bridged)' % nm)
    unit_text = '\n'.join(unit)
    def by_value_struct(params):
        for t in split_params(params):
            if '*' in t or '&' in t or '(*' in t: continue
            for i in set(re.findall(r'[A-Za-z_]\w*', t)) - BUILTIN_BASE:
                if re.search(r'\b(struct|class)\s+%s\b' % re.escape(i), unit_text): return i
        return None
    sizes = struct_sizes(unit_text)
    def sret_of(rt):   # the opaque bridge type of a struct returned by value, or None
        r = re.sub(r'\bconst\b', '', rt).strip()
        if r == 'GmPmf' or re.search(r'\btypedef\s+GmPmf\s+%s\s*;|\btypedef[^;{}]*\(\s*\w+\s*::\s*\*\s*%s\s*\)' % (re.escape(r), re.escape(r)), unit_text): return 'GmOpq<8>'   # a member pointer (pmf_calls.host_pmf_types): 8 bytes by value
        if '*' in r or '&' in r or classify(abi_type(r)) != 'int' or set(re.findall(r'[A-Za-z_]\w*', r)) <= BUILTIN_BASE: return None
        if not re.search(r'\b(struct|class)\s+%s\b' % re.escape(r), unit_text) and r not in SRET_SIZES: return None   # an enum-like typedef
        if r not in sizes: raise SystemExit('returns struct %s by value (size unknown; not bridged)' % r)
        if r in floaty and sizes[r] <= 16 and sizes[r] % 4 == 0: return 'GmOpqF<%d>' % sizes[r]   # same register class as the real struct
        return 'GmOpq<%d>' % sizes[r]
    # structs passed BY VALUE: the guest ABI passes the address of a copy in an integer register; bridged with the same opaque types
    # (Vec3f & co. from headers were bridged as plain ints before 2026-10-06: fn_80019AA4 passed garbage)
    def bv_of(t):
        try: return sret_of(t)
        except SystemExit: raise SystemExit('struct %s passed by value (size unknown; not bridged)' % re.sub(r'\bconst\b', '', t).strip())
    for nm, (rt, pr) in callees.items():
        st_ = by_value_struct(pr)
        if st_ and not all(bv_of(t) or '*' in t or '&' in t for t in split_params(pr) if st_ in t): raise SystemExit('callee %s takes struct %s by value (not bridged)' % (nm, st_))
    def too_many_args(params):
        ni = nf = 0
        for t in split_params(params):
            c = classify(abi_type(t))
            if c in ('float', 'double'): nf += 1
            else: ni += 1
        if nf <= 8: return ni > 16
        # float overflow (ProDG: every argument beyond r10/f8 takes one word at 8(r1) in argument order, floats as singles): bridged by
        # gm_call_ov / the invoke's ii[8..15] (8 stack words); doubles in the overflow area are not
        ov = 0; i_ = f_ = 0
        for t in split_params(params):
            c = classify(abi_type(t))
            if c in ('float', 'double'):
                f_ += 1
                if f_ > 8:
                    if c == 'double': return True
                    ov += 1
            else:
                i_ += 1
                if i_ > 8: ov += 1
        return ov > 8
    for nm, (rt, pr) in callees.items():
        if too_many_args(pr.replace('...', '')): raise SystemExit('callee %s has more than 16 integer or 8 float arguments (stack float arguments are not bridged)' % nm)
    if too_many_args(defn[1]): raise SystemExit('function has more than 16 integer or 8 float arguments (stack float arguments are not bridged)')

    _code = re.sub(r'/\*.*?\*/', '', re.sub(r'//[^\n]*|"(?:[^"\\\n]|\\.)*"', '', '\n'.join(unit)), flags=re.S)
    if re.search(r'(?<!operator )\bnew\b(?!\s*\()|(?<!operator )\bdelete\b', _code): raise SystemExit('new/delete expression the rewriter does not handle')
    # destructors are implicitly noexcept: one that calls guest code (a guest destructor through the vtable, a member dtor fn_X) would terminate the
    # process when the guest side throws (VerifyBlocked, ProbeAbort, a bad read). Every destructor definition becomes noexcept(false).
    unit = [re.sub(r'(~\s*[A-Za-z_]\w*\s*\(\s*(?:void)?\s*\))(\s*(?:\{|$))', r'\1 noexcept(false)\2', l) if not l.lstrip().startswith(('#', '//')) else l for l in unit]
    from pmf_calls import rewrite_pmf_calls, host_pmf_types
    unit = host_pmf_types(rewrite_pmf_calls('\n'.join(unit))).split('\n')   # (obj->*pmf)(args) through the guest member-pointer layout
    from addr_arith import merge_address_arith
    from arg_order import fix_arg_order
    unit, _nao = fix_arg_order(unit)   # g++ 2.95 right-to-left argument order where it is visible (repeated stateful callee)
    unit, _naa = merge_address_arith(unit)   # `T* e = (T*)(i * size); e += (int)table;`: one guest-address computation
    open(out + '/unit.cpp', 'w').write('\n'.join(unit) + '\n')
    fix_pointer_casts(out + '/unit.cpp')
    from int_ptr_casts import fix_int_to_pointer_casts
    _ut = fix_int_to_pointer_casts(open(out + '/unit.cpp').read())   # read BEFORE opening for writing
    # `*(S32*)&f` on a plain HOST local/parameter (float f) reads its bits byte-swapped: the cell types are for guest memory. Plain type instead
    # (fn_802D5154's colour bytes, 2026-10-11; CLAUDE.md: a cast on the address of a local keeps the plain type)
    _code = re.sub(r'//[^\n]*', '', _ut); _plain = {'S32': 'int', 'U32': 'unsigned', 'F32': 'float', 'S16': 'short', 'U16': 'unsigned short'}
    def _rl(m):
        nm = m.group(3)
        if re.search(r'\b(?:float|int|unsigned|short|unsigned int|unsigned short|double|long)\s+%s\b' % nm, _code) and not re.search(r'\b(?:S32|U32|F32|S16|U16|Be<\w+>)\s+%s\b|T_%s_' % (nm, nm), _code):
            return '*(%s%s*)&%s' % (m.group(1) or '', _plain[m.group(2)], nm)
        return m.group(0)
    _ut = re.sub(r'\*\s*\(\s*(const\s+)?(S32|U32|F32|S16|U16)\s*\*\s*\)\s*&\s*(\w+)\b(?!\s*(?:\[|\.|->))', _rl, _ut)
    # `float* T = (float*)gm_fromguest(x);` then T[i] on the host reads big-endian bytes as host floats: the view takes the cell type
    _ut = re.sub(r'(?m)^(\s*)(const\s+)?float\s*\*\s*(\w+)\s*=\s*\(\s*(const\s+)?float\s*\*\s*\)\s*gm_fromguest\(',
                 lambda m: '%s%sF32* %s = (%sF32*)gm_fromguest(' % (m.group(1), m.group(2) or '', m.group(3), m.group(4) or ''), _ut)
    _ut = re.sub(r'\(\s*(const\s+)?float\s*\*\s*\)\s*gm_fromguest\(', lambda m: '(%sF32*)gm_fromguest(' % (m.group(1) or ''), _ut)   # any float view of guest memory: cells
    # `float (*M)[4] = (float (*)[4])(mdl + 0x10);` (a matrix view of guest memory, fn_80080810/fn_80084FD0): host float rows would read big-endian bytes;
    # the element type becomes the cell type. A host-local float array assigned to such a pointer then fails to compile (no silent mix).
    _amap = {'float': 'F32', 'int': 'S32', 'unsigned': 'U32', 'unsigned int': 'U32', 'short': 'S16', 'unsigned short': 'U16'}
    _ut = re.sub(r'\b(float|unsigned int|unsigned short|unsigned|int|short)(\s*\(\s*\*\s*\w*\s*\)\s*\[)', lambda m: _amap[m.group(1)] + m.group(2), _ut)
    # `float* m = &F(float, o, off);` then m[i] on the host: a plain pointer over big-endian bytes -> cell view (fn_8001C8D0)
    _cmap = {'float': 'F32', 'int': 'S32', 'unsigned': 'U32', 'unsigned int': 'U32', 'short': 'S16', 'unsigned short': 'U16'}
    _ut = re.sub(r'(?m)^(\s*)(const\s+)?(float|int|unsigned int|unsigned short|unsigned|short)\s*\*\s*(\w+)\s*=\s*&\s*F\(\s*(?:const\s+)?\3\s*,',
                 lambda m: '%s%s%s* %s = &F(%s,' % (m.group(1), m.group(2) or '', _cmap[m.group(3)], m.group(4), _cmap[m.group(3)]), _ut)
    # the mirror case: `*(float*)&tmp` where tmp was declared just before as a cell (S32 tmp = ...): read it as the matching cell type
    _L = _ut.split('\n'); _cell = {'float': 'F32', 'int': 'S32', 'unsigned': 'U32', 'unsigned int': 'U32', 'short': 'S16', 'unsigned short': 'U16'}
    for _i, _ln in enumerate(_L):
        def _mc(m):
            nm = m.group(3); near = '\n'.join(_L[max(0, _i - 6):_i + 1])
            if re.search(r'(?:^|[;{(]\s*|\s)(?:S32|U32|F32|S16|U16)\s+%s\b' % nm, near) and not re.search(r'\b(?:float|int|unsigned|short)\s+%s\b' % nm, near):
                return '*(%s%s*)&%s' % (m.group(1) or '', _cell[m.group(2)], nm)
            return m.group(0)
        _L[_i] = re.sub(r'\*\s*\(\s*(const\s+)?(float|int|unsigned int|unsigned short|unsigned|short)\s*\*\s*\)\s*&\s*(\w+)\b(?!\s*(?:\[|\.|->))', _mc, _ln)
    _ut = '\n'.join(_L)
    open(out + '/unit.cpp', 'w').write(_ut)
    # stubs
    st = ['#include "gm.h"']
    for name, (ret, params) in sorted(callees.items()):
        va = '...' in params
        _raw = split_params(params.replace('...', '').rstrip().rstrip(','))
        bvs = [bv_of(t) for t in _raw]
        ptys = [bv or abi_type(t) for bv, t in zip(bvs, _raw)]
        sret = sret_of(ret); ret = sret or abi_type(ret)
        decl_args = ', '.join((t.replace('(*', '(*a%d' % i, 1) if '(*' in t else '%s a%d' % (t, i)) for i, t in enumerate(ptys))
        if va: decl_args += ', ...'
        body = ['    u32 ii[16]; double ff[8]; int ni = 0, nf = 0;']
        if sret or any(bvs): body.append('    GmStackScope sc_;')
        if sret: body.append('    void* sret_ = GmStackScope::alloc(sizeof(%s)); ii[ni++] = gm_arg(sret_);   // hidden result pointer (r3)' % sret)
        fmt_i = -1
        fov = sum(1 for t in ptys if classify(t) in ('float', 'double')) > 8 and not va   # float overflow: ordered overflow words (gm_call_ov)
        if fov: body.append('    u32 ov_[8]; int nov_ = 0;')
        for i, t in enumerate(ptys):
            c = classify(t)
            if fov and c in ('float', 'double') and sum(1 for u in ptys[:i] if classify(u) in ('float', 'double')) >= 8:
                body.append('    { float v_ = (float)a%d; memcpy(&ov_[nov_++], &v_, 4); }   // overflow float: one word at 8(r1), argument order' % i); continue
            if fov and not bvs[i] and c not in ('float', 'double') and sum(1 for u in ptys[:i] if classify(u) not in ('float', 'double')) + (1 if sret else 0) >= 8:
                body.append('    ov_[nov_++] = gm_arg(a%d);   // overflow word' % i); continue
            if bvs[i]: body.append('    { void* c_ = GmStackScope::alloc(sizeof(a%d)); memcpy(c_, &a%d, sizeof(a%d)); ii[ni++] = gm_arg(c_); }   // by value: address of a guest copy' % (i, i, i))
            elif c in ('float', 'double'): body.append('    ff[nf++] = a%d;' % i)
            else:
                body.append('    ii[ni++] = gm_arg(a%d);' % i)
                if c == 'ptr': fmt_i = ni_ = i
        if va:
            body.append('    va_list ap; va_start(ap, a%d);' % (len(ptys) - 1))
            body.append('    gm_va_collect(ii, ni, ff, nf, ii[%d], ap); va_end(ap);' % sum(1 for t in ptys[:fmt_i + 1] if classify(t) not in ('float', 'double')) if False else '    gm_va_collect(ii, ni, ff, nf, gm_arg(a%d), ap); va_end(ap);' % fmt_i)
        rc = classify(ret)
        if rc != 'void' and not sret: body.append('    g_gm_want_ret = 1;   // the caller uses the result (TAK2_VOIDRET reports a void native override reached from here)')
        if fov: body.append('    GmRet r = gm_call_ov(0x%s, ii, ni, ff, nf, ov_, nov_);' % addr_of(name))
        else: body.append('    GmRet r = %s(0x%s, ii, ni, ff, nf);' % ('gm_call_va' if va else 'gm_call', addr_of(name)))
        if sret: body.append('    (void)r; %s out_; memcpy(&out_, sret_, sizeof(out_)); return out_;' % sret)
        elif rc == 'void': body.append('    (void)r;')
        else: body.append('    return GmConv<%s>::from(r);' % ret)
        st.append('extern "C" %s %s(%s) {\n%s\n}' % (ret, name, decl_args, '\n'.join(body)))
    open(out + '/stubs.cpp', 'w').write('\n'.join(st) + '\n')
    # invoker
    ret, params = defn
    _raw = split_params(params)
    bvs = [bv_of(t) for t in _raw]
    ptys = [bv or abi_type(t) for bv, t in zip(bvs, _raw)]
    sret = sret_of(ret); ret = sret or abi_type(ret)
    inv = ['#include "gm.h"', 'extern "C" %s %s(%s);' % (ret, fn, ', '.join(ptys)),
           'GmRet gm_invoke(const u32* ii, const double* ff) {', '    int ni = 0, nf = 0; (void)ii; (void)ff; (void)ni; (void)nf;']
    if sret: inv.append('    u32 sret_ = ii[ni++];   // hidden result pointer (r3): the struct result is written there, r3 returns it')
    args = []
    ifov = sum(1 for t in ptys if classify(t) in ('float', 'double')) > 8   # float overflow: the wrapper passes the 8 words at 8(r1) as ii[8..15], in argument order
    if ifov: inv.append('    int ov_ = 8;')
    for k_, t in enumerate(ptys):
        c = classify(t)
        if ifov and c in ('float', 'double') and sum(1 for u in ptys[:k_] if classify(u) in ('float', 'double')) >= 8:
            args.append('[&]{ float v_; u32 w_ = ii[ov_++]; memcpy(&v_, &w_, 4); return (%s)v_; }()' % t); continue
        if ifov and not bvs[k_] and c not in ('float', 'double') and sum(1 for u in ptys[:k_] if classify(u) not in ('float', 'double')) + (1 if sret else 0) >= 8:
            args.append(('(%s)from_guest(ii[ov_++])' if c == 'ptr' else '(%s)ii[ov_++]') % t); continue
        if bvs[k_]: args.append('[&]{ %s v_; memcpy(&v_, from_guest(ii[ni++]), sizeof(v_)); return v_; }()' % t)   # by value: the guest passed the address of a copy
        elif c == 'ptr': args.append('(%s)from_guest(ii[ni++])' % t)
        elif c in ('float', 'double'): args.append('(%s)ff[nf++]' % t)
        else: args.append('(%s)ii[ni++]' % t)
    # argument evaluation order is unspecified: use temporaries in order
    tmp = []
    for k, a in enumerate(args):
        tmp.append('    auto t%d = %s;' % (k, a))
    inv += tmp
    call = '%s(%s)' % (fn, ', '.join('t%d' % k for k in range(len(args))))
    rc = classify(ret)
    if sret: inv += ['    %s r = %s;' % (ret, call), '    memcpy(from_guest(sret_), &r, sizeof(r));', '    return GmRet{sret_, 0.0};']
    elif rc == 'void': inv += ['    %s;' % call, '    return GmRet{0, 0.0};']
    elif rc == 'float': inv += ['    float r = %s;' % call, '    return GmRet{0, (double)r};']
    elif rc == 'ptr': inv += ['    auto r = %s;' % call, '    return GmRet{to_guest((const void*)r), 0.0};']
    else: inv += ['    auto r = %s;' % call, '    return GmRet{(u32)r, 0.0};']
    inv.append('}')
    open(out + '/invoke.cpp', 'w').write('\n'.join(inv) + '\n')
    meta = {'fn': fn, 'ret': ret, 'ret_class': rc, 'params': ptys, 'param_classes': [classify(t) for t in ptys],
            'callees': {k: {'ret': v[0], 'params': split_params(v[1]), 'classes': [classify(t) for t in split_params(v[1])]} for k, v in callees.items()}}
    json.dump(meta, open(out + '/meta.json', 'w'), indent=1)
    print(fn, 'params', ptys, 'callees', len(callees))


main()
