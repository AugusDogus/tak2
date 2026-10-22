#!/usr/bin/env python3
"""claim.py: reserve a function before working on it, so two people never decompile the same one.

  python3 tools/claim.py fn_80012345 --who your-github-name   claim (fails if anyone holds it)
  python3 tools/claim.py --release fn_80012345                 give it back (or simply land the unit: a claim on a
                                                               function that has a unit in splits.txt is stale)
  python3 tools/claim.py --list                                show current claims

A claim is the directory claims/<fn> with one file, OWNER (who + UTC date). Creating it is an atomic mkdir, so it also
works as a lock between several local sessions/agents sharing one checkout. Commit the claim and push it (a draft pull
request is fine) so other contributors see it; claims older than 30 days without a pull request may be taken over.
"""
import datetime, os, re, sys

R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
C = os.path.join(R, 'claims')


def has_unit(fn):
    try:
        return ('game/%s.cpp:' % fn) in open(os.path.join(R, 'config/G2FE78/splits.txt')).read()
    except OSError:
        return False


def main():
    a = sys.argv[1:]
    if not a:
        print(__doc__)
        return 1
    if a[0] == '--list':
        for fn in sorted(os.listdir(C)) if os.path.isdir(C) else []:
            p = os.path.join(C, fn, 'OWNER')
            if os.path.isfile(p):
                print('%s  %s%s' % (fn, open(p).read().strip(), '  (stale: unit exists)' if has_unit(fn) else ''))
        return 0
    if a[0] == '--release':
        p = os.path.join(C, a[1])
        if os.path.isfile(os.path.join(p, 'OWNER')):
            os.remove(os.path.join(p, 'OWNER'))
        os.rmdir(p)
        print('released', a[1])
        return 0
    fn = a[0]
    if not re.fullmatch(r'fn_[0-9A-F]{8}', fn):
        sys.exit('claim.py: expected a name like fn_80012345')
    who = a[a.index('--who') + 1] if '--who' in a else os.environ.get('TAK2_CLAIM_WHO', '')
    if not who:
        sys.exit('claim.py: say who you are with --who NAME (or TAK2_CLAIM_WHO)')
    if has_unit(fn):
        print('note: %s already has a unit in splits.txt (you may be improving an Equivalent)' % fn)
    os.makedirs(C, exist_ok=True)
    try:
        os.mkdir(os.path.join(C, fn))   # atomic: exactly one claimant wins
    except FileExistsError:
        p = os.path.join(C, fn, 'OWNER')
        sys.exit('claim.py: %s is already claimed (%s)' % (fn, open(p).read().strip() if os.path.isfile(p) else '?'))
    with open(os.path.join(C, fn, 'OWNER'), 'w') as f:
        f.write('%s %s\n' % (who, datetime.datetime.now(datetime.timezone.utc).strftime('%Y-%m-%d')))
    print('claimed %s for %s: commit claims/%s and push it' % (fn, who, fn))
    return 0


if __name__ == '__main__':
    sys.exit(main())
