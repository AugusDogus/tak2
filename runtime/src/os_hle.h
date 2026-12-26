#include <chrono>
// os_hle.h - high-level replacements for the Dolphin OS/SDK entry points the game calls (port of tools/port/hle.py):
// cooperative threads with priority preemption on wake-up, mutexes, message queues, tick clock, VI retrace + post-retrace
// callback, GX draw-sync token, DVD over the disc image, deferred DVD callbacks. Everything else in the stub list returns 0.
#pragma once
#include "dtk.h"
#include "ax_dsp.h"
#include "disc.h"
#include "ppc.h"
#include "replay.h"
#include <atomic>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>
#include <map>
#include <memory>
#include <exception>
#include <functional>
#include <string>
extern std::function<void(int, const std::string&)> g_on_open;
// A verification run (runtime/src/verify.h) must not switch guest threads: the verifying host thread would park with nothing able to unwind it.
// OsHle::switch_to throws VerifyBlocked while g_verify_in_call is set; the verifier then records the function as unverifiable ("blocks").
extern volatile int g_verify_in_call;
struct VerifyBlocked : std::exception { const char* what() const noexcept override { return "blocks (thread switch inside the call)"; } };

class OsHle {
public:
    enum State { SUSPENDED, READY, RUNNING, BLOCKED, DONE, VI };
    // Each guest OS thread runs on its own host thread (strict hand-off: exactly one runs at a time). A switch never moves a guest
    // context across host stacks, so host-built functions that call back into guest code can be preempted by priority like any
    // other guest code (their C++ frames stay on their own thread's stack).
    struct ThreadCore {
        u32 ptr = 0, entry = 0, arg = 0, sp = 0; int prio = 0;
        State state = SUSPENDED;
        Ctx ctx{}; bool has_ctx = false; bool resume = false;   // resume: a restored (save state) thread that has no host thread yet: start it from ctx/pc, not from its entry point
        u32 pc = 0; bool started = false; int suspend_count = 1;
    };
    struct Thread : ThreadCore {
        std::condition_variable cv; bool go = false; std::thread host;
        int ov_depth = 0;   // host-native overrides currently executing on this guest thread (a save state cannot capture their C++ frames)
    };
    struct PendingCb { u32 cb, got, fi; u64 due = 0; bool dsp = false; };   // dsp: the AX task's "DSP finished" callbacks, run at the end of every AI tick (they used to wait for two more HLE calls, so 40% of the AX frames never ran)
    struct DvdLog { std::string kind, name; s32 a; u32 b; };

    OsHle(Cpu& cpu, GuestMem& mem) : cpu_(cpu), mem_(mem) { cpu_.tb_hook = [this] { return now(); }; }
    void install(const std::map<u32, std::string>& stubs);
    void set_disc(Disc* d) { disc_ = d; }
    // hook for tracing every stub call: (step, addr, name)
    std::function<void(u64, u32, const std::string&)> on_call;
    std::map<u32, std::pair<std::string, u64>> hle_counts;   // addr -> (name, calls)
    // snapshot / restore of the HLE state (threads, queues, clock...) so a run can be replayed from the same point
    struct Saved {
        u64 frame_steps = 0;
        std::vector<ThreadCore> threads; int cur = 0; u64 tick; u32 arenalo, arenahi; int frames; u32 post_cb; bool in_cb;
        std::vector<int> vi_waiters; std::map<std::pair<int, u32>, std::vector<int>> waitq; std::map<u32, std::vector<int>> sleepq;
        std::deque<PendingCb> pending_cbs; bool retry_set; u32 retry_pc; u32 entry_pc;
        int drawsync, sync_reads; bool sync_pending; int sync_pending_val; std::map<u32, int> fileinfo; size_t dvdlog;
    };
    // ---- save states (docs/port/record_howto.md): taken at the END of a retrace (vblank), when every guest thread is parked at a clean point
    std::function<void()> snapshot_cb;                 // called at the end of vblank when a snapshot was requested
    void request_snapshot() { snapshot_req_ = true; }
    void dump(BinW& w);                                // valid inside snapshot_cb
    bool load(BinR& r);                                // before the run starts (threads are rebuilt, the interrupted retrace is finished by run_restored)
    std::string run_restored(u64 steps, bool& stopped); // continue the run from a loaded state (replaces cpu.run on the main host thread)
    bool restored() const { return restore_pending_; }
    Saved save() const;
    void restore(const Saved& s);
    void thread_exit() { cur_->state = DONE; block_current(); }
    // run limits for worker host threads and orderly end of a run
    void set_run_limit(u64 steps) { run_limit_ = steps; }
    void shutdown();                       // wake and join all parked host threads
    void reopen() { shutting_ = false; finished_ = false; fatal.clear(); cpu_.stop_flag = false; snapshot_req_ = false; pending_switch_ = nullptr; }   // after shutdown(): ready for load() + run_restored() on a new host thread (live save-state load)
    // the game asked the console for a reset (X + B + START held, or the memory card menu's way to the console's own menu): the run has ended, reset() makes the OS as it
    // is at power-on. The clock and the frame count go on
    enum class Reset { None, Restart, ConsoleMenu } reset_request = Reset::None;
    void reset();
    std::string fatal;                     // set when a worker thread died with a Halt
    bool has_stopped_ctx = false; Ctx stopped_ctx{}; u32 stopped_pc = 0;   // context of the thread that hit stop_flag
    int frames() const { return frames_; }
    u64 ticks() const { return tick_; }   // guest time base (40.5 MHz)
    std::string debug_state() const {
        std::string s = "in_cb=" + std::to_string(in_cb_) + " pending=" + std::to_string(pending_cbs_.size()) + " threads:";
        for (auto& t : threads_) { char b[96]; snprintf(b, sizeof b, " [%08X prio %d st %d]", t->ptr, t->prio, (int)t->state); s += b; }
        return s;
    }
    const std::vector<DvdLog>& dvdlog() const { return dvdlog_; }
    std::vector<std::unique_ptr<Thread>>& threads() { return threads_; }
    Thread* current() { return cur_; }
    static constexpr u32 kMainThread = 0x816FF000u;
    std::string console;    // OSReport output

