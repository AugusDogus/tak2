# usage: score.py file.cpp fn_XXXXXXXX [-q]   (cwd = repo root)
import sys,struct,subprocess,re,difflib,os
R=os.getcwd(); S=os.path.dirname(os.path.abspath(__file__))
src,fn=sys.argv[1],sys.argv[2]; quiet='-q' in sys.argv
FLAGS=os.environ.get('PRODG_FLAGS','-O2').split()
os.makedirs(R+'/build/match/m',exist_ok=True)
obj=R+'/build/match/m/'+fn+os.environ.get('OBJTAG','')+'.o'
env=dict(os.environ,SN_NGC_PATH=R+'/build/compilers/ProDG/3.9.3')
p=subprocess.run([R+'/build/tools/wibo',R+'/build/compilers/ProDG/3.9.3/ngccc.exe',*FLAGS,'-I',R+'/include',*sum([['-I',d] for d in os.environ.get('EXTRA_INC','').split(':') if d],[]),'-c',src,'-o',obj],capture_output=True,text=True,env=env)
if p.returncode or not os.path.exists(obj): print(p.stdout+p.stderr); sys.exit(1)
if p.stderr.strip(): print(p.stderr.strip()[:800])
dol=open(R+'/orig/G2FE78/sys/main.dol','rb').read()
def va2off(va):
    o=struct.unpack('>18I',dol[0:72]);a=struct.unpack('>18I',dol[72:144]);s=struct.unpack('>18I',dol[144:216])
    for i in range(18):
        if s[i] and a[i]<=va<a[i]+s[i]: return o[i]+va-a[i]
size=None
for l in open(R+'/config/G2FE78/symbols.txt'):
    if l.startswith(fn+' ') or ('.text:0x'+fn[3:]+';') in l: size=int(re.search(r'size:0x([0-9A-F]+)',l).group(1),16)
va=int(fn[3:],16); off=va2off(va)
tgt=[struct.unpack('>I',dol[off+i:off+i+4])[0] for i in range(0,size,4)]
OD=R+'/build/binutils/powerpc-eabi-objdump'
raw=subprocess.run([OD,'-dr',obj],capture_output=True,text=True).stdout
# find our function
words=[];txt=[];cur=False;base=None;rel={}
lines=raw.splitlines()
for i,line in enumerate(lines):
    m=re.match(r'([0-9a-f]+) <(.+)>:',line)
    if m: cur = (m.group(2)==os.environ.get('SYM', fn)); base=int(m.group(1),16) if cur else base; continue
    if not cur: continue
    m=re.match(r'\s+([0-9a-f]+):\s+((?:[0-9a-f]{2} ){4})\s*(.*)',line)
    if m:
        words.append([int(m.group(2).replace(' ',''),16),None]); txt.append(m.group(3)); continue
    m=re.match(r'\s+([0-9a-f]+): (R_PPC_\w+)\s+(\S+)',line)
    if m and words:
        k=m.group(2); t=m.group(3); at=int(m.group(1),16)
        idx=(at-base)//4
        if idx<len(words):
            words[idx][1]=k; words[idx].append(t); txt[idx]+='   <'+t+'>'
            if k in('R_PPC_REL14','R_PPC_REL24') and t.startswith('.text+'):
                d=int(t[6:],16)-(base+idx*4)
                w=words[idx][0]
                words[idx][0]=(w&~0xFFFC)|(d&0xFFFC) if k=='R_PPC_REL14' else (w&~0x3FFFFFC)|(d&0x3FFFFFC)
                words[idx][1]=None
if not words: print('function',fn,'not found in object'); sys.exit(1)
def key(w,k):
    if k in('R_PPC_ADDR16_HA','R_PPC_ADDR16_LO','R_PPC_ADDR16_HI'): return ('d',w>>16)
    if k=='R_PPC_EMB_SDA21': return ('s',w>>21)
    if (w>>26)==18: return ('b',w&0xFC000003)
    return ('w',w)
def tkey(w,k):
    if k in('R_PPC_ADDR16_HA','R_PPC_ADDR16_LO','R_PPC_ADDR16_HI'): return ('d',w>>16)
    if k=='R_PPC_EMB_SDA21': return ('s',w>>21)
    if (w>>26)==18: return ('b',w&0xFC000003)
    return ('w',w)
# Resolve relocations against symbols.txt so a call or reference to the WRONG symbol is a
# mismatch (masking alone accepts any target; only the DOL hash would catch it).
SYMADDR={}
for l in open(R+'/config/G2FE78/symbols.txt'):
    m=re.match(r'(\S+) = \.[A-Za-z0-9.]+:0x([0-9A-Fa-f]+);',l)
    if m: SYMADDR[m.group(1)]=int(m.group(2),16)
SDA_BASE=0x8040CCE0
# Linker-script aliases (config/G2FE78/ldscript.lcf)
for _a,_t in (('__builtin_new','fn_801BB8D8'),('__builtin_vec_new','fn_801BB95C'),
              ('__builtin_delete','fn_801BB9E0'),('__builtin_vec_delete','fn_801BBA44')):
    if _t in SYMADDR: SYMADDR[_a]=SYMADDR[_t]
