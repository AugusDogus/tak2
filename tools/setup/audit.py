#!/usr/bin/env python3
"""audit.py ISO [--root .] [--names 'name1,name2'] : check a checkout before publishing it.

Scans every file git would publish (git ls-files, else every file under --root) for
  1. disc files: any file whose SHA-1 equals a file on the disc (FST files, boot.bin, bi2.bin, apploader, fst.bin, main.dol)
  2. DOL content: binary windows of 32 bytes found in main.dol; in text, runs of >= 8 consecutive 32-bit hex words or
     >= 32 hex bytes that occur in main.dol (byte arrays / tables copied out of the executable)
  3. headers: the disc header (G2FE78 + GameCube magic) and the DOL header, raw or as hex text
  4. disc assets: hex byte runs of >= 64 bytes found anywhere on the disc
  5. large or binary files (listed for review)
  6. personal info: the --names you pass, plus home-directory paths, e-mail addresses
  7. secrets: API key / token / private key patterns
Exit status 1 when anything in 1-4, 6 or 7 is found.
"""
import hashlib, mmap, os, re, struct, subprocess, sys

args = sys.argv[1:]
if not args:
    sys.exit(__doc__)
ISO = args[0]
ROOT = args[args.index('--root') + 1] if '--root' in args else '.'
NAMES = [n for n in (args[args.index('--names') + 1].split(',') if '--names' in args else []) if n]

try:
    files = subprocess.run(['git', '-C', ROOT, 'ls-files', '-co', '--exclude-standard'], capture_output=True, text=True, check=True).stdout.split('\n')
    files = [f for f in files if f and os.path.isfile(os.path.join(ROOT, f))]
except (subprocess.CalledProcessError, FileNotFoundError):
    files = [os.path.relpath(os.path.join(d, f), ROOT) for d, _, fs in os.walk(ROOT) if '/.git' not in d for f in fs]

iso_f = open(ISO, 'rb')
disc = mmap.mmap(iso_f.fileno(), 0, access=mmap.ACCESS_READ)
hdr = disc[:0x440]
dol_off, fst_off, fst_sz = struct.unpack('>III', hdr[0x420:0x42C])
dh = disc[dol_off:dol_off + 0x100]
dol_len = max(o + s for o, s in zip(struct.unpack('>18I', dh[:0x48]), struct.unpack('>18I', dh[0x90:0xD8])) if s)
dol = bytes(disc[dol_off:dol_off + dol_len])

# 1. disc file hashes
fst = disc[fst_off:fst_off + fst_sz]
n = struct.unpack('>I', fst[8:12])[0]
disc_files = {'boot.bin': (0, 0x440), 'bi2.bin': (0x440, 0x2000), 'fst.bin': (fst_off, fst_sz), 'main.dol': (dol_off, dol_len)}
names = fst[n * 12:]
for i in range(1, n):
    fl = fst[i * 12]
    no = int.from_bytes(fst[i * 12 + 1:i * 12 + 4], 'big')
    a, b = struct.unpack('>II', fst[i * 12 + 4:i * 12 + 12])
    if not fl:
        disc_files[names[no:names.index(b'\0', no)].decode('latin1')] = (a, b)
al = struct.unpack('>II', disc[0x2440 + 0x14:0x2440 + 0x1C])
disc_files['apploader.img'] = (0x2440, 0x20 + al[0] + al[1])
by_size = {}
for nm, (o, s) in disc_files.items():
    by_size.setdefault(s, []).append((nm, o))
problems, review = [], []
for f in files:
    p = os.path.join(ROOT, f)
    sz = os.path.getsize(p)
    if sz in by_size:
        h = hashlib.sha1(open(p, 'rb').read()).digest()
        for nm, o in by_size[sz]:
            if hashlib.sha1(disc[o:o + sz]).digest() == h:
                problems.append('%s is the disc file %s' % (f, nm))

# 2./3. DOL windows
W = 32
dolwin = set(dol[i:i + W] for i in range(0, len(dol) - W, 4))
HEX8 = re.compile(rb'(?:0x)?([0-9A-Fa-f]{8})\b')
HEXB = re.compile(rb'0x([0-9A-Fa-f]{2})\b')


