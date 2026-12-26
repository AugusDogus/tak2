#include "os_hle.h"
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <ctime>
std::function<void(int, const std::string&)> g_on_open;   // file opened (frame, name): schedule anchors (main_aurora TAK2_ANCHOR)

// Names the symbol table leaves as fn_XXXXXXXX but whose behaviour is known (same list as tools/port/hle.py EXTRA_NAMES).
static const std::map<u32, const char*> kExtraNames = {
    {0x8019AA28, "OSInitMessageQueue"}, {0x8019CB9C, "OSCreateThread"}, {0x8019E38C, "DVDFastOpen"}, {0x8019AA88, "OSSendMessage"},
    {0x8019AB50, "OSReceiveMessage"}, {0x8019DD28, "OSInitMutex"}, {0x8019DD60, "OSLockMutex"}, {0x8019DE3C, "OSUnlockMutex"},
    {0x8019C594, "OSGetCurrentThread"}, {0x801A2AF0, "VISetPostRetraceCallback"}, {0x801A3790, "VIConfigure"},
    {0x80320474, "GXSetDrawSync"}, {0x80320528, "GXReadDrawSync"}, {0x8019BFBC, "OSGetSoundMode"}, {0x8019C03C, "OSSetSoundMode"}, {0x8019DA70, "OSTicksToCalendarTime"}, {0x801A8FE4, "PADControlAllMotors"},
    {0x8030E528, "ARGetBaseAddress"}, {0x8030E530, "ARGetSize"}, {0x80315C0C, "DSPSendMailToDSP"},
    // DVD audio stream (the music) and the AI stream controls; 0x801A9B48 is AIResetStreamSampleCount (it used to be mapped to AIStopDMA, which silenced all audio whenever a track started)
    {0x801A44E8, "VISetBlack"}, {0x8019E800, "DVDPrepareStreamAsync"}, {0x801A07CC, "DVDCancelStreamAsync"}, {0x801A0888, "DVDStopStreamAtEndAsync"}, {0x801A0944, "DVDGetStreamErrorStatusAsync"},
    {0x801A9B48, "AIResetStreamSampleCount"}, {0x801A9B38, "AIGetStreamSampleCount"}, {0x801A9B60, "AISetStreamPlayState"}, {0x801A9E20, "AISetStreamVolLeft"}, {0x801A9E4C, "AISetStreamVolRight"},
};

enum { K_MX = 1, K_MQS = 2, K_MQR = 3 };

OsHle::Thread* OsHle::find_thread(u32 ptr) {
    for (auto& t : threads_) if (t->ptr == ptr) return t.get();
    return nullptr;
}
std::vector<OsHle::Thread*> OsHle::ready_threads() {
    std::vector<Thread*> v;
    for (auto& t : threads_) if (t->state == READY || t->state == RUNNING) v.push_back(t.get());
    return v;
}
OsHle::Thread* OsHle::pick() {
    Thread* best = nullptr;
    for (Thread* t : ready_threads()) if (!best || t->prio < best->prio) best = t;
    return best;
}

void OsHle::park(Thread* me) {
    std::unique_lock<std::mutex> lk(m_);
    me->cv.wait(lk, [&] { return me->go || shutting_; });
    if (shutting_ && !me->go) throw ThreadExit{};
    me->go = false;
}

void OsHle::thread_main(Thread* t) {
    try {
        park(t);
        Cpu& e = cpu_;
        if (t->resume) { t->resume = false; e.load(t->ctx); e.pc = t->pc; e.switch_pending = false; }
        else {
            e.r[1] = (t->sp - 8) & ~7u;
            for (int k = 3; k < 32; k++) if (k != 13) e.r[k] = 0;
            e.r[3] = t->arg; e.lr = 0x80000008u; e.pc = t->entry;
        }
        e.run(run_limit_);
        // run() returned: step limit or stop request. Remember where, then hand the baton back to the main thread.
        has_stopped_ctx = true; stopped_ctx = e.save(); stopped_pc = e.pc;
    } catch (ThreadExit&) {
        return;                      // guest thread finished (or shutdown): the baton was already passed on
    } catch (Halt& h) {
        fatal = h.what();
    }
    std::lock_guard<std::mutex> lk(m_);
    finished_ = true;
    Thread* mt = threads_[0].get();
    mt->go = true; mt->cv.notify_one();
}

bool OsHle::switch_to(Thread* t) {
    if (g_verify_in_call) throw VerifyBlocked();   // a verification run may not switch threads (os_hle.h)
    Cpu& e = cpu_;
    Thread* me = cur_;
    if (t == me) return false;
    me->ctx = e.save(); me->has_ctx = true;
    me->pc = retry_set_ ? retry_pc_ : (e.lr & ~3u);
    retry_set_ = false;
    if (me->state == RUNNING) me->state = READY;
    cur_ = t;
    t->state = RUNNING;
    bool me_done = me->state == DONE;
    {
        std::lock_guard<std::mutex> lk(m_);
        if (!t->started) { t->started = true; t->host = std::thread(&OsHle::thread_main, this, t); }
        t->go = true; t->cv.notify_one();
    }
    if (me_done) throw ThreadExit{};
    park(me);
    if (!fatal.empty() || finished_) {
        // the run ended on another thread: let this one unwind through its own run loop (step limit/stop flag are already set)
        cpu_.stop_flag = true;
    }
    if (!fatal.empty()) throw Halt(fatal);
    e.load(me->ctx);
    e.switch_pending = true; e.switch_pc = me->pc;
    return true;
}

void OsHle::fire_alarms() {
    for (auto it = alarms_.begin(); it != alarms_.end();) {
        if (it->second.fire > tick_) { ++it; continue; }
        u32 al = it->first, h = it->second.handler;
        if (it->second.period) it->second.fire += it->second.period; else it = alarms_.erase(it);
        if (h && !in_cb_) { in_cb_ = true; cpu_.call_func(h, {al, 0}); in_cb_ = false; }
        it = alarms_.upper_bound(al);   // the handler may have set or cancelled alarms
    }
}

void OsHle::vblank() {
    frames_++; frame_steps_ = cpu_.steps;
    if (opt.fast_clock) tick_ += 100000; else if (tick_ < (u64)frames_ * kTicksPerFrame + tick_off_) tick_ = (u64)frames_ * kTicksPerFrame + tick_off_;
    if (on_retrace && !on_retrace(frames_)) cpu_.stop_flag = true;
    if (opt.alarms) fire_alarms();
    if (opt.ax) audio_pump(false);
    if (opt.dvd_delay) drain(true);
    for (Thread* t : vi_waiters_) if (t->state == VI) t->state = READY;
    vi_waiters_.clear();
    if (post_cb_ && !in_cb_) {
        in_cb_ = true;
        cpu_.call_func(post_cb_, {(u32)frames_});
        in_cb_ = false;
    }
    if (snapshot_req_ && snapshot_cb) {
        bool safe = true; for (auto& t : threads_) if (t->ov_depth > 0) safe = false;
        if (safe) { snapshot_req_ = false; snapshot_cb(); }
        else { static int deferred = 0; if (deferred++ % 60 == 0) fprintf(stderr, "[state] snapshot deferred: a host-native override is on a thread's stack (run with --no-overrides to save at an exact frame)\n"); }
    }
}

