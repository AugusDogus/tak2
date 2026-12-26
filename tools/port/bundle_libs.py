#!/usr/bin/env python3
"""bundle_libs.py PROGRAM LIBDIR : copy every library that PROGRAM needs and that does not belong to macOS into LIBDIR (a folder beside or below PROGRAM),
name them by their place there in PROGRAM and in each other, and sign the changed files ad hoc. A program with macOS's own libraries only stays as it is."""
import os, re, shutil, subprocess, sys


def run(*a): return subprocess.run(a, check=True, capture_output=True, text=True).stdout


def needed(f):   # the libraries as named in f, without macOS's own and without the name that a library gives itself
    own = run('otool', '-D', f).split('\n')[1:]
    names = re.findall(r'^\t(.+) \(compatibility', run('otool', '-L', f), re.M)
    return [n for n in dict.fromkeys(names) if n not in own and not n.startswith(('/usr/lib/', '/System/'))]


def find(name, origin, program):   # where the library `name`, needed by the file `origin`, lies
    at = {'@loader_path': os.path.dirname(origin), '@executable_path': os.path.dirname(program)}
    head, _, rest = name.partition('/')
    if head in at: tries = [os.path.join(at[head], rest)]
    elif head == '@rpath':
        paths = re.findall(r'cmd LC_RPATH\n.*\n\s+path (.+) \(offset', run('otool', '-l', origin))
        tries = [os.path.join(re.sub(r'^@\w+', lambda m: at.get(m[0], m[0]), p), rest) for p in paths + ['@loader_path']]
    else: tries = [name]
    for t in tries:
        if os.path.exists(t): return os.path.realpath(t)
    sys.exit('bundle_libs: %s needs %s, which was not found (looked at %s)' % (origin, name, ', '.join(tries)))


def main():
    program, libdir = map(os.path.abspath, sys.argv[1:3])
    ref = '@executable_path/' + os.path.relpath(libdir, os.path.dirname(program)) + '/'
    origins, todo, changes = {}, [(program, program)], []   # origins: file name in LIBDIR -> where it came from
    while todo:
        origin, copy = todo.pop()
        change = []
        for name in needed(origin):
            src, base = find(name, origin, program), os.path.basename(name)
            if base not in origins:
                origins[base] = src; os.makedirs(libdir, exist_ok=True); dst = os.path.join(libdir, base)
                shutil.copyfile(src, dst); os.chmod(dst, 0o755); todo.append((src, dst))
            elif origins[base] != src: sys.exit('bundle_libs: two different libraries are called %s: %s and %s' % (base, origins[base], src))
            change += ['-change', name, ref + base]
        if copy != program: change += ['-id', ref + os.path.basename(copy)]
        if change: changes.append((copy, change))
    for copy, change in changes:
        run('install_name_tool', *change, copy); run('codesign', '-s', '-', '-f', copy)
    if origins: print('bundled %d libraries of %s (%.0f MB)' % (len(origins), os.path.basename(program), sum(os.path.getsize(os.path.join(libdir, b)) for b in origins) / 1e6))


if __name__ == '__main__': main()