def is_text(b):
    return b'\0' not in b[:8192]


markers = {'disc header': hdr[:6] + hdr[6:0x20], 'DOL header': dh[:0x48]}
for f in files:
    b = open(os.path.join(ROOT, f), 'rb').read()
    sz = len(b)
    if not is_text(b):
        review.append('binary file %s (%d bytes)' % (f, sz))
        hits = sum(1 for i in range(0, sz - W, 1) if b[i:i + W] in dolwin)
        if hits:
            problems.append('%s: %d 32-byte windows of main.dol' % (f, hits))
    elif sz > 1_000_000:
        review.append('large text file %s (%d bytes)' % (f, sz))
    for what, m in markers.items():
        if m in b or m.hex().encode() in b.lower():
            problems.append('%s contains the %s' % (f, what))
    if is_text(b):
        # runs of consecutive 32-bit hex words (tables, instruction words) present in the DOL in the same order
        words = [(m.start(), m.group(1)) for m in HEX8.finditer(b)]
        run = []
        for k, (pos, w) in enumerate(words):
            if run and pos - words[k - 1][0] > 24:
                run = []
            run.append(bytes.fromhex(w.decode()))
            if len(run) >= 8 and b''.join(run[-8:]) in dolwin:
                if all(0x80000000 <= int.from_bytes(x, 'big') < 0x81800000 for x in run[-8:]):
                    review.append('%s: address list near byte %d equals a pointer table in main.dol (symbol references)' % (f, pos))
                else:
                    problems.append('%s: hex word table near byte %d matches main.dol' % (f, pos))
                run = []
        # byte arrays: 0x12, 0x34, ...
        byts, last = [], -10
        for m in HEXB.finditer(b):
            if m.start() - last > 8:
                if len(byts) >= 32:
                    blob = bytes(byts)
                    if dol.find(blob[:32]) >= 0:
                        problems.append('%s: byte array near byte %d copies main.dol' % (f, last))
                    elif len(blob) >= 64 and disc.find(blob[:64]) >= 0:
                        problems.append('%s: byte array near byte %d copies data from the disc' % (f, last))
                byts = []
            byts.append(int(m.group(1), 16))
            last = m.start()

# 6./7. personal info and secrets
home = os.path.expanduser('~')
pers = [re.escape(x) for x in NAMES] + [re.escape(home), r'/Users/[A-Za-z0-9._-]+', r'/home/[a-z][A-Za-z0-9._-]+', r'[A-Za-z0-9._%+-]+@(?:gmail|yahoo|hotmail|outlook|icloud|proton)\.[a-z]+']
PERS = re.compile('|'.join(pers).encode(), re.I)
SECRET = re.compile(rb'AKIA[0-9A-Z]{16}|gh[pousr]_[A-Za-z0-9]{36}|github_pat_[A-Za-z0-9_]{40,}|sk-[A-Za-z0-9_-]{20,}|sk-ant-[A-Za-z0-9_-]{20,}|xox[baprs]-[A-Za-z0-9-]{10,}'
                    rb'|-----BEGIN [A-Z ]*PRIVATE KEY-----|AIza[0-9A-Za-z_-]{35}|(?:api[_-]?key|secret|password|passwd|token)\s*[:=]\s*["\'][^"\'\s]{12,}["\']', re.I)
for f in files:
    b = open(os.path.join(ROOT, f), 'rb').read()
    for m in PERS.finditer(b):
        problems.append('%s: personal info "%s"' % (f, m.group(0).decode('latin1')))
    for m in SECRET.finditer(b):
        problems.append('%s: possible secret "%s..."' % (f, m.group(0)[:24].decode('latin1')))

print('audited %d files against %s (%d disc files, main.dol %d bytes)' % (len(files), os.path.basename(ISO), len(disc_files), len(dol)))
for r in review:
    print('REVIEW  ' + r)
for p in problems:
    print('PROBLEM ' + p)
print('result: %d problems, %d files to review' % (len(problems), len(review)))
sys.exit(1 if problems else 0)