// 59.94 Hz retrace = 16.683 ms = 3.337 AX frames (5 ms, 160 samples at 32 kHz). Each tick: "play" the buffer the last AIInitDMA set up, then run the game's AI callback
// (which runs the AX frame and sets up the next buffer).
bool OsHle::run_dsp_cbs() {
    bool any = false;
    for (auto it = pending_cbs_.begin(); it != pending_cbs_.end();) {
        if (it->dsp) { PendingCb p = *it; it = pending_cbs_.erase(it); bool sv = in_cb_; in_cb_ = true; cpu_.call_func(p.cb, {p.got, p.fi}); in_cb_ = sv; any = true; } else ++it;
    }
    return any;
}

void OsHle::audio_tick() {
    ai_acc_ += 16.6833 / 5.0;
    while (ai_acc_ >= 1.0) {
        ai_acc_ -= 1.0;
        if (!ai_running_) continue;
        audio_one_tick();
    }
}

// wall-clock schedule (opt.audio_wall): one tick per 5 ms of real time since the AI DMA started, delivered at retraces and at poll points inside long
// frames. Ticks that pile up while no poll point runs (a long HLE call) are delivered in a burst of at most 40 (200 ms, what the ring absorbs); the rest are dropped.
void OsHle::audio_pump(bool from_poll) {
    if (!opt.audio_wall) { if (!from_poll) audio_tick(); return; }
    if (!ai_running_) { ai_t0_set_ = false; return; }
    auto now = std::chrono::steady_clock::now();
    if (!ai_t0_set_) { ai_t0_set_ = true; ai_t0_ = now; ai_done_ = 0; }
    u64 target = (u64)(std::chrono::duration<double>(now - ai_t0_).count() * 200.0);
    if (target <= ai_done_) return;
    u64 n = target - ai_done_;
    if (n > 8 && getenv("TAK2_GATELOG")) fprintf(stderr, "[audio] tick gap %llu ms at f%d pc %08X in_cb %d ints %d from_poll %d\n", (unsigned long long)n * 5, frames_, cpu_.pc, (int)in_cb_, (int)ints_, (int)from_poll);   // where the mix could not run (host code, callbacks, critical sections)
    if (n > 40) { audio_dropped_ticks += n - 40; ai_done_ = target - 40; n = 40; }
    for (; n > 0; n--) { ai_done_++; if (from_poll) audio_poll_ticks++; audio_one_tick(); }
}

void OsHle::audio_one_tick() {
    {
        if (ai_len_ >= 4 && mem_.is_ram(ai_addr_)) {
            u32 n = std::min<u32>(ai_len_ / 4, 1024);
            std::vector<s16> buf(n * 2);
            int pk = 0;
            for (u32 i = 0; i < n * 2; i++) buf[i] = (s16)mem_.rd16(ai_addr_ + 2 * i);
            dtk_.mix(buf.data(), n);   // the DVD audio stream (music) is mixed with the AX output by the AI hardware
            for (u32 i = 0; i < n * 2; i++) pk = std::max(pk, std::abs((int)buf[i]));
            audio_ticks++; if (pk > 64) audio_loud++; audio_peak = std::max(audio_peak, pk);
            if (axdsp_) audio_maxvoices = std::max(audio_maxvoices, axdsp_->last_voices);
            if (audio_out) audio_out(buf.data(), n);
        }
        u32 cb = mem_.rd32(0x80405EB4u);   // AIRegisterDMACallback's slot
        if (cb && !in_cb_) { in_cb_ = true; cpu_.call_func(cb, {}); in_cb_ = false; }
        for (int k = 0; k < 6 && run_dsp_cbs(); k++) {}   // the DSP finishes inside the tick: its resume callback (and the next command-list mail it triggers) must not wait for unrelated HLE traffic
    }
}

void OsHle::block_current() {
    Thread* t = pick();
    if (!t && !vi_waiters_.empty()) { vblank(); t = pick(); }
    if (t && t == cur_) { t->state = RUNNING; return; }
    if (!t) {
        char b[96]; snprintf(b, sizeof b, "deadlock: all threads blocked at %08X (current %08X)", cpu_.lr, cur_->ptr); throw Halt(b);
    }
    switch_to(t);
}

void OsHle::drain(bool force) {
    while (!pending_cbs_.empty() && !in_cb_ && (force || pending_cbs_.front().due <= hle_n_)) {
        PendingCb p = pending_cbs_.front(); pending_cbs_.pop_front();
        in_cb_ = true;
        cpu_.call_func(p.cb, {p.got, p.fi});
        in_cb_ = false;
    }
}

void OsHle::wait_on(int kind, u32 key) {
    waitq_[{kind, key}].push_back(cur_);
    cur_->state = BLOCKED;
    retry_set_ = true; retry_pc_ = entry_pc_;
    block_current();
}

void OsHle::wake_all(int kind, u32 key) {
    auto it = waitq_.find({kind, key});
    if (it == waitq_.end()) return;
    std::vector<Thread*> woke = std::move(it->second);
    waitq_.erase(it);
    Thread* b = nullptr;
    for (Thread* t : woke) { t->state = READY; if (!b || t->prio < b->prio) b = t; }
    if (b && b->prio < cur_->prio && cur_->state == RUNNING) { retry_set_ = false; pending_switch_ = b; }
}

void OsHle::report(const std::string& f, int first) {
    std::string out; int ai = first, fi = 1;
    auto nxt = [&]() { u32 v = ai <= 10 ? cpu_.r[ai] : 0; ai++; return v; };
    for (size_t i = 0; i < f.size();) {
        if (f[i] != '%') { out += f[i++]; continue; }
        size_t j = i + 1;
        while (j < f.size() && strchr("-+ 0#", f[j])) j++;
        while (j < f.size() && isdigit((unsigned char)f[j])) j++;
        if (j < f.size() && f[j] == '.') { j++; while (j < f.size() && isdigit((unsigned char)f[j])) j++; }
        while (j < f.size() && (f[j] == 'l' || f[j] == 'h')) j++;
        if (j >= f.size()) { out += f[i++]; continue; }
        std::string spec = f.substr(i, j - i); char cv = f[j]; i = j + 1;
        char buf[512];
        std::string sp2; for (char c : spec) if (c != 'l' && c != 'h') sp2 += c;
        if (cv == '%') out += '%';
        else if (cv == 'd' || cv == 'i') { snprintf(buf, sizeof buf, (sp2 + "d").c_str(), (int)nxt()); out += buf; }
        else if (cv == 'u' || cv == 'x' || cv == 'X') { snprintf(buf, sizeof buf, (sp2 + cv).c_str(), nxt()); out += buf; }
        else if (cv == 's') { snprintf(buf, sizeof buf, (sp2 + "s").c_str(), mem_.cstr(nxt()).c_str()); out += buf; }
        else if (cv == 'c') out += (char)(nxt() & 0xff);
        else if (cv == 'p') { snprintf(buf, sizeof buf, "%08X", nxt()); out += buf; }
        else { double v = fi <= 8 ? cpu_.f[fi] : 0.0; fi++; snprintf(buf, sizeof buf, (sp2 + cv).c_str(), v); out += buf; }
    }
    while (!out.empty() && out.back() == '\n') out.pop_back();
    console += out + "\n";
}

