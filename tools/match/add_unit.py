# usage: add_unit.py fn_XXXXXXXX size_hex src_file [--equivalent]  -> registers a single-function unit
# --equivalent: Object(Equivalent, ...) (built and scored, but the original asm is linked
# unless configured with --non-matching). Re-running without the flag promotes it to Matching.
import re,sys,shutil
name,size,src=sys.argv[1],int(sys.argv[2],16),sys.argv[3]
status='Equivalent' if '--equivalent' in sys.argv else 'Matching'
addr=int(name[3:],16)
unit=f"game/{name}.cpp"
sp='config/G2FE78/splits.txt'
s=open(sp).read()
if unit+':' not in s:
    s=s.rstrip('\n')+f"\n\n{unit}:\n\t.text       start:0x{addr:08X} end:0x{addr+size:08X}\n"
    open(sp,'w').write(s)
cp='configure.py'
c=open(cp).read()
# keep every game unit (Matching or Equivalent), sorted by address
pairs=re.findall(r'            Object\((Matching|Equivalent|NonMatching), "game/fn_([0-9A-F]{8})\.cpp"\),\n',c)
objs={a:st for st,a in pairs}
if objs.get(name[3:])!=status:
    objs[name[3:]]=status
    lib=c.index('"lib": "game"')
    start=c.index('            Object(',c.index('"objects": [',lib))
    block_end=c.index('        ],',start)
    newblock=''.join(f'            Object({objs[a]}, "game/fn_{a}.cpp"),\n' for a in sorted(objs))
    c=c[:start]+newblock+c[block_end:]
    open(cp,'w').write(c)
shutil.copyfile(src,f'src/{unit}')
