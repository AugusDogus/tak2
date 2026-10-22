# Family matcher/generator framework. Run from repo root.
import re, glob, os, subprocess, json, sys
from concurrent.futures import ThreadPoolExecutor
S=os.path.dirname(os.path.abspath(__file__))  # scripts
W=os.path.join(os.getcwd(),'build','match')  # work files (asm-derived: never commit)
def game(a): return 0x800034A0<=a<0x80188000 or 0x801AA348<=a<0x8030B54C
def load_funcs():
    funcs={}
    for f in sorted(glob.glob('build/G2FE78/asm/auto_01_*_text.s')):
        cur=None
        for line in open(f):
            m=re.match(r'\.fn (fn_([0-9A-F]{8})),',line)
            if m: cur=m.group(1); funcs[cur]=[]; continue
            if line.startswith('.endfn'): cur=None; continue
            if cur and line.startswith('/*'): funcs[cur].append(line.split('\t',1)[1].strip())
            elif cur and line.startswith('.L'): funcs[cur].append('LABEL')
    done=set(re.findall(r'^game/(fn_[0-9A-F]{8})\.cpp:',open('config/G2FE78/splits.txt').read(),re.M))
    return {k:v for k,v in funcs.items() if game(int(k[3:],16)) and k not in done}
def sizes():
    d={}
    for l in open('config/G2FE78/symbols.txt'):
        m=re.match(r'(fn_[0-9A-F]{8}) = \.text:0x[0-9A-F]+; // type:function size:0x([0-9A-F]+)',l)
        if m: d[m.group(1)]=int(m.group(2),16)
    return d
# pattern tokens: N = number, SYM = plain C-identifier symbol, R = register
NUM=r'(-?0x[0-9a-fA-F]+|-?\d+)'
SYMR=r'([A-Za-z_][A-Za-z0-9_]*|"[^"]+")'
def compile_pat(lines):
    out=[]
    for l in lines:
        p=re.escape(l)
        p=p.replace(r'\#',NUM).replace('SYM',SYMR).replace(r'L',r'\.L_[0-9A-F]+') if False else p
        p=p.replace(r'\#',NUM).replace('SYM',SYMR).replace('LBL',r'\.L_[0-9A-F]+')
        out.append(re.compile(p+'$'))
    return out
def match(pat, ins):
    if len(pat)!=len(ins): return None
    caps=[]
    for p,i in zip(pat,ins):
        m=p.match(i)
        if not m: return None
        for g in m.groups():
            caps.append(int(g,0) if re.fullmatch(NUM,g) else g)
    return caps
HDR='#define F(T, p, off) (*(T*)((char*)(p) + (off)))\n'
def score(src, fn):
    env=dict(os.environ, PRODG_FLAGS='-O2 -ffast-math', OBJTAG='_fam')
    env['OBJTAG']='_'+fn
    out=subprocess.run(['python3',S+'/score.py',src,fn,'-q'],capture_output=True,text=True,env=env).stdout
    m=re.search(r'([\d.]+)%',out)
    return float(m.group(1)) if m else -1.0
def fix_quoted(src, caps):
    # Quoted symbols ("@123_80...") are not C identifiers: bind a sanitized name with an asm label.
    for q in {c for c in caps if isinstance(c,str) and c.startswith('"')}:
        raw=q[1:-1]
        ident='q_'+re.sub(r'[^A-Za-z0-9_]','_',raw)
        src=src.replace(q, ident)
        lines=src.split('\n')
        for i,l in enumerate(lines):
            if ident in l and l.rstrip().endswith(';') and not l.startswith(' ') and '(' in l.split(ident)[0]+l.split(ident)[1][:1] or (ident in l and l.startswith('extern ')):
                lines[i]=l.rstrip()[:-1]+f' __asm__("{raw}");'
                break
        else:
            return None
        src='\n'.join(lines)
    return src
def run_family(name, lines, template, funcs=None, dry=False, limit=None):
    funcs=funcs or load_funcs(); sz=sizes()
    pat=compile_pat(lines)
    cands=[]
    for fn,ins in sorted(funcs.items()):
        caps=match(pat,ins)
        if caps is None: continue
        src=template(fn,caps)
        if src is None: continue
        src=fix_quoted(src, caps)
        if src is None: continue
        cands.append((fn,src))
    if limit: cands=cands[:limit]
    d=f'{W}/fam/{name}'; os.makedirs(d,exist_ok=True)
    for fn,src in cands: open(f'{d}/{fn}.cpp','w').write(src)
    with ThreadPoolExecutor(8) as ex:
        scores=list(ex.map(lambda c: score(f'{d}/{c[0]}.cpp',c[0]), cands))
    ok=[c[0] for c,s in zip(cands,scores) if s==100.0]
    bad=[(c[0],s) for c,s in zip(cands,scores) if s!=100.0]
    print(f'{name}: {len(cands)} candidates, {len(ok)} exact, {len(bad)} not', bad[:6])
    if not dry:
        for fn in ok:
            subprocess.run(['python3',S+'/add_unit.py',fn,f'{sz[fn]:x}',f'{d}/{fn}.cpp'],check=True)
    return ok,bad
