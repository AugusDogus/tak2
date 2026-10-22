# hle.py - high-level replacements for the Dolphin OS/SDK entry points reached by Tak 2's boot, for dolemu.py.
# Cooperative threads (switch only at blocking calls or when a higher-priority thread is resumed),
# message queues, a virtual tick clock, and recording stubs for GX/VI/PAD/AX/AR/CARD.
import sys, os, re, csv, collections
from dolemu import Halt, M32, s32

# Names for SDK entry points that symbols.txt leaves as fn_XXXXXXXX (identified from call sites/arguments).
EXTRA_NAMES = {
    0x8019AA28: 'OSInitMessageQueue',
    0x8019CB9C: 'OSCreateThread',
    0x8019E38C: 'DVDFastOpen',
    0x8019AA88: 'OSSendMessage',
    0x8019AB50: 'OSReceiveMessage',
    0x8019DD28: 'OSInitMutex',
    0x8019DD60: 'OSLockMutex',
    0x8019DE3C: 'OSUnlockMutex',
    0x8019C594: 'OSGetCurrentThread',
    0x801A2AF0: 'VISetPostRetraceCallback',
    0x801A3790: 'VIConfigure',
    0x80320474: 'GXSetDrawSync',
    0x80320528: 'GXReadDrawSync',
}


MAIN_THREAD = 0x816FF000


class Disc:
    """Read-only view of the game disc image (GC .iso / .nkit.iso with an intact FST)."""
    def __init__(self, path):
        import struct
        self.f = open(path, 'rb')
        h = self.f.read(0x440)
        dol, fst, fsz, _ = struct.unpack('>4I', h[0x420:0x430])
        self.f.seek(fst); d = self.f.read(fsz)
        n = struct.unpack('>I', d[8:12])[0]
        names = d[n * 12:]
        self.ents = []
        for i in range(n):
            t = d[i * 12]; no = int.from_bytes(d[i * 12 + 1:i * 12 + 4], 'big')
            a, b = struct.unpack('>II', d[i * 12 + 4:i * 12 + 12])
            self.ents.append((t, names[no:names.index(b'\0', no)].decode('latin1'), a, b))
        # path -> entry (case-insensitive)
        self.index = {}
        def walk(i, prefix):
            t, nm, a, b = self.ents[i]
            j = i + 1
            end = b if t == 1 else i + 1
            if t == 1:
                while j < end:
                    walk(j, prefix + ('' if i == 0 else nm + '/'))
                    j = (self.ents[j][3] if self.ents[j][0] == 1 else j + 1)
            else:
                self.index[(prefix + nm).lower()] = i
        walk(0, '')
        self.dirs = {}

    def entry(self, path):
        p = path.replace('\\', '/').lstrip('/').lower()
        return self.index.get(p, -1)

    def read(self, ent, off, n):
        t, nm, a, b = self.ents[ent]
        self.f.seek(a + off)
        return self.f.read(min(n, max(0, b - off)))


class Thread:
    def __init__(self, ptr, entry, arg, sp, prio):
        self.ptr, self.entry, self.arg, self.sp, self.prio = ptr, entry, arg, sp, prio
        self.state = 'suspended'      # suspended | ready | running | blocked | done
        self.ctx = None
        self.pc = entry
        self.started = False
        self.waitq = None
        self.suspend_count = 1


