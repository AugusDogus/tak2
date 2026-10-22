# vslots.py FN : list the vtable delta offsets used by each blrl in the original and in our compile (agent C)
import re, subprocess, sys
fn = sys.argv[1]
o = subprocess.run(['python3', 'tools/match/fn.py', fn.replace('fn_', '')], capture_output=True, text=True).stdout.splitlines()
def scan(lines, pat):
    out = []; recent = []
    for l in lines:
        m = re.search(pat, l)
        if m: recent.append(int(m.group(1), 0))
        if 'blrl' in l:
            out.append(recent[-1] if recent else None); recent = []
    return out
orig = scan(o, r'lha\s+r\d+,\s*(0x[0-9a-f]+|\d+)\(r\d+\)')
ob = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-d', 'build/match/m/diff_%s.o' % fn], capture_output=True, text=True).stdout.splitlines()
ours = scan(ob, r'lha\s+r\d+,(-?\d+)\(r\d+\)')
print('orig', [hex(x) if x is not None else None for x in orig])
print('ours', [hex(x) if x is not None else None for x in ours])
print('slots orig', [(x - 8) // 8 if x is not None else None for x in orig])
print('slots ours', [(x - 8) // 8 if x is not None else None for x in ours])
