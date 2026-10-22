#!/usr/bin/env python3
# mark_changed.py LIST BASELINE_COMMIT [--dry]: of the units in LIST, mark as reconverted (tools/port/mark_reconverted.py) those whose GENERATED code
# (runtime/generated/FN_unit.cpp and FN_invoke.cpp) differs from BASELINE_COMMIT's once comments and whitespace are ignored. A merge that only edits
# comments (ppcdiff steering lines, notes) leaves verdicts alone; units not generated at the baseline had no verdict for that binary and are skipped.
import os, re, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def code(text):
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = re.sub(r'//[^\n]*', ' ', text)
    text = re.sub(r'\b(fn_[0-9A-F]{8})_s\d+\b', r'\1', text)   # stub-variant suffixes are renumbered by gen_overrides as other units change
    return re.sub(r'\s+', ' ', text).strip()


def main():
    lst, base = sys.argv[1], sys.argv[2]
    changed = []
    for fn in (l.strip() for l in open(lst) if l.strip()):
        diff = False; known = False
        for part in ('unit', 'invoke'):
            p = 'runtime/generated/%s_%s.cpp' % (fn, part)
            old = subprocess.run(['git', '-C', R, 'show', '%s:%s' % (base, p)], capture_output=True, text=True)
            if old.returncode: continue
            known = True
            new = open(os.path.join(R, p)).read() if os.path.exists(os.path.join(R, p)) else ''
            if code(old.stdout) != code(new): diff = True
        if known and diff: changed.append(fn)
    out = lst + '.changed'
    open(out, 'w').write(''.join(f + '\n' for f in changed))
    print('%d of the listed units changed (comments ignored) -> %s' % (len(changed), out))
    if changed and '--dry' not in sys.argv:
        subprocess.run([sys.executable, os.path.join(R, 'tools/port/mark_reconverted.py'), out], check=True)


if __name__ == '__main__':
    main()
