#!/usr/bin/env python3
# procutil.py: run child processes so that a timeout or abort kills ONLY what this script started.
# Rule (user, 2026-10-06, after a script's `pkill -9 -x tak2` killed the user's own game): never signal a process by name. Every child runs in its own
# session / process group (start_new_session=True); on a timeout the whole group of THAT child is killed (tak2 and the ffmpeg it started), nothing else.
import os, signal, subprocess

def kill_own(p):
    """kill the process group of a Popen we started (and the child itself if the group is gone)"""
    try: os.killpg(p.pid, signal.SIGKILL)
    except (ProcessLookupError, PermissionError): pass
    try: p.kill()
    except ProcessLookupError: pass

def popen_own(cmd, **kw):
    kw.setdefault('start_new_session', True)
    return subprocess.Popen(cmd, **kw)

def run_own(cmd, timeout=None, capture_output=False, text=False, input=None, **kw):
    """subprocess.run with the child in its own process group; on timeout that group is killed and TimeoutExpired is raised"""
    if capture_output: kw['stdout'] = subprocess.PIPE; kw['stderr'] = subprocess.PIPE
    if input is not None: kw['stdin'] = subprocess.PIPE
    p = popen_own(cmd, text=text, **kw)
    try: out, err = p.communicate(input=input, timeout=timeout)
    except subprocess.TimeoutExpired:
        kill_own(p); out, err = p.communicate(); raise subprocess.TimeoutExpired(cmd, timeout, output=out, stderr=err)
    except BaseException:
        kill_own(p); p.wait(); raise
    return subprocess.CompletedProcess(cmd, p.returncode, out, err)