s32 OsHle::do_read(u32 fi, u32 buf, u32 n, s32 off) {
    int ent = -1;
    auto it = fileinfo_.find(fi);
    if (it != fileinfo_.end()) ent = it->second;
    else {
        u32 sa = mem_.rd32(fi + 0x30);
        for (size_t k = 0; k < disc_->ents().size(); k++) if (!disc_->ents()[k].dir && disc_->ents()[k].a == sa) { ent = (int)k; break; }
    }
    if (ent < 0) return 0;
    auto data = disc_->read(ent, (u32)off, n);
    // the game would wait forever for data that never comes
    if (const u32 size = disc_->ents()[ent].b, want = (u32)off >= size ? 0 : std::min(n, size - (u32)off); data.size() != want)
        throw Halt("the disc image cannot be read (file " + disc_->ents()[ent].name + ", " + std::to_string(want) + " bytes from " + std::to_string(off) + "); it was changed, or its drive is gone");
    if (!data.empty()) mem_.write_bytes(buf, data.data(), data.size());
    { DvdLog e{"read", disc_->ents()[ent].name, off, n}; if (getenv("TAK2_DVDLIVE")) fprintf(stderr, "[dvd] f%d %s %s %x %x\n", frames_, e.kind.c_str(), e.name.c_str(), (unsigned)e.a, (unsigned)e.b); dvdlog_.push_back(e); }
    mem_.wr32(fi + 0x0c, 0);
    return (s32)data.size();
}

