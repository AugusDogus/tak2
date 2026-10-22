# usage: stamp.py REP_FN REP_SRC [--dry]   (repo root)  -> stamps rep source onto all same-shape functions
import os, sys, re, os, json, subprocess
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from famlib import load_funcs, sizes, score, S, W
from concurrent.futures import ThreadPoolExecutor
TOK=re.compile(r'("[^"]+"|[A-Za-z_][\w.]*)(@(?:ha|l|h|sda21))|\.L_[0-9A-F]+|(?<![\w.])(-?0x[0-9a-fA-F]+|-?\d+)(?![\w])')
def norm(line):
    caps=[]
    def rep(m):
        if m.group(2): caps.append(m.group(1)); return 'SYM'+m.group(2)
        if m.group(0).startswith('.L_'): return 'LBL'
        caps.append(int(m.group(3),0)); return '#'
    op,_,rest=line.partition(' ')
    if op in ('bl','b') and rest and not rest.startswith('.L_'):
        caps.append(rest.strip()); return op+' SYM', caps
    return op+' '+TOK.sub(rep,rest), caps
def shape(ins):
    key=[];caps=[]
    for l in ins:
        if l=='LABEL': key.append(l); continue
        k,c=norm(l); key.append(k); caps+=c
    return tuple(key),caps
def numforms(v):
    return [f'{v:#x}', str(v)] if v>=0 else [f'-{-v:#x}', str(v)]
def substitute(src, rep, cr, mem, cm):
    out=src.replace(rep, mem)
    pending={}
    # large offsets split by the compiler into (addis hi, +/-lo): recombine adjacent number captures
    # (lis hi / ori lo pairs may have other operands between them, so look a few captures ahead)
    for i,j in ((i,j) for i in range(len(cr)) for j in range(i+1,min(i+6,len(cr)))):
        a1,a2,b1,b2=cr[i],cr[j],cm[i],cm[j]
        if not all(isinstance(x,int) for x in (a1,a2,b1,b2)): continue
        for sgn in (1,-1):
            va=(a1<<16)+sgn*a2; vb=(b1<<16)+sgn*b2
            if va!=vb and va>0x7fff and any(re.search(r'(?<![\w.])'+re.escape(f)+r'(?![\w.])',out) for f in numforms(va)):
                pending.setdefault(va,vb)
    # lone high halves (oris/lis with no low part): value appears in source as hi<<16
    for a,b in zip(cr,cm):
        if isinstance(a,int) and isinstance(b,int) and a!=b and 0<a<=0xffff and (a<<16) not in pending:
            if any(re.search(r'(?<![\w.])'+re.escape(f)+r'(?![\w.])',out) for f in numforms(a<<16)):
                pending[a<<16]=b<<16
    for a,b in zip(cr,cm):
        if isinstance(a,str)!=isinstance(b,str): return None
        # one rep value must map to one member value (identity included: a rep symbol used
        # twice can be two different symbols in a member)
        if a in pending and pending[a]!=b: return None
        pending[a]=b
    pending={a:b for a,b in pending.items() if a!=b}
    # symbols first (unique tokens), then numbers via placeholders to avoid chains
    ph={}
    for i,(a,b) in enumerate(pending.items()):
        tag=f'@@T{i}T@@'
        if isinstance(a,str):
            if a.startswith('"'): return None
            new,n=re.subn(r'\b'+re.escape(a)+r'\b',tag,out)
        else:
            n=0;new=out
            for f in numforms(a):
                new,k=re.subn(r'(?<![\w.])'+re.escape(f)+r'(?![\w.])',tag,new); n+=k
        if n==0: continue          # value not literal in source (e.g. frame size): rely on scoring
        out=new; ph[tag]=b
    for tag,b in ph.items():
        out=out.replace(tag, b if isinstance(b,str) else (f'{b:#x}' if b>=0 else str(b)))
    return out
VCL=re.compile(r'VCLASS\((\w+), (0x[0-9a-fA-F]+|\d+), (0x[0-9a-fA-F]+|\d+), ([^,]+), \(([^)]*)\), (\w+)\)')
def expand(src):
    # VCLASS(Name, vptr_offset, vtable_entry_offset, ret, (args), method): class whose method is
    # the virtual at that vtable entry (g++ 2.95 vtables: 8-byte entries starting at 8)
    def rep(m):
        name,pad,ent,ret,args,meth=m.groups(); pad=int(pad,0); ent=int(ent,0)
        if ent%8 or ent<8: return '#error bad vtable entry'
        k=ent//8-1
        v=''.join(f'    virtual void {meth}_pad{i}();\n' for i in range(k))
        pd=f'    char pad[{pad:#x}];\n' if pad else ''
        return f'struct {name} {{\n{pd}{v}    virtual {ret} {meth}({args});\n}};'
    return VCL.sub(rep,src)
def main():
    rep,src_path=sys.argv[1],sys.argv[2]; dry='--dry' in sys.argv
    funcs=load_funcs(); sz=sizes()
    cache_p=W+'/rep_asm_cache.json'
    cache=json.load(open(cache_p)) if os.path.exists(cache_p) else {}
    if rep in funcs: cache[rep]=funcs[rep]; json.dump(cache,open(cache_p,'w'))
    elif rep in cache: funcs[rep]=cache[rep]
    src=open(src_path).read()
    key,cr=shape(funcs[rep])
    members=[f for f,ins in funcs.items() if shape(ins)[0]==key]
    d=f'{W}/stamp/{rep}'; os.makedirs(d,exist_ok=True)
    cands=[]
    for m in members:
        s2=src if m==rep else substitute(src,rep,cr,m,shape(funcs[m])[1])
        if s2 is None: continue
        open(f'{d}/{m}.cpp','w').write(expand(s2)); cands.append(m)
    with ThreadPoolExecutor(8) as ex:
        sc=list(ex.map(lambda m: score(f'{d}/{m}.cpp',m), cands))
    ok=[m for m,s in zip(cands,sc) if s==100.0]
    print(f'{rep}: shape has {len(members)} members, {len(cands)} stamped, {len(ok)} exact; misses:',[(m,s) for m,s in zip(cands,sc) if s!=100.0][:5])
    if not dry:
        for m in ok:
            subprocess.run(['python3',S+'/add_unit.py',m,f'{sz[m]:x}',f'{d}/{m}.cpp'],check=True)
    print('ADDED',0 if dry else len(ok))
if __name__=='__main__': main()
