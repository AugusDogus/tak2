# export_env.py - write the tables the C++ runtime needs (function table, stub list, selected symbols) from the same
# configuration boot_trace.py uses, so both runtimes stub exactly the same SDK functions.   usage: export_env.py [DIR]
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
import bootenv
out = sys.argv[1] if len(sys.argv) > 1 else 'build/port/env'
os.makedirs(out, exist_ok=True)
emu, os_, _ = bootenv.make()
with open(out + '/funcs.tsv', 'w') as f:
    for a in emu.fstarts: f.write('%08X %X\n' % (a, emu.fsize.get(a, 0)))
import hle
with open(out + '/stubs.tsv', 'w') as f:
    for a in sorted(set(os_.stubs) | set(hle.EXTRA_NAMES)):
        f.write('%08X %s\n' % (a, hle.EXTRA_NAMES.get(a, os_.stubs.get(a, 'fn_%08X' % a))))
with open(out + '/syms.tsv', 'w') as f:
    for n in ('memset', 'memcpy', 'memmove'): f.write('%s %08X\n' % (n, emu.sym_by_name[n]))
print('exported to', out)