void OsHle::install(const std::map<u32, std::string>& stubs) {
    Cpu& e0 = cpu_;
    cpu_.poll = [this] { if (quit_request.load(std::memory_order_relaxed)) { cpu_.stop_flag = true; return; }
        if (opt.dvd_delay && !pending_cbs_.empty() && !in_cb_) drain(true);
        if (opt.ax && opt.audio_wall && ints_ && !in_cb_ && !pumping_) { pumping_ = true; audio_pump(true); pumping_ = false; } };   // the AI DMA interrupt inside a long frame (level loads): the mix keeps flowing
    threads_.clear();
    auto mt = std::make_unique<Thread>();
    mt->ptr = kMainThread; mt->entry = 0; mt->arg = 0; mt->sp = 0; mt->prio = 16; mt->state = RUNNING; mt->started = true;   // runs on the caller's host thread
    cur_ = mt.get();
    threads_.push_back(std::move(mt));

    auto R = [](u32 v) { return HleRet{true, v}; };
    const HleRet NONE{false, 0};
    auto& S = S_;
    S["OSGetTick"] = [this, R](Cpu&) { return R((u32)now()); };
    S["OSGetTime"] = [this, NONE](Cpu& e) { u64 t = now(); e.r[3] = (u32)(t >> 32); e.r[4] = (u32)t; return NONE; };
    // (ticks r3:r4, calendar r5): the game only asks for the date of a save, with the time of now. Its own clock starts at 0, which is the 1st of January 2000 there
    S["OSTicksToCalendarTime"] = [this, NONE](Cpu& e) {
        const auto t = std::chrono::system_clock::now(); const time_t s = std::chrono::system_clock::to_time_t(t); struct tm c {}; if (const tm* l = localtime(&s)) c = *l;
        const int us = (int)(std::chrono::duration_cast<std::chrono::microseconds>(t.time_since_epoch()).count() % 1000000);
        const int f[10] = {c.tm_sec, c.tm_min, c.tm_hour, c.tm_mday, c.tm_mon, c.tm_year + 1900, c.tm_wday, c.tm_yday, us / 1000, us % 1000};
        for (int k = 0; k < 10; k++) mem_.wr32(e.r[5] + 4 * k, (u32)f[k]);
        return NONE; };
    S["OSReport"] = [this, R](Cpu& e) { report(mem_.cstr(e.r[3]), 4); return R(0); };
    S["DBPrintf"] = S["OSReport"];
    S["OSPanic"] = [this](Cpu& e) -> HleRet {
        report(mem_.cstr(e.r[5]), 6);
        throw Halt("OSPanic(file='" + mem_.cstr(e.r[3]) + "' line=" + std::to_string(e.r[4]) + ") " + console);
    };
    S["OSGetArenaLo"] = [this, R](Cpu&) { return R(arenalo_); };
    S["OSGetArenaHi"] = [this, R](Cpu&) { return R(arenahi_); };
    S["OSSetArenaLo"] = [this, NONE](Cpu& e) { arenalo_ = e.r[3]; return NONE; };
    S["OSSetArenaHi"] = [this, NONE](Cpu& e) { arenahi_ = e.r[3]; return NONE; };
    S["OSAllocFromArenaLo"] = [this, R](Cpu& e) { u32 sz = (e.r[3] + 31) & ~31u; u32 a = (arenalo_ + 31) & ~31u; arenalo_ = a + sz; return R(a); };
    S["OSGetSoundMode"] = [this, R](Cpu&) { return R(stereo ? 1 : 0); };
    S["OSSetSoundMode"] = [this, NONE](Cpu& e) { const bool s = e.r[3] != 0; if (s != stereo) { stereo = s; if (on_sound_mode) on_sound_mode(s); } return NONE; };
    S["OSGetConsoleType"] = [R](Cpu&) { return R(0x10000002u); };
    S["OSInitMessageQueue"] = [this, NONE](Cpu& e) {
        u32 q = e.r[3];
        for (int k = 0; k < 8; k++) mem_.wr32(q + 4 * k, 0);
        mem_.wr32(q + 0x10, e.r[4]); mem_.wr32(q + 0x14, e.r[5]); mem_.wr32(q + 0x18, 0); mem_.wr32(q + 0x1c, 0);
        return NONE;
    };
    S["OSSendMessage"] = [this, R, NONE](Cpu& e) -> HleRet {
        u32 q = e.r[3], msg = e.r[4], fl = e.r[5];
        u32 n = mem_.rd32(q + 0x14), used = mem_.rd32(q + 0x1c), first = mem_.rd32(q + 0x18);
        if (used >= n) {
            if (!(fl & 1)) return R(0);
            wait_on(K_MQS, q); return NONE;
        }
        mem_.wr32(mem_.rd32(q + 0x10) + 4 * ((first + used) % n), msg);
        mem_.wr32(q + 0x1c, used + 1);
        wake_all(K_MQR, q);
        return R(1);
    };
    S["OSReceiveMessage"] = [this, R, NONE](Cpu& e) -> HleRet {
        u32 q = e.r[3], pmsg = e.r[4], fl = e.r[5];
        u32 n = mem_.rd32(q + 0x14), used = mem_.rd32(q + 0x1c), first = mem_.rd32(q + 0x18);
        if (used == 0) {
            if (!(fl & 1)) return R(0);
            wait_on(K_MQR, q); return NONE;
        }
        if (pmsg) mem_.wr32(pmsg, mem_.rd32(mem_.rd32(q + 0x10) + 4 * first));
        mem_.wr32(q + 0x18, (first + 1) % n);
        mem_.wr32(q + 0x1c, used - 1);
        wake_all(K_MQS, q);
        return R(1);
    };
    S["OSInitMutex"] = [this, NONE](Cpu& e) { u32 m = e.r[3]; mem_.wr32(m, 0); mem_.wr32(m + 4, 0); mem_.wr32(m + 8, 0); mem_.wr32(m + 0xc, 0); return NONE; };
    S["OSLockMutex"] = [this, NONE](Cpu& e) {
        u32 m = e.r[3]; u32 owner = mem_.rd32(m + 8);
        if (owner == 0) { mem_.wr32(m + 8, cur_->ptr); mem_.wr32(m + 0xc, 1); }
        else if (owner == cur_->ptr) mem_.wr32(m + 0xc, mem_.rd32(m + 0xc) + 1);
        else wait_on(K_MX, m);
        return NONE;
    };
    S["OSUnlockMutex"] = [this, NONE](Cpu& e) {
        u32 m = e.r[3];
        if (mem_.rd32(m + 8) != cur_->ptr) return NONE;
        u32 c = mem_.rd32(m + 0xc) - 1;
        mem_.wr32(m + 0xc, c);
        if (c == 0) { mem_.wr32(m + 8, 0); wake_all(K_MX, m); }
        return NONE;
    };
    S["OSGetCurrentThread"] = [this, R](Cpu&) { return R(cur_->ptr); };
    S["OSCreateThread"] = [this, R](Cpu& e) {
        auto th = std::make_unique<Thread>();
        th->ptr = e.r[3]; th->entry = e.r[4]; th->arg = e.r[5]; th->sp = e.r[6]; th->prio = (s32)e.r[8]; th->pc = th->entry;
        u32 ptr = th->ptr;
        // Python dict semantics: re-creating an existing thread replaces it in place
        bool done = false;
        for (auto& t : threads_) if (t->ptr == ptr) { if (t->state == DONE) { t->ptr = 0; break; } if (!t->started) { t = std::move(th); } done = true; break; }
        if (!done) threads_.push_back(std::move(th));
        mem_.wr32(ptr + 0x2cc, e.r[8]);
        return R(1);
    };
    S["OSResumeThread"] = [this, R](Cpu& e) {
        Thread* t = find_thread(e.r[3]);
        if (!t) return R(0);
        t->suspend_count = std::max(0, t->suspend_count - 1);
        if (t->suspend_count == 0 && t->state == SUSPENDED) {
            t->state = READY;
            if (t->prio < cur_->prio) pending_switch_ = t;
        }
        return R(0);
    };
    S["OSSuspendThread"] = [this, R](Cpu& e) {
        Thread* t = find_thread(e.r[3]);
        if (!t) return R(0);
        t->suspend_count++; t->state = SUSPENDED;
        if (t == cur_) block_current();
        return R(0);
    };
    S["OSCancelThread"] = [this, R](Cpu& e) {   // the game ends its disc error thread so, whose stack the loading screen's thread then uses
        Thread* t = find_thread(e.r[3]);
        if (!t || t->state == DONE) return R(0);
        if (t == cur_) { thread_exit(); return R(0); }
        auto drop = [t](std::vector<Thread*>& v) { v.erase(std::remove(v.begin(), v.end(), t), v.end()); };
        drop(vi_waiters_); for (auto& kv : waitq_) drop(kv.second); for (auto& kv : sleepq_) drop(kv.second);
        t->state = DONE;
        return R(0);
    };
    S["OSSleepThread"] = [this, R](Cpu& e) {
        sleepq_[e.r[3]].push_back(cur_); cur_->state = BLOCKED; block_current(); return R(0);
    };
    S["OSWakeupThread"] = [this, R](Cpu& e) {
        auto it = sleepq_.find(e.r[3]);
        if (it != sleepq_.end()) {
            std::vector<Thread*> woke = std::move(it->second); sleepq_.erase(it);
            Thread* b = nullptr;
            for (Thread* t : woke) { t->state = READY; if (!b || t->prio < b->prio) b = t; }
            if (b && b->prio < cur_->prio) pending_switch_ = b;
        }
        return R(0);
    };
    S["OSInitThreadQueue"] = [this, R](Cpu& e) { mem_.wr32(e.r[3], 0); mem_.wr32(e.r[3] + 4, 0); return R(0); };
    S["OSDisableInterrupts"] = [this, R](Cpu&) { bool p = ints_; ints_ = false; return R(p ? 1 : 0); };   // tracked so that wall-clock audio ticks are not injected inside a guest critical section
    S["OSEnableInterrupts"] = [this, R](Cpu&) { bool p = ints_; ints_ = true; return R(p ? 1 : 0); };
    S["OSRestoreInterrupts"] = [this, R](Cpu& e) { bool p = ints_; ints_ = e.r[3] != 0; return R(p ? 1 : 0); };
    S["VIWaitForRetrace"] = [this, R](Cpu&) { ints_ = true;   // a thread that waits for the retrace has interrupts on
        Thread* cur = cur_;
        cur->state = VI; vi_waiters_.push_back(cur);
        bool others = false;
        for (auto& t : threads_) if (t->state == READY) { others = true; break; }
        if (others) block_current();
        else { vb_direct_ = true; vblank(); vb_direct_ = false; cur->state = RUNNING; }
        return R(0);
    };
    S["VISetPostRetraceCallback"] = [this, R](Cpu& e) { u32 old = post_cb_; post_cb_ = e.r[3]; return R(old); };
    S["OSResetSystem"] = [this, R](Cpu& e) {   // (restart or hot reset, code, force the console's menu)
        reset_request = e.r[5] ? Reset::ConsoleMenu : Reset::Restart; e.stop_flag = true; return R(0); };
    S["GXSetDrawSync"] = [this, R](Cpu& e) {
        if (sync_pending_) drawsync_ = sync_pending_val_;
        sync_pending_ = true; sync_pending_val_ = e.r[3] & 0xffff; sync_reads_ = 0;
        return R(0);
    };
    S["GXReadDrawSync"] = [this, R](Cpu&) {
        if (on_draw_sync) on_draw_sync();
        if (sync_pending_) { sync_reads_++; if (sync_reads_ > 2) { drawsync_ = sync_pending_val_; sync_pending_ = false; } }
        return R((u32)drawsync_);
    };
    // ---- ARAM: the game's VM heap pages through ARStartDMA (type 0 = MEM1 -> ARAM, 1 = ARAM -> MEM1); completion is polled, always done ----
    S["ARStartDMA"] = [this, R](Cpu& e) {
        if (!opt.aram) return R(0);
        if (aram_.empty()) aram_.assign(16u << 20, 0);
        u32 type = e.r[3], mm = e.r[4], ar = e.r[5], len = e.r[6];
        if ((u64)ar + len > aram_.size()) throw Halt("ARStartDMA out of range");
        if (type == 0) mem_.read_bytes(mm, aram_.data() + ar, len); else mem_.write_bytes(mm, aram_.data() + ar, len);
        if (getenv("TAK2_DVDDBG")) fprintf(stderr, "[ar] StartDMA type %u mm %08X ar %08X len %X cb %08X step %llu ax %llu f%d\n", e.r[3], e.r[4], e.r[5], e.r[6], mem_.rd32(0x80406130u), (unsigned long long)e.steps, (unsigned long long)audio_ticks, frames_);
        if (opt.ax) { u32 cb = mem_.rd32(0x80406130u); if (cb) pending_cbs_.push_back({cb, 0, 0, hle_n_ + 4}); }   // the DMA-complete interrupt (ARRegisterDMACallback's handler, which the ARQ queue lives on)
        return R(0);
    };
    // the game sizes its ARAM allocator from these (0x80261650); the reference stubs return 0, which empties its eviction lists
    S["ARGetBaseAddress"] = [this, R](Cpu&) { return R(opt.aram ? 0x4000 : 0); };
    S["ARGetSize"] = [this, R](Cpu&) { return R(opt.aram ? 0x1000000 : 0); };
    // DSP library (native AX runs on top of it): a task is "booted" at once; its init callback (+0x28) is what __AXOutInitDSP spins on
    S["DSPAddTask"] = [this, R](Cpu& e) {
        if (!opt.ax) return R(0);
        u32 task = e.r[3], cb = mem_.rd32(task + 0x28); dsp_task_ = task;
        mem_.wr32(task, 1);   // state: running
        if (cb) cpu_.call_func(cb, {task});
        return R(task);
    };
    // ---- AX audio (opt.ax): AI DMA model + DSP mailbox protocol (see ax_dsp.h) ----
    // ---- DVD audio stream (music): Data_GCN/Stream/Music/*.ADP through the software DTK decoder (dtk.h) ----
    S["DVDPrepareStreamAsync"] = [this, R](Cpu& e) {   // (fileinfo, length, offset, callback(result, fileinfo))
        u32 fi = e.r[3], len = e.r[4], off = e.r[5], cb = e.r[6];
        auto it = fileinfo_.find(fi);
        if (it != fileinfo_.end() && disc_) {
            int ent = it->second; u32 size = disc_->ents()[ent].b;
            dtk_.reader = [this, ent](uint32_t o, uint32_t n) { return disc_->read(ent, o, n); };
            dtk_.prepare(off, len ? len : (size > off ? size - off : 0));
            if (getenv("TAK2_DTKDBG")) fprintf(stderr, "[dtk] prepare %s off %u len %u (frame %d)\n", disc_->ents()[ent].name.c_str(), off, dtk_.len, frames_);
        } else dtk_.cancel();
        if (cb) pending_cbs_.push_back({cb, 0u, fi, opt.dvd_delay ? hle_n_ + 6 : 0});
        return R(1);
    };
    S["DVDCancelStreamAsync"] = [this, R](Cpu& e) { u32 b = e.r[3], cb = e.r[4]; dtk_.cancel(); if (getenv("TAK2_DTKDBG")) fprintf(stderr, "[dtk] cancel (frame %d)\n", frames_); if (cb) pending_cbs_.push_back({cb, 0u, b, opt.dvd_delay ? hle_n_ + 6 : 0}); return R(1); };
    S["DVDStopStreamAtEndAsync"] = [this, R](Cpu& e) { u32 b = e.r[3], cb = e.r[4]; dtk_.stop_at_end = true; if (getenv("TAK2_DTKDBG")) fprintf(stderr, "[dtk] stop at end (frame %d)\n", frames_); if (cb) pending_cbs_.push_back({cb, 0u, b, opt.dvd_delay ? hle_n_ + 6 : 0}); return R(1); };
    S["DVDGetStreamErrorStatusAsync"] = [this, R](Cpu& e) {   // the game polls this: 1 while the stream plays, 0 once it has ended
        u32 b = e.r[3], cb = e.r[4]; if (cb) pending_cbs_.push_back({cb, dtk_.ok() ? 1u : 0u, b, opt.dvd_delay ? hle_n_ + 6 : 0}); return R(1); };
    S["AISetStreamPlayState"] = [this, R](Cpu& e) { dtk_.playing = e.r[3] != 0; if (getenv("TAK2_DTKDBG")) fprintf(stderr, "[dtk] play state %u (frame %d)\n", e.r[3], frames_); return R(0); };
    S["AISetStreamVolLeft"] = [this, R](Cpu& e) { { static const bool vl = getenv("TAK2_DTKVOL") != nullptr; if (vl && (int)(e.r[3] & 255) != dtk_.vol_l) fprintf(stderr, "[dtkvol] f%d ax %llu L %d -> %u\n", frames_, (unsigned long long)audio_ticks, dtk_.vol_l, e.r[3] & 255); } dtk_.vol_l = (int)(e.r[3] & 255); return R(0); };   // TAK2_DTKVOL: log volume changes
    S["AISetStreamVolRight"] = [this, R](Cpu& e) { dtk_.vol_r = (int)(e.r[3] & 255); return R(0); };
    S["AIResetStreamSampleCount"] = [this, R](Cpu&) { dtk_.frames_played = 0; return R(0); };
    S["AIGetStreamSampleCount"] = [this, R](Cpu&) { return R((u32)dtk_.frames_played); };
    S["VISetBlack"] = [this, R](Cpu& e) { vi_black_ = e.r[3] != 0; if (on_black) on_black(vi_black_); if (getenv("TAK2_GATELOG")) fprintf(stderr, "[gate] black f%d %d\n", frames_, vi_black_ ? 1 : 0); return R(0); };
    S["AIInitDMA"] = [this, R](Cpu& e) { if (opt.ax) { ai_addr_ = e.r[3]; ai_len_ = e.r[4]; } return R(0); };
    S["AIStartDMA"] = [this, R](Cpu&) { if (opt.ax) ai_running_ = true; return R(0); };
    S["AIStopDMA"] = [this, R](Cpu&) { if (opt.ax) ai_running_ = false; return R(0); };
    S["DSPAssertTask"] = [this, R](Cpu& e) {   // resume the AX task: its resume callback (+0x2c) runs when the "DSP" is done
        if (!opt.ax) return R(0);
        u32 task = e.r[3], cb = mem_.rd32(task + 0x2c);
        if (cb) pending_cbs_.push_back({cb, task, 0, 0, true});
        return R(0);
    };
    S["DSPSendMailToDSP"] = [this, R](Cpu& e) {
        if (!opt.ax) return R(0);
        u32 mail = e.r[3];
        if (dsp_expect_cl_) {   // second mail of a frame: the command list address
            dsp_expect_cl_ = false;
            if (!axdsp_) axdsp_.reset(new AxDsp(mem_, aram_));
            axdsp_->run(mail);
            if (dsp_task_) { u32 cb = mem_.rd32(dsp_task_ + 0x2c); if (cb) pending_cbs_.push_back({cb, dsp_task_, 0, 0, true}); }
        } else if (mail == 0xBABE0180u) dsp_expect_cl_ = true;
        return R(0);
    };
    S["ARGetDMAStatus"] = [R](Cpu&) { return R(0); };
    S["OSCreateAlarm"] = [this, R](Cpu& e) { mem_.wr32(e.r[3], 0); mem_.wr32(e.r[3] + 4, 0); alarms_.erase(e.r[3]); return R(0); };
    S["OSCancelAlarm"] = [this, R](Cpu& e) { alarms_.erase(e.r[3]); return R(0); };
    S["OSSetAlarm"] = [this, R](Cpu& e) {   // (alarm r3, ticks r5:r6, handler r7); relative to the virtual clock
        if (opt.alarms) alarms_[e.r[3]] = {e.r[7], tick_ + (((u64)e.r[5] << 32) | e.r[6]), 0};
        return R(0);
    };
    S["PADRead"] = [this, R](Cpu& e) {
        if (!opt.pad) return R(0);
        u8 st[4 * 12] = {0};
        for (int ch = 1; ch < 4; ch++) st[12 * ch + 10] = 0xff;   // err = PAD_ERR_NO_CONTROLLER (-1)
        if (pad_source) pad_source(st);
        mem_.write_bytes(e.r[3], st, sizeof st);
        return R(1);   // the ports whose controller has a motor
    };
    S["PADControlAllMotors"] = [this, R](Cpu& e) {   // four commands: 0 stop, 1 rumble, 2 stop at once
        unsigned on = 0; for (int ch = 0; ch < 4; ch++) if (mem_.rd32(e.r[3] + 4 * ch) == 1) on |= 1u << ch;
        if (on_motors) on_motors(on);
        return R(0);
    };
    S["DVDConvertPathToEntrynum"] = [this, R](Cpu& e) {
        std::string p = mem_.cstr(e.r[3]);
        int r = disc_ ? disc_->entry(p) : -1;
        { DvdLog e{"conv", p, r, 0}; if (getenv("TAK2_DVDLIVE")) fprintf(stderr, "[dvd] f%d %s %s %x %x\n", frames_, e.kind.c_str(), e.name.c_str(), (unsigned)e.a, (unsigned)e.b); dvdlog_.push_back(e); }
        return R((u32)r);
    };
    S["DVDOpen"] = [this, R](Cpu& e) {
        std::string p = mem_.cstr(e.r[3]); u32 fi = e.r[4];
        int ent = disc_ ? disc_->entry(p) : -1;
        { static const bool gt = getenv("TAK2_GATELOG") != nullptr; if (gt) fprintf(stderr, "[gate] open f%d ax %llu %s\n", frames_, (unsigned long long)audio_ticks, p.c_str()); }
        if (g_on_open) g_on_open(frames_, p);
        { DvdLog e{"open", p, ent, 0}; if (getenv("TAK2_DVDLIVE")) fprintf(stderr, "[dvd] f%d %s %s %x %x lr %08X ax %llu\n", frames_, e.kind.c_str(), e.name.c_str(), (unsigned)e.a, (unsigned)e.b, cpu_.lr, (unsigned long long)audio_ticks); dvdlog_.push_back(e); }
        if (ent < 0) return R(0);
        const auto& d = disc_->ents()[ent];
        mem_.wr32(fi + 0x0c, 0); mem_.wr32(fi + 0x30, d.a); mem_.wr32(fi + 0x34, d.b); mem_.wr32(fi + 0x38, 0);
        fileinfo_[fi] = ent;
        return R(1);
    };
    S["DVDClose"] = [R](Cpu&) { return R(1); };
    S["DVDFastOpen"] = [this, R](Cpu& e) {
        s32 ent = (s32)e.r[3]; u32 fi = e.r[4];
        bool ok = disc_ && ent >= 0 && (size_t)ent < disc_->ents().size();
        { static const bool gt = getenv("TAK2_GATELOG") != nullptr; if (gt && ok) fprintf(stderr, "[gate] open f%d ax %llu %s\n", frames_, (unsigned long long)audio_ticks, disc_->ents()[ent].name.c_str()); }
        if (g_on_open && ok) g_on_open(frames_, disc_->ents()[ent].name);
        { DvdLog e{"fastopen", ok ? disc_->ents()[ent].name : "?", ent, 0}; if (getenv("TAK2_DVDLIVE")) fprintf(stderr, "[dvd] f%d %s %s %x %x lr %08X ax %llu\n", frames_, e.kind.c_str(), e.name.c_str(), (unsigned)e.a, (unsigned)e.b, cpu_.lr, (unsigned long long)audio_ticks); dvdlog_.push_back(e); }
        if (getenv("TAK2_DVDBT") && ok) { fprintf(stderr, "[dvdbt] %s:", disc_->ents()[ent].name.c_str()); u32 sp = cpu_.r[1]; for (int k = 0; k < 12 && mem_.is_ram(sp) && sp; k++) { u32 nsp = mem_.rd32(sp); if (!mem_.is_ram(nsp)) break; fprintf(stderr, " %08X", mem_.rd32(nsp + 4)); sp = nsp; } fprintf(stderr, "\n"); }   // debug: guest call chain (saved LRs up the r1 back chain)
        if (!ok || disc_->ents()[ent].dir) return R(0);
        const auto& d = disc_->ents()[ent];
        mem_.wr32(fi + 0x0c, 0); mem_.wr32(fi + 0x30, d.a); mem_.wr32(fi + 0x34, d.b); mem_.wr32(fi + 0x38, 0);
        fileinfo_[fi] = ent;
        return R(1);
    };
    S["DVDReadAsyncPrio"] = [this, R](Cpu& e) {
        u32 fi = e.r[3], buf = e.r[4], n = e.r[5]; s32 off = (s32)e.r[6]; u32 cb = e.r[7];
        s32 got = do_read(fi, buf, n, off);
        if (getenv("TAK2_DVDDBG")) fprintf(stderr, "[dvd] read fi %08X buf %08X n %X off %d cb %08X frame %d ax %llu\n", fi, buf, n, off, cb, frames_, (unsigned long long)audio_ticks);
        if (cb) pending_cbs_.push_back({cb, (u32)got, fi, opt.dvd_delay ? hle_n_ + 6 : 0});
        return R(1);
    };
    S["DVDReadPrio"] = [this, R](Cpu& e) { return R((u32)do_read(e.r[3], e.r[4], e.r[5], (s32)e.r[6])); };
    S["DVDGetCommandBlockStatus"] = [this, R](Cpu& e) { return R(mem_.rd32(e.r[3] + 0xc)); };
    S["DVDGetDriveStatus"] = [R](Cpu&) { return R(0); };
    S["DVDCheckDisk"] = [R](Cpu&) { return R(1); };
    // cancelling a read whose completion callback has not fired yet (dvd_delay): fire it now with DVD_RESULT_CANCELED (-3), as the drive would
    auto cancel = [this, R](Cpu& e, u32 ret) {
        u32 fi = e.r[3];
        if (getenv("TAK2_DVDDBG")) { fprintf(stderr, "[dvd] cancel fi %08X pending %zu:", fi, pending_cbs_.size()); for (auto& p : pending_cbs_) fprintf(stderr, " %08X(cb %08X)", p.fi, p.cb); fprintf(stderr, "\n"); }
        if (opt.dvd_delay) for (auto it = pending_cbs_.begin(); it != pending_cbs_.end();) {
            if (it->fi == fi) { PendingCb p = *it; it = pending_cbs_.erase(it); bool sv = in_cb_; in_cb_ = true; cpu_.call_func(p.cb, {(u32)-3, p.fi}); in_cb_ = sv; } else ++it;
        }
        return R(ret);
    };
    S["DVDCancel"] = [cancel](Cpu& e) { return cancel(e, 0); };
    S["DVDCancelAsync"] = [cancel](Cpu& e) { return cancel(e, 1); };

    auto make = [this](u32 ad, const std::string& nm) {
        return [this, ad, nm](Cpu& e) -> HleRet {
            auto& c = hle_counts[ad]; c.first = nm; c.second++; hle_n_++;
            if (on_call) on_call(e.steps, ad, nm);
            auto it = S_.find(nm);
            entry_pc_ = ad;
            HleRet ret{true, 0};
            if (it != S_.end()) ret = it->second(e);
            drain();
            if (pending_switch_ && !e.switch_pending) {
                if (ret.set) e.r[3] = ret.value;
                Thread* t = pending_switch_; pending_switch_ = nullptr;
                switch_to(t);
                return HleRet{false, 0};
            }
            pending_switch_ = nullptr;
            return ret;
        };
    };
    for (auto& kv : stubs) {
        auto x = kExtraNames.find(kv.first);
        e0.set_hle(kv.first, make(kv.first, x != kExtraNames.end() ? x->second : kv.second));
    }
    for (auto& kv : kExtraNames) e0.set_hle(kv.first, make(kv.first, kv.second));

    // libc kept native by the Python environment: memset/memcpy/memmove are fast host versions (addresses supplied by the caller)
}

