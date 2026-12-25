# bootenv.py - build the emulator + SDK stub environment used by boot_trace.py and gxprobe.py
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from dolemu import Emu, Halt, M32, s32
import hle

R = os.getcwd()
GX_LO, GX_HI = 0x8031D000, 0x803279A8   # GX 0x8031D000-0x80324848, GD 0x80324848-0x803279A8; VM/ARAM code starts at fn_803279A8


# GX functions whose hardware wait loops cannot run without a GPU: stay HLE even in native-GX mode
KEEP_STUB = {0x80320534}   # GXDrawDone: sleeps until the (absent) PE finish interrupt


def make(verbose=False, native_gx=False, MW=()):
    emu = Emu(R + '/orig/G2FE78/sys/main.dol', R + '/config/G2FE78/symbols.txt')
    sy = emu.sym_by_name

    stub = {}
    for l in open(R + '/tools/port/data/sdk_stubs.txt'):
        if l[0] != '#': a, nm = l.split(); stub[int(a, 16)] = nm
    if native_gx:
        for a in [a for a in stub if GX_LO <= a < GX_HI and a not in hle.EXTRA_NAMES and a not in KEEP_STUB]: del stub[a]

    for rng in filter(None, os.environ.get('GXI_NATIVE', '').split(',')):   # extra address ranges to run natively: lo-hi (hex)
        lo, hi = (int(x, 16) for x in rng.split('-'))
        for a in [a for a in stub if lo <= a < hi]: del stub[a]

    hlelog = []
    os_ = hle.OS(emu, hlelog, verbose)
    iso = os.environ.get('TAK2_ISO', R + '/orig/G2FE78/game.iso')
    if os.path.exists(iso): os_.disc = hle.Disc(iso)
    os_.install(emu, stub)


    def memset(e):
        d, v, n = e.r[3], e.r[4] & 0xff, e.r[5]
        e.write_bytes(d, bytes([v]) * n)
        return d


    def memcpy(e):
        d, s_, n = e.r[3], e.r[4], e.r[5]
        e.write_bytes(d, e.read_bytes(s_, n))
        return d


    emu.hle[sy['memset']] = memset
    emu.hle[sy['memcpy']] = memcpy
    emu.hle[sy['memmove']] = memcpy


    def thread_exit(e):
        os_.current.state = 'done'
        os_.block_current()


    emu.hle[0x80000008] = thread_exit
    emu.hle[0x80196E34] = lambda e: 0   # SN runtime `sc; blr` (debugger call): no-op

    emu.mw = set(MW)
    # OS low-memory globals normally written by the boot ROM / OSInit
    for a, v in ((0x80000028, 0x01800000), (0x8000002C, 0x10000002), (0x800000D0, 0x01800000), (0x800000EC, 0x81800000),
                 (0x800000F0, 0x01800000), (0x800000F8, 162000000), (0x800000FC, 486000000), (0x80000034, 0x81700000),
                 (0x80000038, 0), (0x800000CC, 1)):
        emu.ww(a, v)
    emu.r[1] = 0x804174E0
    return emu, os_, hlelog
