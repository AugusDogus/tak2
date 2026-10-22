#!/usr/bin/env python3
"""protoaudit.py [FN...]: callers whose prototype for a callee declares FEWER parameters than the callee's own definition in
src/game, where the original caller sets the missing argument register(s) in the block before the bl. ppcdiff cannot see these
(the value is in the register either way on PowerPC); the host build passes garbage. Struct-by-value returns (hidden r3 slot)
are skipped. Output: caller callee decl-kinds def-kinds SET:regs (r = integer/pointer, f = float). Verify each against the asm:
pass-through pfN/paN parameters the original only sets by accident are false positives."""
import re,glob,os,subprocess,sys
FL=('float','double','F32','F64')
def split(s):
    s=s.strip()
    if s in ('','void'): return []
    out=[];d=0;cur=''
    for ch in s:
        if ch in '(<[': d+=1
        elif ch in ')>]': d-=1
        if ch==',' and d==0: out.append(cur); cur=''
        else: cur+=ch
    out.append(cur); return [x.strip() for x in out]
def kinds(ps):
    k=[]
    for p in ps:
        if '...' in p: return None
        t=re.sub(r'\b\w+\s*$','',p) if re.search(r'[\w\*&]\s+\w+$',p) else p
        isf=(re.match(r'^(const\s+)?(float|double|F32|F64)\b',p) and '*' not in p and '&' not in p)
        k.append('f' if isf else 'r')
    return k
defs={}
for f in glob.glob('src/game/fn_*.cpp'):
    fn=os.path.basename(f)[:-4]; t=open(f).read()
    m=re.search(r'\b%s\s*\(([^)]*)\)\s*\n?\s*\{'%fn,t)
    if m: defs[fn]=kinds(split(m.group(1)))
asmcache={}
def asm(fn):
    if fn not in asmcache:
        o=subprocess.run(['python3','tools/match/fn.py',fn[3:]],capture_output=True,text=True).stdout.split('\n')
        asmcache[fn]=[re.sub(r'^/\*.*?\*/\s*','',l).strip() for l in o if l.strip() and not l.startswith('##')]
    return asmcache[fn]
def setregs(ins, i):
    # registers written in the straight-line block before ins[i]
    w=set(); j=i-1
    while j>=0:
        s=ins[j]
        if s.endswith(':') or s.startswith(('bl ','b ','blr','bctr','bne','beq','blt','bgt','ble','bge','bdnz','bso','bns')): break
        m=re.match(r'(\w+\.?)\s+([rf]\d+)', s)
        if m and not m.group(1).startswith(('st','cmp','fcmp')): w.add(m.group(2))
        j-=1
    return w
out=[]
def candidates(only):
    for f in sorted(glob.glob('src/game/fn_*.cpp')):
        me=os.path.basename(f)[:-4]
        if only and me not in only: continue
        t=open(f).read()
        for m in re.finditer(r'^\s*(?:extern\s+"C"\s+)?([\w\s\*]+?)[\s\*]+(fn_[0-9A-F]{8})\s*\(([^)]*)\)\s*;',t,re.M):
            rt=m.group(1).split()[-1] if m.group(1).split() else ''
            c=m.group(2)
            if c==me or c not in defs or rt in ('return',) or re.match(r'^[A-Z]\w*$',rt) and rt not in ('U8','S8','U16','S16','U32','S32','F32','F64'): continue
            yield me,c
for me,c in candidates(set(sys.argv[1:])):
    t=open('src/game/%s.cpp'%me).read()
    m=re.search(r'^[^\n/]*?\b%s\s*\(([^)]*)\)\s*;'%c,t,re.M)
    dk=kinds(split(m.group(1))) if m else None
    ck=defs.get(c)
    if dk is None or ck is None: continue
    ins=asm(me)
    missing=[]
    ri=sum(1 for k in dk if k=='r'); fi=sum(1 for k in dk if k=='f')
    cr=sum(1 for k in ck if k=='r'); cf=sum(1 for k in ck if k=='f')
    regs=['r%d'%(3+i) for i in range(ri,cr)]+['f%d'%(1+i) for i in range(fi,cf)]
    if not regs: continue
    for i,s in enumerate(ins):
        if s=='bl '+c:
            w=setregs(ins,i)
            hit=[r for r in regs if r in w]
            if hit: missing.append(','.join(hit))
    if missing: out.append((me,c,'decl %s def %s'%(''.join(dk),''.join(ck)),'SET:'+' '.join(missing)))
for o in out: print(*o)