OsHle::Saved OsHle::save() const {
    Saved s;
    auto idx = [&](const Thread* t) { for (size_t i = 0; i < threads_.size(); i++) if (threads_[i].get() == t) return (int)i; return -1; };
    for (auto& t : threads_) s.threads.push_back(*static_cast<const ThreadCore*>(t.get()));
    s.cur = idx(cur_); s.tick = tick_; s.frame_steps = frame_steps_; s.arenalo = arenalo_; s.arenahi = arenahi_; s.frames = frames_; s.post_cb = post_cb_; s.in_cb = in_cb_;
    for (Thread* t : vi_waiters_) s.vi_waiters.push_back(idx(t));
    for (auto& kv : waitq_) for (Thread* t : kv.second) s.waitq[kv.first].push_back(idx(t));
    for (auto& kv : sleepq_) for (Thread* t : kv.second) s.sleepq[kv.first].push_back(idx(t));
    s.pending_cbs = pending_cbs_; s.retry_set = retry_set_; s.retry_pc = retry_pc_; s.entry_pc = entry_pc_;
    s.drawsync = drawsync_; s.sync_reads = sync_reads_; s.sync_pending = sync_pending_; s.sync_pending_val = sync_pending_val_;
    s.fileinfo = fileinfo_; s.dvdlog = dvdlog_.size();
    return s;
}

