#!/usr/bin/env python3
"""check_disc.py ISO [--dol MAIN_DOL] [--out orig/G2FE78]

Checks that ISO is Tak 2: The Staff of Dreams for GameCube, USA (game ID G2FE78), takes main.dol out of it (or checks the
main.dol given with --dol), verifies its SHA-1 and writes:
  OUT/sys/main.dol   the game executable (decomp + runtime input)
  OUT/game.iso       a link to ISO (the runtime reads the game's files straight from the disc image)
Plain .iso and NKit .iso images work. Other formats (.rvz, .ciso, .gcz, .wbfs) must be converted to ISO first, for example
with Dolphin's "Convert File..." (format ISO).
"""
import hashlib, os, struct, sys

GAME_ID = b'G2FE78'
DOL_SHA1 = 'ef623a8ce7bbc1e320bacae8ea62be4664ec92c6'
DOL_SIZE = 3922016


def die(msg):
    sys.stderr.write('check_disc: %s\n' % msg)
    sys.exit(1)


def dol_size(head):
    # 7 text + 11 data sections: file offsets at 0x00, sizes at 0x90
    offs = struct.unpack('>18I', head[0x00:0x48])
    sizes = struct.unpack('>18I', head[0x90:0xD8])
    return max(o + s for o, s in zip(offs, sizes) if s)


def main():
    args = sys.argv[1:]
    if not args or args[0].startswith('-'):
        die('usage: check_disc.py ISO [--dol MAIN_DOL] [--out DIR]')
    iso = os.path.abspath(args[0])
    out = args[args.index('--out') + 1] if '--out' in args else 'orig/G2FE78'
    dol_in = args[args.index('--dol') + 1] if '--dol' in args else None
    if not os.path.isfile(iso):
        die('no such file: %s' % iso)
    with open(iso, 'rb') as f:
        hdr = f.read(0x440)
        if len(hdr) < 0x440 or hdr[0x1C:0x20] != b'\xC2\x33\x9F\x3D':   # GameCube disc magic
            die('%s is not a GameCube disc image (convert .rvz/.ciso/.gcz to ISO first)' % iso)
        gid = hdr[0:6]
        if gid != GAME_ID:
            die('wrong game or region: disc ID %s, this project needs %s (Tak 2: The Staff of Dreams, USA)' % (gid.decode('latin1'), GAME_ID.decode()))
        if dol_in:
            dol = open(dol_in, 'rb').read()
        else:
            (dol_off,) = struct.unpack('>I', hdr[0x420:0x424])
            f.seek(dol_off)
            head = f.read(0x100)
            f.seek(dol_off)
            dol = f.read(dol_size(head))
    sha = hashlib.sha1(dol).hexdigest()
    if sha != DOL_SHA1 or len(dol) != DOL_SIZE:
        die('main.dol SHA-1 %s (%d bytes) does not match the USA release (%s, %d bytes); a modified or different revision is not supported'
            % (sha, len(dol), DOL_SHA1, DOL_SIZE))
    os.makedirs(os.path.join(out, 'sys'), exist_ok=True)
    dp = os.path.join(out, 'sys', 'main.dol')
    with open(dp, 'wb') as g:
        g.write(dol)
    link = os.path.join(out, 'game.iso')
    if os.path.realpath(link) != os.path.realpath(iso):   # the image itself may lie there
        if os.path.lexists(link):
            os.remove(link)
        os.symlink(iso, link)
    print('disc OK: %s (G2FE78), main.dol SHA-1 %s' % (os.path.basename(iso), sha))
    print('wrote %s and %s -> %s' % (dp, link, iso))


if __name__ == '__main__':
    main()