    // ---- SDK layer additions used by the windowed shell (all off by default so the trace tool stays bit-identical to the reference) ----
    struct Options {
        bool aram = false;      // ARStartDMA copies between MEM1 and a 16 MB ARAM buffer (the reference ignores the transfer)
        bool alarms = false;    // OSSetAlarm handlers fire from the virtual tick clock at each retrace
        bool pad = false;       // PADRead reports channel 0 connected with no input, channels 1-3 absent (the reference leaves the buffer alone)
        bool fast_clock = false; // legacy clock: each OSGetTime moves time by 5 ms (game time runs ~3x fast); only for the scripted test routes
        bool dvd_delay = false; // DVD async-read callbacks fire a few SDK calls (or a retrace) after the read, not inside it: the game sets its "busy" flag AFTER the call
        bool ax = false;        // DSP task support for the natively running AX library (DSPAddTask runs the task init callback)
        bool audio_wall = false; // AX ticks follow the wall clock (one per 5 ms, like the console's AI DMA interrupt): delivered at retraces and, inside long frames, at the interpreter's poll points; off for replay/hash/unpaced runs (frame-driven cadence there)
    } opt;
    // called at every retrace before the post-retrace callback; return false to end the run (window closed)
    std::function<bool(int frame)> on_retrace;
    std::function<void(u8* status)> pad_source;   // optional: fills the PADStatus of the four ports (12 bytes each, big-endian button word; byte 10 = 0xff: no controller)
    std::function<void(unsigned ports)> on_motors;   // the rumble motors that shall run (bit 0: port 1); the game calls it in every frame
    std::function<void()> on_draw_sync;              // the game asks how far the graphics chip is: returns when the last frame it was given has been read
    bool stereo = true; std::function<void(bool)> on_sound_mode;   // the console's sound setting (OSGetSoundMode / OSSetSoundMode); on_sound_mode: the player chose another one in the game's options
    std::atomic<bool> quit_request{false};   // set by the window thread: the run ends at the next poll point, also when the game waits for something without a retrace
    std::vector<u8>& aram() { return aram_; }
    // audio: with opt.ax the AI DMA is modelled (a callback every 5 ms of emulated time) and the AX DSP is emulated (AxDsp); the samples the "DMA" plays go here
    // (32 kHz stereo s16, `frames` pairs); null = discard
    std::function<void(const s16* lr, size_t frames)> audio_out;

private:
    Cpu& cpu_; GuestMem& mem_; Disc* disc_ = nullptr;
    std::vector<std::unique_ptr<Thread>> threads_;
    Thread* cur_ = nullptr;
    u64 frame_steps_ = 0;   // guest steps at the last retrace (time within a frame)
    static constexpr u64 kTicksPerFrame = 675675, kMinStep = 5000;   // 40.5 MHz time base / 59.94 Hz (675000 = 60.00 Hz: cutscenes ran 1 ms per second behind the console, docs/port/reference_diff.md)
    u64 now() {
        if (opt.fast_clock) return tick_ += 200000;   // legacy test clock (3x too fast game time): the scripted routes in tools/port were tuned against it   // monotonic guest time: whole frames at the retrace rate plus the part of the frame the guest has used (about 0.12 tick per instruction)
        if (clock_freeze_) return tick_ += kMinStep;   // override verification: both runs (native, then the original) must read the same clock sequence; time then depends only on the number of queries
        static const bool qclock = getenv("TAK2_QUERY_CLOCK") != nullptr;   // overrides ON vs OFF: time inside a frame advances per query only, not per interpreted instruction (native code runs none)
        static const u64 qjit = getenv("TAK2_QUERY_CLOCK_JITTER") ? (u64)(atof(getenv("TAK2_QUERY_CLOCK_JITTER")) * kTicksPerFrame) : 0;   // deterministic per-frame time jitter (fraction of a frame): frame lengths vary like under the real clock, identically in every run
        u64 frac = qclock ? (qjit ? ((u64)(u32)((u32)frames_ * 2654435761u) >> 8) % qjit : 0) : (cpu_.steps - frame_steps_) * 3 / 25; if (frac >= kTicksPerFrame) frac = kTicksPerFrame - 1;
        u64 t = (u64)frames_ * kTicksPerFrame + tick_off_ + frac; if (t < tick_ + kMinStep) t = tick_ + kMinStep; return tick_ = t;   // every query moves time on by >= 125 us, so a game that spins on the clock to pace its frame ends the spin quickly
    }
    // tick_off_: a loaded state whose clock is ahead of its frame count (every state made with --fast-clock: build/port/states/L_*, ~260 s ahead, and any
    // slot saved after loading one) keeps that lead as an offset. Without it now() could only creep by kMinStep per query until the frame count caught up
    // (~4 minutes): the game world ran at about 1/4 speed after Level Select / Continue (2026-10-12). Set by load(); the saved tick_ carries it on.
    int64_t tick_off_ = 0;   // negative: states made while a retrace counted 675000 ticks
    u64 tick_ = 0; static constexpr u32 kArenaLo = 0x80417500u, kArenaHi = 0x81700000u; u32 arenalo_ = kArenaLo, arenahi_ = kArenaHi;
    int frames_ = 0; u32 post_cb_ = 0; bool in_cb_ = false;
    std::vector<Thread*> vi_waiters_;
    std::map<std::pair<int, u32>, std::vector<Thread*>> waitq_;   // (kind, addr) for mutex/message waiters
    std::map<u32, std::vector<Thread*>> sleepq_;
    std::deque<PendingCb> pending_cbs_;
    bool retry_set_ = false; u32 retry_pc_ = 0; Thread* pending_switch_ = nullptr; u32 entry_pc_ = 0;
    u64 hle_n_ = 0;
    bool snapshot_req_ = false, vb_direct_ = false, restore_pending_ = false, restore_direct_ = false; int restore_cur_ = 0;
    std::unique_ptr<AxDsp> axdsp_; u32 ai_addr_ = 0, ai_len_ = 0, dsp_task_ = 0, dsp_mail_ = 0; bool ai_running_ = false, dsp_expect_cl_ = false; double ai_acc_ = 0;
    void audio_tick(); void audio_one_tick(); void audio_pump(bool from_poll);
    bool ints_ = true, pumping_ = false; std::chrono::steady_clock::time_point ai_t0_; bool ai_t0_set_ = false; u64 ai_done_ = 0;   // guest interrupt enable (OSDisableInterrupts...), wall-clock tick schedule
    bool run_dsp_cbs();
public:
    Dtk dtk_;   // DVD audio stream (music)
    std::function<void(bool)> on_black; bool vi_black_ = false;   // VISetBlack: while the game has the video output blanked the picture shown is black
    u64 axdsp_frames() const { return axdsp_ ? axdsp_->frames : 0; }
    u64 audio_ticks = 0, audio_loud = 0, audio_poll_ticks = 0, audio_dropped_ticks = 0;
    int audio_peak = 0, audio_maxvoices = 0;   // statistics for the console summary
    void audio_service() { if (opt.ax && opt.audio_wall && ints_ && !in_cb_ && !pumping_) { pumping_ = true; audio_pump(true); pumping_ = false; } }   // wall-clock ticks due while the emulation thread waits for the renderer (the AI DMA interrupt does not wait)
    void audio_resync() { ai_t0_set_ = false; }
    bool clock_freeze_ = false; void set_clock_freeze(bool f) { clock_freeze_ = f; }   // after a movie (the game was paused): restart the wall-clock tick schedule instead of dropping the missed ticks
private:
    int drawsync_ = 0, sync_reads_ = 0; bool sync_pending_ = false; int sync_pending_val_ = 0;
    std::map<u32, int> fileinfo_;
    std::vector<DvdLog> dvdlog_;
    std::vector<u8> aram_;
    struct Alarm { u32 handler; u64 fire; u64 period; };
    std::map<u32, Alarm> alarms_;
    void fire_alarms();

    Thread* find_thread(u32 ptr);
    std::vector<Thread*> ready_threads();
    Thread* pick();
    bool switch_to(Thread* t);
    void thread_main(Thread* t);
    void park(Thread* me);   // block the calling host thread until `me` is scheduled again
    std::mutex m_; u64 run_limit_ = ~0ull; bool finished_ = false, shutting_ = false;
    struct ThreadExit {};
    void vblank();
    void block_current();
    void drain(bool force = false);
    void wait_on(int kind, u32 key);
    void wake_all(int kind, u32 key);
    void report(const std::string& fmt, int first);
    using Fn = std::function<HleRet(Cpu&)>;
    std::map<std::string, Fn> S_;
    HleRet dvd_read_common(bool async);
    s32 do_read(u32 fi, u32 buf, u32 n, s32 off);
};