void OsHle::restore(const Saved& s) {
    // host-thread plumbing (cv, std::thread) is left alone: only the guest-visible fields are put back
    for (size_t i = 0; i < s.threads.size() && i < threads_.size(); i++) static_cast<ThreadCore&>(*threads_[i]) = s.threads[i];
    cur_ = s.cur >= 0 ? threads_[s.cur].get() : nullptr;
    tick_ = s.tick; frame_steps_ = s.frame_steps; arenalo_ = s.arenalo; arenahi_ = s.arenahi; frames_ = s.frames; post_cb_ = s.post_cb; in_cb_ = s.in_cb;
    vi_waiters_.clear(); for (int i : s.vi_waiters) vi_waiters_.push_back(threads_[i].get());
    waitq_.clear(); for (auto& kv : s.waitq) for (int i : kv.second) waitq_[kv.first].push_back(threads_[i].get());
    sleepq_.clear(); for (auto& kv : s.sleepq) for (int i : kv.second) sleepq_[kv.first].push_back(threads_[i].get());
    pending_cbs_ = s.pending_cbs; retry_set_ = s.retry_set; retry_pc_ = s.retry_pc; entry_pc_ = s.entry_pc; pending_switch_ = nullptr;
    drawsync_ = s.drawsync; sync_reads_ = s.sync_reads; sync_pending_ = s.sync_pending; sync_pending_val_ = s.sync_pending_val;
    fileinfo_ = s.fileinfo; dvdlog_.resize(s.dvdlog);
}

