import os, sys,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from famlib import load_funcs
from stamp import shape
funcs=load_funcs()
g=collections.defaultdict(list)
for f,ins in funcs.items(): g[shape(ins)[0]].append(f)
mn=int(sys.argv[1]) if len(sys.argv)>1 else 4
big=sorted([v for v in g.values() if len(v)>=mn],key=lambda v:(-len(v),v[0]))
print(len(funcs),'unmatched;',len(big),f'groups with >={mn} members,',sum(len(v) for v in big),'functions')
for v in big: print(len(v), v[0], len(funcs[v[0]]))
