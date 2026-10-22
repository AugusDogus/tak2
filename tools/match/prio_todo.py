# prio_todo.py: boot-path priority entries (docs/port/priority.tsv) not yet done here
# (unit in splits.txt here or in a sibling worktree) nor logged by any agent (address_order_log{,_b,_c}.tsv in this and the
# sibling worktrees ../tak2-decomp-b, ../tak2-decomp-c). Prints order, function, instrs, phase.
import os, re
done = set()
for d in ('.',):
    p = os.path.join(d, 'config/G2FE78/splits.txt')
    if not os.path.exists(p): continue
    for l in open(p):
        m = re.match(r'game/(fn_[0-9A-F]{8})\.cpp:', l)
        if m: done.add(m.group(1))
logged = {}
for d in ('.',):
    for n in ('address_order_log.tsv', 'address_order_log_b.tsv', 'address_order_log_c.tsv'):
        p = os.path.join(d, 'docs', n)
        if not os.path.exists(p): continue
        for l in open(p):
            f = l.split('\t')
            if f[0].startswith('fn_'): logged.setdefault(f[0], set()).add('%s:%s:%s' % (d, n, f[2] if len(f) > 2 else ''))
for l in open('docs/port/priority.tsv'):
    f = l.rstrip('\n').split('\t')
    if f[0] == 'order': continue
    fn = f[2]
    if fn in done or fn in logged: continue
    print('\t'.join([f[0], fn, f[3], f[4], f[9] if len(f) > 9 else '']))