void OsHle::reset() {
    std::unique_ptr<Thread> mainth = std::move(threads_[0]); threads_.clear(); threads_.push_back(std::move(mainth));   // its host thread is the caller
    Thread* t = threads_[0].get(); static_cast<ThreadCore&>(*t) = ThreadCore{};
    t->ptr = kMainThread; t->prio = 16; t->state = RUNNING; t->started = true; t->go = false; t->ov_depth = 0; cur_ = t;
    vi_waiters_.clear(); waitq_.clear(); sleepq_.clear(); pending_cbs_.clear(); fileinfo_.clear(); alarms_.clear(); pending_switch_ = nullptr;
    arenalo_ = kArenaLo; arenahi_ = kArenaHi; post_cb_ = 0; in_cb_ = false; pumping_ = false; ints_ = true; retry_set_ = false; retry_pc_ = entry_pc_ = 0;
    drawsync_ = sync_reads_ = sync_pending_val_ = 0; sync_pending_ = false;
    ai_addr_ = ai_len_ = dsp_task_ = dsp_mail_ = 0; ai_running_ = dsp_expect_cl_ = false; ai_acc_ = 0; ai_t0_set_ = false; dtk_.cancel(); dtk_.playing = false;
    std::fill(aram_.begin(), aram_.end(), 0);
    reset_request = Reset::None; reopen();
}

void OsHle::shutdown() {
    {
        std::lock_guard<std::mutex> lk(m_);
        shutting_ = true;
        for (auto& t : threads_) t->cv.notify_all();
    }
    for (auto& t : threads_) if (t->host.joinable()) t->host.join();
}

// ------------------------------------------------------------------------------------------------------------------------------------------------
// save states. The snapshot is taken at the end of vblank(): the interrupted thread C is inside VIWaitForRetrace's handler (direct: it simply returns 0 to its
// caller) or inside block_current() (the scheduler then picks the next thread). dump() stores what is needed to finish that step in a fresh process.
void OsHle::dump(BinW& w) {
    auto idx = [&](const Thread* t) { for (size_t i = 0; i < threads_.size(); i++) if (threads_[i].get() == t) return (int)i; return -1; };
    w.u32(0x4F534831); w.u32(frames_); w.u64(tick_); w.u64(frame_steps_); w.u32(arenalo_); w.u32(arenahi_); w.u32(post_cb_); w.u32(in_cb_); w.u64(hle_n_);
    w.u32(retry_set_); w.u32(retry_pc_); w.u32(entry_pc_); w.u32(ai_addr_); w.u32(ai_len_); w.u32(dsp_task_); w.u32(dsp_mail_); w.u32(ai_running_); w.u32(dsp_expect_cl_); w.f64(ai_acc_);
    w.u32(drawsync_); w.u32(sync_reads_); w.u32(sync_pending_); w.u32(sync_pending_val_); w.u32(vb_direct_); w.u32((u32)idx(cur_));
    w.u32((u32)threads_.size());
    for (auto& up : threads_) {
        const Thread* t = up.get(); Ctx c = t->ctx; u32 pc = t->pc; bool has = t->has_ctx;
        if (t == cur_) { c = cpu_.save(); has = true; if (vb_direct_) { c.r[3] = 0; pc = c.lr & ~3u; } else pc = retry_set_ ? retry_pc_ : (c.lr & ~3u); }
        w.u32(t->ptr); w.u32(t->entry); w.u32(t->arg); w.u32(t->sp); w.u32((u32)t->prio); w.u32((u32)t->state); w.u32((u32)t->suspend_count); w.u32(t->started); w.u32(has); w.u32(pc);
        for (int k = 0; k < 32; k++) w.u32(c.r[k]);
        for (int k = 0; k < 32; k++) w.f64(c.f[k]);
        for (int k = 0; k < 32; k++) w.f64(c.f1[k]);
        w.u32(c.cr); w.u32(c.xer); w.u32(c.lr); w.u32(c.ctr);
    }
    w.u32((u32)vi_waiters_.size()); for (Thread* t : vi_waiters_) w.u32((u32)idx(t));
    w.u32((u32)waitq_.size()); for (auto& kv : waitq_) { w.u32((u32)kv.first.first); w.u32(kv.first.second); w.u32((u32)kv.second.size()); for (Thread* t : kv.second) w.u32((u32)idx(t)); }
    w.u32((u32)sleepq_.size()); for (auto& kv : sleepq_) { w.u32(kv.first); w.u32((u32)kv.second.size()); for (Thread* t : kv.second) w.u32((u32)idx(t)); }
    w.u32((u32)pending_cbs_.size()); for (auto& p : pending_cbs_) { w.u32(p.cb); w.u32(p.got); w.u32(p.fi); w.u64(p.due); }
    w.u32((u32)fileinfo_.size()); for (auto& kv : fileinfo_) { w.u32(kv.first); w.u32((u32)kv.second); }
    w.u32((u32)alarms_.size()); for (auto& kv : alarms_) { w.u32(kv.first); w.u32(kv.second.handler); w.u64(kv.second.fire); w.u64(kv.second.period); }
    w.u32((u32)aram_.size()); w.bytes(aram_.data(), aram_.size());
    w.u64(cpu_.steps); w.u32(cpu_.msr); w.u32((u32)cpu_.spr.size()); for (auto& kv : cpu_.spr) { w.u32(kv.first); w.u32(kv.second); }
}