class OS:
    def __init__(self, emu, log, verbose=False):
        self.emu = emu
        self.log = log
        self.verbose = verbose
        self.threads = {}
        self.current = Thread(MAIN_THREAD, 0, 0, 0, 16)   # the main thread
        self.current.state = 'running'; self.current.started = True
        self.threads[MAIN_THREAD] = self.current
        self.msgq = {}
        self.sleepq = collections.defaultdict(list)
        self.tick = 0
        self.arenalo = 0x80417500
        self.arenahi = 0x81700000
        self.frames = 0
        self.pending_cbs = collections.deque()
        self.retry_pc = None
        self.pending_switch = None
        self.entry_pc = 0
        self.mutexq = collections.defaultdict(list)
        self.waitq = collections.defaultdict(list)
        self.drawsync = 0
        self.in_cb = False
        self.post_cb = 0
        self.sync_pending = None
        self.sync_reads = 0
        self.disc = None
        self.dvdlog = []
        self.fileinfo = {}
        self.vi_waiters = []
        self.events = []        # (name, step) milestones
        self.sw = []            # context switches

    # ---- scheduling ----
    def ready_threads(self):
        return [t for t in self.threads.values() if t.state in ('ready', 'running')]

    def pick(self):
        c = self.ready_threads()
        if not c: return None
        return min(c, key=lambda t: t.prio)

    def switch_to(self, t, resume_lr=True):
        """Switch away from self.current (whose HLE call will return to LR later) to thread t."""
        e = self.emu
        cur = self.current
        if t is cur: return False
        cur.ctx = e.save_ctx(); cur.pc = (self.retry_pc if self.retry_pc else e.lr & ~3)   # resume at the return address of the HLE call (or re-run it)
        self.retry_pc = None
        if cur.state == 'running': cur.state = 'ready'
        self.sw.append((e.steps, cur.ptr, t.ptr))
        self.current = t
        t.state = 'running'
        if not t.started:
            t.started = True
            e.r[1] = (t.sp - 8) & ~7
            for k in range(3, 32):
                if k != 13: e.r[k] = 0
            e.r[3] = t.arg
            e.lr = 0x80000008   # thread exit sentinel (OSExitThread)
            e.stack = []
            e.pc_override = t.entry
        else:
            e.load_ctx(t.ctx)
            e.pc_override = t.pc
        return True

    def vblank(self):
        self.frames += 1
        self.events.append(('vblank', self.emu.steps))
        self.tick += 100000
        for t in self.vi_waiters:
            if t.state == 'vi': t.state = 'ready'
        self.vi_waiters = []
        if self.post_cb and not self.in_cb:
            self.in_cb = True
            try:
                self.emu.call_func(self.post_cb, (self.frames,))
            finally:
                self.in_cb = False

    def block_current(self):
        """Current thread cannot run: pick another (error if none)."""
        t = self.pick()
        if t is None and self.vi_waiters:
            self.vblank()
            t = self.pick()
        if t is self.current and t is not None:
            t.state = 'running'
            return
        if t is None:
            raise Halt('deadlock: all threads blocked at %08X (current %08X)' % (self.emu.lr, self.current.ptr))
        self.switch_to(t)

    def drain(self):
        # run deferred DVD completion callbacks (as the interrupt handler would), never nested
        while self.pending_cbs and not self.in_cb:
            cb, got, fi = self.pending_cbs.popleft()
            self.in_cb = True
            try:
                self.emu.call_func(cb, (got, fi))
            finally:
                self.in_cb = False

    # ---- install ----
    def install(self, emu, stubs):
        self.stubs = stubs
        S = {}

        def reg(name, fn): S[name] = fn
        reg('OSGetTick', self.os_tick); reg('OSGetTime', self.os_time)
        reg('OSReport', self.os_report); reg('DBPrintf', self.os_report)
        reg('OSPanic', self.os_panic)
        reg('OSGetArenaLo', lambda e: self.arenalo); reg('OSGetArenaHi', lambda e: self.arenahi)
        reg('OSSetArenaLo', lambda e: setattr(self, 'arenalo', e.r[3]))
        reg('OSSetArenaHi', lambda e: setattr(self, 'arenahi', e.r[3]))
        reg('OSAllocFromArenaLo', self.alloc_lo)
        reg('OSGetConsoleType', lambda e: 0x10000002)
        reg('OSInitMessageQueue', self.mq_init)
        reg('OSSendMessage', self.mq_send)
        reg('OSReceiveMessage', self.mq_recv)
        reg('OSInitMutex', self.mx_init)
        reg('OSLockMutex', self.mx_lock)
        reg('OSUnlockMutex', self.mx_unlock)
        reg('OSGetCurrentThread', lambda e: self.current.ptr)
        reg('OSCreateThread', self.th_create)
        reg('OSResumeThread', self.th_resume)
        reg('OSSuspendThread', self.th_suspend)
        reg('OSSleepThread', self.th_sleep)
        reg('OSWakeupThread', self.th_wakeup)
        reg('OSInitThreadQueue', lambda e: e.ww(e.r[3], 0) or e.ww(e.r[3] + 4, 0))
        reg('OSDisableInterrupts', lambda e: 0)
        reg('OSEnableInterrupts', lambda e: 0)
        reg('OSRestoreInterrupts', lambda e: 0)
        reg('VIWaitForRetrace', self.vi_wait)
        reg('VISetPostRetraceCallback', self.vi_setpost)
        reg('GXSetDrawSync', self.gx_setsync)
        reg('GXReadDrawSync', self.gx_readsync)
        reg('DVDConvertPathToEntrynum', self.dvd_conv)
        reg('DVDOpen', self.dvd_open)
        reg('DVDClose', lambda e: 1)
        reg('DVDFastOpen', self.dvd_fastopen)
        reg('DVDReadAsyncPrio', self.dvd_read)
        reg('DVDReadPrio', self.dvd_readsync)
        reg('DVDGetCommandBlockStatus', lambda e: e.rw(e.r[3] + 0xc))
        reg('DVDGetDriveStatus', lambda e: 0)
        reg('DVDCheckDisk', lambda e: 1)
        reg('DVDCancel', lambda e: 0)
        reg('DVDCancelAsync', lambda e: 1)
        self.S = S
        for ad, nm in stubs.items():
            nm = EXTRA_NAMES.get(ad, nm)
            emu.hle[ad] = self.make(ad, nm)
        for ad, nm in EXTRA_NAMES.items():
            emu.hle[ad] = self.make(ad, nm)

    def make(self, ad, nm):
        S = self.S

        def f(e):
            self.log.append((e.steps, ad, nm, [e.r[k] for k in range(3, 9)], e.lr))
            if self.verbose:
                print('HLE %-24s %08X args %s from %08X' % (nm, ad, ' '.join('%X' % e.r[k] for k in range(3, 7)), e.lr))
            h = S.get(nm)
            self.entry_pc = ad
            ret = h(e) if h else 0
            self.drain()
            if self.pending_switch is not None and e.pc_override is None:
                if ret is not None: e.r[3] = ret & M32
                t = self.pending_switch; self.pending_switch = None
                self.switch_to(t)
                return None
            self.pending_switch = None
            return ret
        return f

    # ---- OS ----
    def os_tick(self, e):
        self.tick += 200000
        return self.tick

    def os_time(self, e):
        self.tick += 200000
        e.r[3] = 0; e.r[4] = self.tick
        return None

    def os_report(self, e):
        txt = self.fmt(e, e.cstr(e.r[3]), 4)
        sys.stdout.write('[OSReport] ' + txt.rstrip('\n') + '\n')
        return 0

    def os_panic(self, e):
        txt = self.fmt(e, e.cstr(e.r[5]), 6)
        raise Halt('OSPanic(file=%r line=%d) msg=%r  raw r3-r6=%s' % (e.cstr(e.r[3]), e.r[4], txt, ' '.join('%X:%r' % (e.r[k], e.cstr(e.r[k], 60) if e.r[k] > 0x80000000 else '') for k in range(3, 7))))

    def fmt(self, e, f, first):
        out = []; ai = [first]; fi = [1]

        def nxt():
            v = e.r[ai[0]] if ai[0] <= 10 else 0
            ai[0] += 1
            return v
        i = 0
        while i < len(f):
            c = f[i]
            if c != '%': out.append(c); i += 1; continue
            m = re.match(r'%([-+ 0#]*)(\d*)(?:\.(\d+))?(l|h|ll)?([diuxXscpfg%])', f[i:])
            if not m: out.append(c); i += 1; continue
            fl, w, pr, ln, cv = m.groups()
            i += len(m.group(0))
            if cv == '%': out.append('%'); continue
            if cv in 'di': a = '%' + fl + w + 'd'; out.append(a % s32(nxt()))
            elif cv in 'uxX': out.append(('%' + fl + w + cv) % nxt())
            elif cv == 's': out.append(('%' + fl + w + 's') % e.cstr(nxt()))
            elif cv == 'c': out.append(chr(nxt() & 0xff))
            elif cv == 'p': out.append('%08X' % nxt())
            else:
                v = e.f[fi[0]] if fi[0] <= 8 else 0.0; fi[0] += 1
                out.append(('%' + fl + w + ('.' + pr if pr else '') + cv) % v)
        return ''.join(out)

    def alloc_lo(self, e):
        sz = (e.r[3] + 31) & ~31
        a = (self.arenalo + 31) & ~31
        self.arenalo = a + sz
        return a

    # ---- blocking with retry ----
    def wait_on(self, key):
        """Block the current thread on `key`; when woken it re-executes the HLE call from its start."""
        self.waitq[key].append(self.current)
        self.current.state = 'blocked'
        self.retry_pc = self.entry_pc
        self.block_current()

    def wake_all(self, key):
        woke = self.waitq.pop(key, [])
        for t in woke: t.state = 'ready'
        if woke:
            b = min(woke, key=lambda t: t.prio)
            if b.prio < self.current.prio and self.current.state == 'running':
                self.retry_pc = None
                self.preempt_to(b)
        return woke

    def preempt_to(self, t):
        """A higher-priority thread became ready inside an HLE call that returns normally."""
        self.pending_switch = t

    # ---- mutexes (OSMutex: queue +0, owner +8, count +0xc) ----
    def mx_init(self, e):
        m = e.r[3]
        e.ww(m, 0); e.ww(m + 4, 0); e.ww(m + 8, 0); e.ww(m + 0xc, 0)

    def mx_lock(self, e):
        m = e.r[3]
        owner = e.rw(m + 8)
        if owner == 0:
            e.ww(m + 8, self.current.ptr); e.ww(m + 0xc, 1)
        elif owner == self.current.ptr:
            e.ww(m + 0xc, e.rw(m + 0xc) + 1)
        else:
            self.wait_on(('mx', m))

    def mx_unlock(self, e):
        m = e.r[3]
        if e.rw(m + 8) != self.current.ptr: return
        c = e.rw(m + 0xc) - 1
        e.ww(m + 0xc, c)
        if c == 0:
            e.ww(m + 8, 0)
            self.wake_all(('mx', m))

    # ---- message queues ----
    def mq_init(self, e):
        q, buf, n = e.r[3], e.r[4], e.r[5]
        for k in range(0, 8): e.ww(q + 4 * k, 0)
        e.ww(q + 0x10, buf); e.ww(q + 0x14, n); e.ww(q + 0x18, 0); e.ww(q + 0x1c, 0)

    def mq_send(self, e):
        q, msg, fl = e.r[3], e.r[4], e.r[5]
        n, used, first = e.rw(q + 0x14), e.rw(q + 0x1c), e.rw(q + 0x18)
        if used >= n:
            if not (fl & 1): return 0
            self.wait_on(('mqs', q)); return None
        e.ww(e.rw(q + 0x10) + 4 * ((first + used) % n), msg)
        e.ww(q + 0x1c, used + 1)
        self.wake_all(('mqr', q))
        return 1

    def mq_recv(self, e):
        q, pmsg, fl = e.r[3], e.r[4], e.r[5]
        n, used, first = e.rw(q + 0x14), e.rw(q + 0x1c), e.rw(q + 0x18)
        if used == 0:
            if not (fl & 1): return 0
            self.wait_on(('mqr', q)); return None
        if pmsg: e.ww(pmsg, e.rw(e.rw(q + 0x10) + 4 * first))
        e.ww(q + 0x18, (first + 1) % n)
        e.ww(q + 0x1c, used - 1)
        self.wake_all(('mqs', q))
        return 1

    # ---- threads ----
    def th_create(self, e):
        t, fn, arg, stk, size, prio = e.r[3], e.r[4], e.r[5], e.r[6], e.r[7], s32(e.r[8])
        th = Thread(t, fn, arg, stk, prio)
        self.threads[t] = th
        e.ww(t + 0x2cc, prio)   # OSThread.priority (approximate)
        return 1

    def th_resume(self, e):
        t = self.threads.get(e.r[3])
        if t is None: return 0
        t.suspend_count = max(0, t.suspend_count - 1)
        if t.suspend_count == 0 and t.state == 'suspended':
            t.state = 'ready'
            if t.prio < self.current.prio:
                self.preempt_to(t)
        return 0

    def th_suspend(self, e):
        t = self.threads.get(e.r[3])
        if t is None: return 0
        t.suspend_count += 1
        t.state = 'suspended'
        if t is self.current:
            self.block_current()
        return 0

    def th_sleep(self, e):
        q = e.r[3]
        self.sleepq[q].append(self.current)
        self.current.state = 'blocked'
        self.block_current()
        return 0

    def th_wakeup(self, e):
        q = e.r[3]
        woke = self.sleepq.pop(q, [])
        for t in woke: t.state = 'ready'
        if woke:
            b = min(woke, key=lambda t: t.prio)
            if b.prio < self.current.prio: self.preempt_to(b)
        return 0

    def vi_setpost(self, e):
        old = self.post_cb
        self.post_cb = e.r[3]
        return old

    # ---- GX (token only) ----
    def gx_setsync(self, e):
        if self.sync_pending is not None: self.drawsync = self.sync_pending
        self.sync_pending = e.r[3] & 0xffff
        self.sync_reads = 0

    def gx_readsync(self, e):
        # the GPU lags the CPU: the first read still sees the old token, later reads see the new one
        if self.sync_pending is not None:
            self.sync_reads += 1
            if self.sync_reads > 2:
                self.drawsync = self.sync_pending; self.sync_pending = None
        return self.drawsync

    # ---- DVD ----
    def dvd_conv(self, e):
        p = e.cstr(e.r[3])
        r = self.disc.entry(p) if self.disc else -1
        self.dvdlog.append(('conv', p, r))
        return r

    def dvd_open(self, e):
        p = e.cstr(e.r[3]); fi = e.r[4]
        ent = self.disc.entry(p) if self.disc else -1
        self.dvdlog.append(('open', p, ent))
        if ent < 0: return 0
        t, nm, a, b = self.disc.ents[ent]
        e.ww(fi + 0x0c, 0)          # command block state: END
        e.ww(fi + 0x30, a); e.ww(fi + 0x34, b); e.ww(fi + 0x38, 0)
        self.fileinfo[fi] = ent
        return 1

    def dvd_fastopen(self, e):
        ent, fi = e.r[3], e.r[4]
        self.dvdlog.append(('fastopen', self.disc.ents[ent][1] if self.disc and 0 <= ent < len(self.disc.ents) else '?', ent))
        if not self.disc or not (0 <= ent < len(self.disc.ents)) or self.disc.ents[ent][0] != 0: return 0
        t, nm, a, b = self.disc.ents[ent]
        e.ww(fi + 0x0c, 0); e.ww(fi + 0x30, a); e.ww(fi + 0x34, b); e.ww(fi + 0x38, 0)
        self.fileinfo[fi] = ent
        return 1

    def _read(self, e, fi, buf, n, off):
        ent = self.fileinfo.get(fi)
        if ent is None:
            # fileinfo opened through DVDFastOpen etc.: find by startAddr
            sa = e.rw(fi + 0x30)
            for k, (t, nm, a, b) in enumerate(self.disc.ents):
                if t == 0 and a == sa: ent = k; break
        data = self.disc.read(ent, off, n)
        e.write_bytes(buf, data)
        self.dvdlog.append(('read', self.disc.ents[ent][1], off, n))
        e.ww(fi + 0x0c, 0)
        return len(data)

    def dvd_read(self, e):
        fi, buf, n, off, cb = e.r[3], e.r[4], e.r[5], s32(e.r[6]), e.r[7]
        got = self._read(e, fi, buf, n, off)
        if cb:
            self.pending_cbs.append((cb, got, fi))
        return 1

    def dvd_readsync(self, e):
        fi, buf, n, off = e.r[3], e.r[4], e.r[5], s32(e.r[6])
        return self._read(e, fi, buf, n, off)

    # ---- video ----
    def vi_wait(self, e):
        cur = self.current
        cur.state = 'vi'
        self.vi_waiters.append(cur)
        others = [t for t in self.threads.values() if t.state == 'ready']
        if others:
            self.block_current()
        else:
            self.vblank()
            cur.state = 'running'
        return 0
