#!/usr/bin/env python3
"""diskguard.py check | prune [DIR...]: the port agent's disk rule (user, 2026-10-11 after the disk filled up at ~22:00):
build/port stays under 25 GB and the disk keeps at least 40 GB free (50 until 2026-10-12).

  check          before starting any job: if the disk has < 50 GB free or build/port > 25 GB, prune old run artifacts first; exit 1 if the
                 limits still do not hold (the job must not start).
  prune [DIR..]  at the end of a job: delete the run artifacts (memory-card images, device audio captures, run save states, memory dumps,
                 frame screenshots) inside the job's own output folders DIR, and anywhere in build/port when older than 6 hours.

Run artifacts are only ever derived files of finished runs; reports, logs, results (json/txt/md/tsv/out), the level states (build/port/states),
the tapes, the published and candidate folders (stable, experimental, experimental_work, aot_cand*), the known-good app builds (aot_app30, known_good/)
and scan outputs (gm/) are never touched.
"""
import os, sys, time, shutil

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BP = R + '/build/port'
MIN_FREE = 40 * 2**30; MAX_BP = 25 * 2**30   # free-space floor lowered from 50 GB by the user on 2026-10-12 ~10:40
ART = ('.raw', '.wav', '.t2s', '.bin', '.png')
KEEP = ('stable', 'experimental', 'experimental_work', 'states', 'env', 'gm', 'cov', 'reference', 'tapes', 'rt', 'art', 'lighting_shots', 'launcher_shots', 'app_recs',
        'aot_app30', 'aot_app34', 'known_good')   # aot_app34: the app since 2026-10-13 14:04 (aot_app30 minus fn_80236EDC/fn_80236DB8); aot_app30 / known_good: the user's known-good 60 fps app build (2026-10-12 23:45, binary f4e0752e, tag good-60fps-2345): never deleted   # reference: the gate's reference recording (deleted once by hand, 2026-10-11 23:00)


def protected(rel):
    top = rel.split(os.sep)[0]
    return top in KEEP or top.startswith('aot_cand') or ('/shots/' in '/' + rel + '/' and top.startswith('tour'))


def free(): return shutil.disk_usage(BP).free


def size(d):
    t = 0
    for root, _, files in os.walk(d):
        for f in files:
            try: t += os.lstat(os.path.join(root, f)).st_size
            except OSError: pass
    return t


def prune(dirs=(), min_age=6 * 3600):
    n = b = 0; now = time.time()
    targets = [(os.path.abspath(d), 0) for d in dirs] + [(BP, min_age)]
    for top, age in targets:
        for root, dirs, files in os.walk(top):
            if '.git' in dirs or '.git' in files or 'CMakeCache.txt' in files or '_deps' in dirs: dirs[:] = []; continue   # a git checkout or a CMake build tree (its fetched sources hold .png/.raw/.bin inputs: the 23:00 hand delete broke freetype's configure.raw)   # a git checkout/worktree (wt50 held tracked .png files): never prune inside one
            rel_root = os.path.relpath(root, BP)
            for f in files:
                if not f.endswith(ART): continue
                rel = os.path.normpath(os.path.join(rel_root, f))
                if rel.startswith('..') or protected(rel): continue
                p = os.path.join(root, f)
                try:
                    st = os.lstat(p)
                    if now - st.st_mtime < age: continue
                    os.remove(p); n += 1; b += st.st_size
                except OSError: pass
    return n, b


def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'check'
    if cmd == 'prune':
        n, b = prune(sys.argv[2:]); print('diskguard: pruned %d run artifacts, %.1f GB; free %.1f GB' % (n, b / 2**30, free() / 2**30)); return 0
    fr, bp = free(), size(BP)
    if fr < MIN_FREE or bp > MAX_BP:
        for age in (6 * 3600, 3600):   # older artifacts first; then anything older than an hour (never a running job's fresh files)
            n, b = prune(min_age=age); fr, bp = free(), size(BP)
            print('diskguard: pruned %d artifacts older than %d h (%.1f GB)' % (n, age // 3600, b / 2**30))
            if fr >= MIN_FREE and bp <= MAX_BP: break
    ok = fr >= MIN_FREE and bp <= MAX_BP
    print('diskguard: free %.1f GB (need 40), build/port %.1f GB (max 25): %s' % (fr / 2**30, bp / 2**30, 'OK' if ok else 'REFUSED - clean up by hand first'))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