bool OsHle::load(BinR& r) {
    if (r.u32() != 0x4F534831) return false;
    frames_ = (int)r.u32(); tick_ = r.u64(); frame_steps_ = r.u64(); arenalo_ = r.u32(); arenahi_ = r.u32(); post_cb_ = r.u32(); in_cb_ = false; r.u32(); hle_n_ = r.u64();
    { const int64_t off = (int64_t)(tick_ - (u64)frames_ * kTicksPerFrame); constexpr int64_t kNear = 2 * (int64_t)kTicksPerFrame; tick_off_ = (!opt.fast_clock && !getenv("TAK2_OLD_CLOCK") && (off > kNear || off < -kNear)) ? off : 0;   // see tick_off_ (TAK2_OLD_CLOCK=1: the behaviour before the fix, for comparisons)
      if (tick_off_) fprintf(stderr, "[state] clock %.1f s off the frame count: kept as an offset (normal game speed)\n", tick_off_ / 40.5e6); }
    retry_set_ = r.u32(); retry_pc_ = r.u32(); entry_pc_ = r.u32(); ai_addr_ = r.u32(); ai_len_ = r.u32(); dsp_task_ = r.u32(); dsp_mail_ = r.u32(); ai_running_ = r.u32(); dsp_expect_cl_ = r.u32(); ai_acc_ = r.f64();
    drawsync_ = (int)r.u32(); sync_reads_ = (int)r.u32(); sync_pending_ = r.u32(); sync_pending_val_ = (int)r.u32(); restore_direct_ = r.u32(); restore_cur_ = (int)r.u32();
    u32 nt = r.u32(); if (!r.ok || nt == 0 || nt > 256) return false;
    // keep the main thread object (its host thread is the caller); rebuild the others
    std::unique_ptr<Thread> mainth = std::move(threads_[0]); threads_.clear(); threads_.push_back(std::move(mainth));
    for (u32 i = 0; i < nt; i++) {
        Thread* t; if (i == 0) t = threads_[0].get(); else { threads_.push_back(std::make_unique<Thread>()); t = threads_.back().get(); }
        t->ptr = r.u32(); t->entry = r.u32(); t->arg = r.u32(); t->sp = r.u32(); t->prio = (int)r.u32(); t->state = (State)r.u32(); t->suspend_count = (int)r.u32();
        bool started = r.u32(); t->has_ctx = r.u32(); t->pc = r.u32();
        for (int k = 0; k < 32; k++) t->ctx.r[k] = r.u32();
        for (int k = 0; k < 32; k++) t->ctx.f[k] = r.f64();
        for (int k = 0; k < 32; k++) t->ctx.f1[k] = r.f64();
        t->ctx.cr = r.u32(); t->ctx.xer = r.u32(); t->ctx.lr = r.u32(); t->ctx.ctr = r.u32();
        if (i == 0) t->started = true; else { t->started = false; t->resume = started && t->has_ctx; }   // a thread that never ran starts at its entry point as usual
    }
    auto th = [&](u32 i) -> Thread* { return i < threads_.size() ? threads_[i].get() : nullptr; };
    vi_waiters_.clear(); for (u32 n = r.u32(), k = 0; k < n; k++) if (Thread* t = th(r.u32())) vi_waiters_.push_back(t);
    waitq_.clear(); for (u32 n = r.u32(), k = 0; k < n; k++) { int kind = (int)r.u32(); u32 key = r.u32(); for (u32 m = r.u32(), j = 0; j < m; j++) if (Thread* t = th(r.u32())) waitq_[{kind, key}].push_back(t); }
    sleepq_.clear(); for (u32 n = r.u32(), k = 0; k < n; k++) { u32 key = r.u32(); for (u32 m = r.u32(), j = 0; j < m; j++) if (Thread* t = th(r.u32())) sleepq_[key].push_back(t); }
    pending_cbs_.clear(); for (u32 n = r.u32(), k = 0; k < n; k++) { PendingCb p; p.cb = r.u32(); p.got = r.u32(); p.fi = r.u32(); p.due = r.u64(); pending_cbs_.push_back(p); }
    fileinfo_.clear(); for (u32 n = r.u32(), k = 0; k < n; k++) { u32 a = r.u32(); fileinfo_[a] = (int)r.u32(); }
    alarms_.clear(); for (u32 n = r.u32(), k = 0; k < n; k++) { u32 a = r.u32(); Alarm al; al.handler = r.u32(); al.fire = r.u64(); al.period = r.u64(); alarms_[a] = al; }
    u32 an = r.u32(); aram_.resize(an); r.bytes(aram_.data(), an);
    cpu_.steps = r.u64(); cpu_.msr = r.u32(); cpu_.spr.clear(); for (u32 n = r.u32(), k = 0; k < n; k++) { u32 a = r.u32(); cpu_.spr[a] = r.u32(); }
    cpu_.next_poll = (cpu_.steps | 0xFFFF) + 1;
    pending_switch_ = nullptr; finished_ = false; restore_pending_ = r.ok;
    return r.ok;
}

std::string OsHle::run_restored(u64 steps, bool& stopped) {
    restore_pending_ = false; stopped = false;
    Thread* C = threads_[restore_cur_].get(); Thread* t = C;
    if (restore_direct_) C->state = RUNNING;
    else {
        t = pick();
        if (!t) throw Halt("deadlock after loading a state");
        if (t == C) C->state = RUNNING;
    }
    retry_set_ = false; cur_ = t; t->state = RUNNING;
    Cpu& e = cpu_;
    if (t == threads_[0].get()) { e.load(t->ctx); e.pc = t->pc; e.switch_pending = false; e.run(steps); return ""; }
    Thread* mt = threads_[0].get();
    {
        std::lock_guard<std::mutex> lk(m_);
        t->started = true; t->host = std::thread(&OsHle::thread_main, this, t);
        t->go = true; t->cv.notify_one();
    }
    park(mt);
    if (!fatal.empty() || finished_) cpu_.stop_flag = true;
    if (!fatal.empty()) throw Halt(fatal);
    e.load(mt->ctx); e.pc = mt->pc; e.switch_pending = false;
    e.run(steps);
    return "";
}