UNRESOLVED=[]
# symbols defined in our own object (TU-local statics etc.): cannot link-match, but not missing
_nm=subprocess.run([R+'/build/binutils/powerpc-eabi-nm',obj],capture_output=True,text=True).stdout
DEFINED={l.split()[-1] for l in _nm.splitlines() if len(l.split())==3 and l.split()[1] not in 'Uu'}
def sym_addr(t):
    m=re.match(r'(.+?)(?:([+-])(0x[0-9a-f]+))?$',t)
    name,add=m.group(1),(int(m.group(3),16)*(-1 if m.group(2)=='-' else 1) if m.group(3) else 0)
    if name in SYMADDR: return SYMADDR[name]+add
    m2=re.match(r'.+_([0-9A-F]{8})$',name)
    if m2: return int(m2.group(1),16)+add
    if not name.startswith(('.','@')) and name not in DEFINED: UNRESOLVED.append(name)   # external symbol nobody defines
    return None
def resolve(i,w,k,t):
    A=sym_addr(t)
    if A is None: return None
    if k=='R_PPC_REL24': return (w&0xFC000003)|((A-(va+i*4))&0x3FFFFFC)
    if k=='R_PPC_REL14': return (w&~0xFFFC)|((A-(va+i*4))&0xFFFC)
    if k=='R_PPC_ADDR16_HA': return (w&0xFFFF0000)|(((A+0x8000)>>16)&0xFFFF)
    if k=='R_PPC_ADDR16_HI': return (w&0xFFFF0000)|((A>>16)&0xFFFF)
    if k=='R_PPC_ADDR16_LO': return (w&0xFFFF0000)|(A&0xFFFF)
    if k=='R_PPC_EMB_SDA21' and -0x8000<=A-SDA_BASE<0x8000: return (w&~0x1FFFFF)|(13<<16)|((A-SDA_BASE)&0xFFFF)
    return None
res=[(resolve(i,*x) if x[1] else x[0]) for i,x in enumerate(words)]
if None not in res:
    a=[('w',w) for w in res]
    b=[('w',w) for w in tgt]
    sm=difflib.SequenceMatcher(None,a,b,autojunk=False)
    same=sum(x.size for x in sm.get_matching_blocks())
    score=100.0*same/max(len(a),len(b))
    if score==100.0:
        print(f"{fn}: {score:.1f}%  ({same} matching, ours {len(a)} vs target {len(b)} instrs)"); sys.exit(0)
    resolved_score=score
else:
    resolved_score=None
if UNRESOLVED:
    # would not link: never report 100%
    print(f"{fn}: 0.0%  (unresolved symbols: {sorted(set(UNRESOLVED))})"); sys.exit(0)
a=[key(w[0],w[1]) for w in words]
_tt=subprocess.run(['python3',S+'/fn.py',fn[3:]],capture_output=True,text=True,cwd=R).stdout.splitlines()
_tt=[l.split('\t',1)[1] for l in _tt if l.startswith('/*')]
def tkind(j):
    if not _tt:  # target asm unavailable (function already split into its own unit)
        return words[j][1] if j < len(words) else None
    t=_tt[j] if j<len(_tt) else ''
    if '@sda21' in t: return 'R_PPC_EMB_SDA21'
    if '@ha' in t or '@l' in t or '@h' in t: return 'R_PPC_ADDR16_HA'
    return None
b=[tkey(t,tkind(i)) for i,t in enumerate(tgt)]
sm=difflib.SequenceMatcher(None,a,b,autojunk=False)
same=sum(x.size for x in sm.get_matching_blocks())
score=100.0*same/max(len(a),len(b))
if resolved_score is not None and score==100.0:
    # shape matches but a relocation resolves to the wrong symbol/address
    print(f"{fn}: {resolved_score:.1f}%  (reloc target mismatch; masked compare is 100%)")
    sys.exit(0)
print(f"{fn}: {score:.1f}%  ({same} matching, ours {len(a)} vs target {len(b)} instrs)")
if quiet or score==100.0: sys.exit(0)
# side by side diff: our text vs target disasm from build asm
tt=subprocess.run(['python3',S+'/fn.py',fn[3:]],capture_output=True,text=True,cwd=R).stdout.splitlines()
tt=[l.split('\t',1)[1] for l in tt if l.startswith('/*')]
for op,i1,i2,j1,j2 in sm.get_opcodes():
    if op=='equal':
        if i2-i1>4: print(f"  ... {i2-i1} equal ...")
        else:
            for i,j in zip(range(i1,i2),range(j1,j2)): print(f"   {txt[i][:44]:44} | {tt[j] if j<len(tt) else ''}")
    else:
        for k in range(max(i2-i1,j2-j1)):
            l=txt[i1+k][:44] if i1+k<i2 else ''
            r=tt[j1+k] if j1+k<j2 and j1+k<len(tt) else ''
            print(f" * {l:44} | {r}")
