import re,glob,json,collections,sys
def game(a): return 0x800034A0<=a<0x80188000 or 0x801B0000<=a<0x80300000
funcs={}
for f in sorted(glob.glob('build/G2FE78/asm/auto_01_*_text.s')):
    cur=None
    for line in open(f):
        m=re.match(r'\.fn (fn_([0-9A-F]{8})),',line)
        if m: cur=m.group(1); funcs[cur]=[]; continue
        if line.startswith('.endfn'): cur=None; continue
        if cur and line.startswith('/*'): funcs[cur].append(line.split('\t',1)[1].strip())
        elif cur and line.startswith('.L'): funcs[cur].append('LABEL')
def norm(i):
    i=re.sub(r'"[^"]*"','SYM',i)
    i=re.sub(r'\b(fn|lbl|jumptable|gap)_[0-9A-Fa-f_]+(@\w+)?','SYM',i)
    i=re.sub(r'[A-Za-z_]\w*@(ha|l|h|sda21)','SYM',i)
    i=re.sub(r'\.L_[0-9A-F]+','L',i)
    i=re.sub(r'-?0x[0-9a-fA-F]+|\b-?\d+\b(?!\))','#',i)
    return i
done=set(re.findall(r'^game/(fn_[0-9A-F]{8})\.cpp:',open('config/G2FE78/splits.txt').read(),re.M))
groups=collections.defaultdict(list)
for n,ins in funcs.items():
    a=int(n[3:],16)
    if not game(a) or n in done: continue
    key=tuple(norm(x) for x in ins)
    groups[key].append(n)
json.dump({'\n'.join(k):v for k,v in groups.items()},open(sys.argv[1],'w'))
big=sorted(groups.items(),key=lambda kv:-len(kv[1]))
tot=sum(len(v) for v in groups.values())
print('unmatched game functions:',tot,' distinct shapes:',len(groups),' shapes with >=2 members:',sum(1 for v in groups.values() if len(v)>1),' functions in them:',sum(len(v) for v in groups.values() if len(v)>1))
for k,v in big[:40]:
    print(f"\n[{len(v)} fns, {len([x for x in k if x!='LABEL'])} instrs] e.g. {v[0]}")
    print('   '+' ; '.join(k)[:300])
