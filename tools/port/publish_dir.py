#!/usr/bin/env python3
# publish_dir.py SRC DEST: replace the published folder DEST (build/port/stable, build/port/experimental) with a copy of SRC, safely:
#   - never while anything runs from DEST: if any process has a file open under it (a running tak2's executable, its working directory, ffmpeg, a
#     card or state file), nothing is touched and the exit status is 3 (user rule 2026-10-06: never replace files under a running game);
#   - the new version is copied next to DEST first (DEST.new.<stamp>), then switched with two renames (DEST -> DEST.old.<stamp>, new -> DEST);
#   - old versions are removed only when nothing uses them (kept otherwise, and cleaned up by a later publish).
# Signals nothing, kills nothing.
import os, sys, shutil, subprocess, time, glob
def users(path):
    """PIDs that RUN from path: an executable/library mapped from it (txt), the working directory in it (cwd), or a file in it open for
    writing. Read-only handles do not block (a VM sharing the repository folder holds hundreds of them; the rename-based switch keeps the
    old files alive for any reader). lsof +D, read-only inspection."""
    if not os.path.exists(path): return []
    r = subprocess.run(['lsof', '-F', 'pfan', '+D', os.path.realpath(path)], capture_output=True, text=True)
    busy = set(); pid = None; fd = None; mode = ''
    for line in r.stdout.split('\n'):
        if not line: continue
        k, v = line[0], line[1:]
        if k == 'p': pid = int(v)
        elif k == 'f': fd = v; mode = ''
        elif k == 'a': mode = v
        elif k == 'n' and pid is not None:
            if fd in ('txt', 'cwd') or 'w' in mode or 'u' in mode: busy.add(pid)
    return sorted(busy - {os.getpid()})
def main():
    src, dest = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
    busy = users(dest)
    if busy:
        info = subprocess.run(['ps', '-o', 'pid=,command=', '-p', ','.join(map(str, busy))], capture_output=True, text=True).stdout.strip()
        print('publish_dir: NOT switching %s - in use by:\n%s' % (dest, info)); sys.exit(3)
    stamp = time.strftime('%Y%m%d_%H%M%S'); new = '%s.new.%s' % (dest, stamp)
    shutil.copytree(src, new, symlinks=True)
    if users(dest): print('publish_dir: %s came into use while copying; not switching (the copy stays at %s)' % (dest, new)); sys.exit(3)
    old = '%s.old.%s' % (dest, stamp)
    if os.path.exists(dest): os.rename(dest, old)
    os.rename(new, dest)
    print('publish_dir: %s switched (previous version at %s)' % (dest, old if os.path.exists(old) else '-'))
    for o in sorted(glob.glob(dest + '.old.*'))[:-2]:   # keep the last two old versions; remove the rest when unused
        if not users(o): shutil.rmtree(o, ignore_errors=True)
if __name__ == '__main__': main()
