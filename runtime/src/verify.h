// verify.h - live differential check of host-built overrides (plan step 6). A wrapper replaces each override's hook. For the first `need` calls it
//   1. snapshots RAM and the machine state, 2. runs the HOST version from there (FIFO muted) and snapshots the result, 3. restores, 4. runs the ORIGINAL
//   PowerPC code from the same state (this is the real execution; the game continues from it), 5. compares return value and all of RAM except the dead stack.
// A function that matches `need` times is enabled (later calls run the host version only); one that differs or cannot be compared is disabled for good.
#pragma once
#include <dlfcn.h>
#include "gx_fifo.h"
#include "os_hle.h"
#include "ppc.h"
#include <cmath>
#if defined(__unix__) || defined(__APPLE__)
#include <csetjmp>
#include <csignal>
#include <sys/mman.h>
#include <unistd.h>
#include "gm_rec.h"
#define VERIFY_SIGSAFE 1   // NOTE for Windows: use SEH (__try/__except) around the host call instead
#endif
#include <cstdio>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
#include <vector>
#include <memory>
#include <string>
#include <vector>

#include <unordered_set>
#include <functional>
#ifdef VERIFY_SIGSAFE
#include <execinfo.h>
#include <unistd.h>
// A host override that dereferences a bad pointer must not take the process down while it is only being verified: turn SIGSEGV/SIGBUS into a failed check.
static sigjmp_buf g_verify_jmp; static volatile sig_atomic_t g_verify_armed = 0; static pthread_t g_verify_thread; extern volatile int g_cpu_abort;
// Dirty-page tracking: instead of copying and comparing all 36 MB of guest RAM per verified call, the VM heap and MEM1 are made read-only around each run;
// the first write to a page faults, the handler saves the page's original bytes and unprotects it. Only the pages a run wrote are restored / compared.
struct DirtyTrack {
    u8* r0 = nullptr; u8* r1 = nullptr; size_t n0 = 0, n1 = 0, pg = 16384, npg = 0; std::vector<u8> orig; std::vector<u8> flag; std::vector<u32> pages; bool active = false;
    void init(u8* a, size_t na, u8* b, size_t nb) { pg = (size_t)getpagesize(); r0 = a; n0 = na; r1 = b; n1 = nb; npg = (na + nb) / pg; orig.resize(na + nb); flag.assign(npg, 0); pages.reserve(npg); }
    void begin() { pages.clear(); std::fill(flag.begin(), flag.end(), 0); mprotect(r0, n0, PROT_READ); mprotect(r1, n1, PROT_READ); active = true; }
    void end() { active = false; mprotect(r0, n0, PROT_READ | PROT_WRITE); mprotect(r1, n1, PROT_READ | PROT_WRITE); }
    u8* page_ptr(u32 i) { size_t off = (size_t)i * pg; return off < n0 ? r0 + off : r1 + (off - n0); }
    bool fault(void* addr) {   // from the signal handler: a write to a protected guest page -> save the original, unprotect, let the write retry
        if (!active) return false;
        u8* a = (u8*)addr; size_t off;
        if (a >= r0 && a < r0 + n0) off = a - r0; else if (a >= r1 && a < r1 + n1) off = n0 + (a - r1); else return false;
        u32 i = (u32)(off / pg); u8* ps = page_ptr(i);
        if (!flag[i]) { flag[i] = 1; pages.push_back(i); memcpy(&orig[(size_t)i * pg], ps, pg); }
        mprotect(ps, pg, PROT_READ | PROT_WRITE); return true;
    }
};
static DirtyTrack* g_track = nullptr;
// SIGALRM is delivered to an arbitrary thread: only the thread that armed the guard may jump (another thread jumping into its frame crashed the run); forward it
static volatile int g_fault_sig = 0; static void* volatile g_fault_addr = nullptr; static void* volatile g_fault_pc = nullptr;   // what the failed host run hit (into the verdict)
static void verify_fault(int sig, siginfo_t* si, void* uc_) {
    if ((sig == SIGSEGV || sig == SIGBUS) && g_track && si && g_track->fault(si->si_addr)) return;   // a tracked page: not a crash
    if (g_verify_armed && sig != SIGALRM) { g_fault_sig = sig; g_fault_addr = si ? si->si_addr : nullptr;
#if defined(__APPLE__) && defined(__aarch64__)
        if (uc_) g_fault_pc = (void*)((ucontext_t*)uc_)->uc_mcontext->__ss.__pc;
#elif defined(__APPLE__) && defined(__x86_64__)
        if (uc_) g_fault_pc = (void*)((ucontext_t*)uc_)->uc_mcontext->__ss.__rip;
#endif
    }
    if (sig == SIGALRM && g_verify_armed && !g_cpu_abort) { g_cpu_abort = 1; alarm(5); return; }   // first ask the interpreter to throw (unwinds cleanly); the second alarm jumps
    if (g_verify_armed) { if (!pthread_equal(pthread_self(), g_verify_thread)) { if (sig == SIGALRM) pthread_kill(g_verify_thread, SIGALRM); else { _exit(128 + sig); } return; } siglongjmp(g_verify_jmp, 1); }
    if (sig != SIGALRM) {   // a real crash outside a guarded host run (or on another thread): say where before dying, the shell's "Segmentation fault" says nothing
        char b[160]; int n = snprintf(b, sizeof b, "\n*** verify: fatal signal %d at %p outside a guarded host run (tracking %s, armed %d)\n", sig, si ? si->si_addr : nullptr, g_track ? "on" : "off", (int)g_verify_armed);
        if (n > 0) write(2, b, (size_t)n);
        void* bt[40]; int k = backtrace(bt, 40); backtrace_symbols_fd(bt, k, 2);
        _exit(128 + sig);
    }
}
#endif

// argument registers each function reads before writing them (tools/port/callee_reads.py: bits 0-7 = r3-r10, 8-15 = f1-f8). A native caller that
// declares fewer arguments than the callee reads leaves those registers at its own entry values: compared here, it fails (fn_802AFDE8 had verified).
static int callee_reads(u32 target, int ni, int nf) {
    static std::unordered_map<u32, int> m; static bool loaded = false;
    if (!loaded) { loaded = true; const char* p = getenv("TAK2_CALLEE_READS"); FILE* f = fopen(p ? p : "build/port/callee_reads.tsv", "r");
        if (f) { unsigned a, v; while (fscanf(f, "%x %x", &a, &v) == 2) m[a] = (int)v; fclose(f); }
        fprintf(stderr, "[verify] callee argument-register table: %zu functions%s\n", m.size(), m.empty() ? " (NOT FOUND: comparing declared arguments only)" : ""); }
    auto it = m.find(target); if (it != m.end()) return it->second | ((1 << (ni > 8 ? 8 : ni)) - 1) | (((1 << (nf > 8 ? 8 : nf)) - 1) << 8);
    return ((1 << (ni > 8 ? 8 : ni)) - 1) | (((1 << (nf > 8 ? 8 : nf)) - 1) << 8);
}
// does the code a call returns to read the result? (tools/port/ret_reads.py: 1 r3, 2 f1 read at the site; 4 / 8 = passed through to the function's
// own return, then the next caller up the stack back chain is checked). Used for void-declared host versions: fn_802599D8 (reached through a vtable)
// returned the new pool node in the original and its caller used it; the verifier ignored r3 of void functions and passed it (48 calls).
static GuestMem* g_verify_mem = nullptr;
static int result_read_at(u32 site, u32 sp, u32* where) {
    static std::unordered_map<u32, int> m; static bool loaded = false;
    if (!loaded) { loaded = true; const char* p = getenv("TAK2_RET_READS"); if (FILE* f = fopen(p ? p : "build/port/ret_reads.tsv", "r")) { unsigned a, v; while (fscanf(f, "%x %u", &a, &v) == 2) m[a] = (int)v; fclose(f); }
        fprintf(stderr, "[verify] result-reading return sites: %zu%s\n", m.size(), m.empty() ? " (NOT FOUND: void results unchecked)" : ""); }
    int pass = 3;
    for (int lvl = 0; lvl < 4 && g_verify_mem; lvl++) { auto it = m.find(site); if (it == m.end()) return 0; int v = it->second;
        int rd = ((pass & 1) && (v & 1) ? 1 : 0) | ((pass & 2) && (v & 2) ? 2 : 0); if (rd) { if (where) *where = site; return rd; }
        pass = ((pass & 1) && (v & 4) ? 1 : 0) | ((pass & 2) && (v & 8) ? 2 : 0); if (!pass || !g_verify_mem->is_ram(sp)) return 0;
        u32 bc = g_verify_mem->rd32(sp); if (!g_verify_mem->is_ram(bc + 4)) return 0; site = g_verify_mem->rd32(bc + 4); sp = bc; }
    return 0;
}
struct OverrideVerifier {
    struct State { int kind = 1; HleFn host; u32 addr; int passes = 0, calls = 0, inlined = 0, fnoise = 0, snoise = 0; bool bad = false, blocked = false, enabled = false; int run_calls = 0; int pcalls = 0, ppasses = 0, pattempts = 0; std::string why; };   // pcalls/ppasses: probe-driven (sandboxed) calls and passes   // inlined: passes where only the callee call count differed because of compiler inlining (RAM and result identical; every differing callee a plain game function)
    Cpu& cpu; GuestMem& mem; OsHle& os; GxFifo* gx;
    std::map<u32, std::shared_ptr<State>> st;
    int need;
    DirtyTrack tB, tA; std::vector<u8> sBp;   // pages written by the host run (B) and by the original (A); sBp holds the results of B for its dirty pages
    static constexpr u32 kVm = GuestMem::kVmBase, kVmSz = GuestMem::kVmSize, kM1 = GuestMem::kMem1, kM1Sz = GuestMem::kMem1Size;

    OverrideVerifier(Cpu& c, GuestMem& m, OsHle& o, GxFifo* g, int n) : cpu(c), mem(m), os(o), gx(g), need(n) { g_verify_mem = &m; load_state(); load_probes(); load_pstate(); }
    // cumulative probe counts (TAK2_VERIFY_PROBE_STATE: addr ppasses pcalls), kept apart from the state file whose format other tools parse
    std::map<u32, std::pair<int, int>> pprior;
    void load_pstate() { const char* p = getenv("TAK2_VERIFY_PROBE_STATE"); if (!p) return; FILE* f = fopen(p, "r"); if (!f) return; unsigned a; int x, y; char ln[64]; while (fgets(ln, sizeof ln, f)) if (sscanf(ln, "%x\t%d\t%d", &a, &x, &y) == 3) pprior[a] = {x, y}; fclose(f); }
    void save_pstate() { const char* p = getenv("TAK2_VERIFY_PROBE_STATE"); if (!p) return; FILE* f = fopen(p, "w"); if (!f) return; for (auto& kv : st) { auto q = pprior.count(kv.first) ? pprior[kv.first] : std::pair<int, int>{0, 0}; int x = q.first + kv.second->ppasses, y = q.second + kv.second->pcalls; if (x || y) fprintf(f, "%08X\t%d\t%d\n", kv.first, x, y); } for (auto& kv : pprior) if (!st.count(kv.first) && (kv.second.first || kv.second.second)) fprintf(f, "%08X\t%d\t%d\n", kv.first, kv.second.first, kv.second.second); fclose(f); }

    void snap(std::vector<u8>& d) { d.resize(kVmSz + kM1Sz); memcpy(d.data(), mem.host(kVm), kVmSz); memcpy(d.data() + kVmSz, mem.host(kM1), kM1Sz); }
    void restore(const std::vector<u8>& d) { memcpy(mem.host(kVm), d.data(), kVmSz); memcpy(mem.host(kM1), d.data() + kVmSz, kM1Sz); }

    struct Prior { int passes = 0, calls = 0; bool bad = false, blocked = false; std::string why; };
    std::map<u32, Prior> prior; std::string state_path = getenv("TAK2_VERIFY_STATE") ? getenv("TAK2_VERIFY_STATE") : "";
    void load_state() {   // accumulate verification across runs (different routes/levels exercise different functions); a failure is final
        if (state_path.empty()) return;
        FILE* f = fopen(state_path.c_str(), "r"); if (!f) return; char ln[600];
        while (fgets(ln, sizeof ln, f)) { unsigned a; int p, c, b; char why[400] = {0}; if (sscanf(ln, "%x\t%d\t%d\t%d\t%399[^\n]", &a, &p, &c, &b, why) >= 4) { Prior pr; pr.passes = p; pr.calls = c; pr.bad = b == 1; pr.blocked = b == 2; pr.why = why; prior[a] = pr; } }
        fclose(f);
    }
    void save_state() {
        if (state_path.empty()) return;
        FILE* f = fopen(state_path.c_str(), "w"); if (!f) return;
        for (auto& kv : st) fprintf(f, "%08X\t%d\t%d\t%d\t%s\n", kv.first, kv.second->passes, kv.second->calls, kv.second->bad ? 1 : kv.second->blocked ? 2 : 0, kv.second->why.c_str());
        for (auto& kv : prior) if (!st.count(kv.first)) fprintf(f, "%08X\t%d\t%d\t%d\t%s\n", kv.first, kv.second.passes, kv.second.calls, kv.second.bad ? 1 : kv.second.blocked ? 2 : 0, kv.second.why.c_str());
        fclose(f);
    }
    std::map<u32, int> kinds;
    // guest addresses of pure C-library routines (config/G2FE78/symbols.txt names): memset & co., string and math functions. No host-side effects.
    static const std::set<u32>& pure_libc() {
        static std::set<u32> s; static bool init = false; if (init) return s; init = true;
        static const char* names[] = {"memset", "memcpy", "memmove", "memcmp", "strcpy", "strncpy", "strcat", "strncat", "strlen", "strcmp", "strncmp", "strchr", "strrchr", "strstr", "sqrt", "sqrtf", "sin", "cos", "tan", "atan", "atan2", "acos", "asin", "exp", "log", "pow", "floor", "ceil", "fabs", "fmod", "sinf", "cosf", "tanf", "atan2f", "acosf", "asinf", "toupper", "tolower", "abs", nullptr};
        FILE* f = fopen(getenv("TAK2_SYMBOLS") ? getenv("TAK2_SYMBOLS") : "config/G2FE78/symbols.txt", "r"); if (!f) return s; char ln[300], nm[128]; unsigned a;
        while (fgets(ln, sizeof ln, f)) if (sscanf(ln, "%127s = .text:0x%x", nm, &a) == 2) for (int i = 0; names[i]; i++) if (!strcmp(nm, names[i])) s.insert(a);
        fclose(f); return s;
    }
    void wrap(u32 addr) {
        auto it = cpu.hle.find(addr);
        if (it == cpu.hle.end()) return;
        auto s = std::make_shared<State>(); s->host = it->second; s->addr = addr; if (kinds.count(addr)) s->kind = kinds[addr];
        { auto p = prior.find(addr); if (p != prior.end()) { s->passes = p->second.passes; s->calls = p->second.calls; s->bad = p->second.bad; s->blocked = p->second.blocked; s->why = p->second.why; if (!s->bad && s->passes >= need) s->enabled = true; } }   // results of earlier runs (TAK2_VERIFY_STATE)
        st[addr] = s;
        cpu.hle[addr] = [this, s](Cpu& e) -> HleRet { return call(*s, e); };
    }

    std::vector<GmCallRec>* rec_orig = nullptr; bool check_calls = getenv("TAK2_VERIFY_NOCALLS") == nullptr;
    u32 cur_entry = 0;
    int depth = 0;   // >0 while a comparison is running: calls made from inside it must not start another snapshot (they share the buffers)
    bool last_blocked = false;   // the last run_original was aborted by a thread switch (VerifyBlocked)
    bool run_original(State& s, Cpu& e, u64 budget = 200000000ull) {
        const u32 sentinel = 0x80000004u, lr0 = e.lr, entry = s.addr;
        auto saved_hle = cpu.hle[entry]; cpu.hle.erase(entry);
        e.lr = sentinel; e.pc = entry;
        auto prev_hook = cpu.call_hook;
        struct Back { Cpu& c; std::function<void(u32, u32, int)> h; HleFn f; u32 a; ~Back() { if (std::uncaught_exceptions()) { c.call_hook = h; c.hle[a] = f; } } } back{cpu, prev_hook, saved_hle, entry};   // a probe's original may throw (bad read, ProbeAbort): put the hook back
        if (rec_orig && depth == 1 && entry == cur_entry) {
            u32 fsz = cpu.fsize.count(entry) ? cpu.fsize[entry] : 0x400;
            cpu.call_hook = [this, prev_hook, entry, fsz](u32 t, u32 c, int k) {
                // every call kind (bl, blrl, bctrl: virtual calls and function pointers, tail branches): the host side records every stub call, so the original must too (2026-10-06: kind 0 only made every function with virtual calls fail with "callee call count differs")
                if (c >= entry && c < entry + fsz) { GmCallRec r{}; r.target = t; r.ni = 8; r.nf = 8; for (int j = 0; j < 8; j++) r.ints[j] = cpu.r[3 + j]; for (int j = 0; j < 8; j++) r.fl[j] = cpu.f[1 + j]; rec_orig->push_back(r); if (getenv("TAK2_VERIFY_DBG") && entry == 0x8003CA9Cu && (rec_orig->size() < 6 || rec_orig->size() % 300 == 0)) fprintf(stderr, "[vrec] entry %08X call %08X from %08X\n", entry, t, c); }
                if (prev_hook) prev_hook(t, c, k); };
        }
        bool done = false; last_blocked = false;
        try { done = e.run(e.steps + budget, sentinel); } catch (VerifyBlocked&) { last_blocked = true; }
        cpu.call_hook = prev_hook;
        cpu.hle[entry] = saved_hle;
        e.lr = lr0;
        return done;
    }

    HleRet call(State& s, Cpu& e) {
        s.run_calls++;   // reach: called in THIS run (any state: enabled, failed, being verified) -> TAK2_VERIFY_REACH
        if (!probes.empty() && depth == 0 && !probing) { auto pit = probes.find(s.addr); if (pit != probes.end()) run_probes(pit->second, e); }
        static const bool nolive = getenv("TAK2_VERIFY_NOLIVE") != nullptr;   // never run an override live inside the verify run: a function that passed twice can still crash/corrupt on other inputs and wreck the run; it stays 'enabled' in the result list only
        if (s.enabled) { if (!nolive) return s.host(e); pass_through(s, e); return HleRet{false, 0}; }
        if (depth > 0) { run_original(s, e); if (last_blocked) throw VerifyBlocked(); return HleRet{false, 0}; }   // a nested original that switches threads aborts the whole outer verification (swallowing it left the scheduler mid-switch: pc 0 halts)
        if (s.bad || s.blocked) { pass_through(s, e); return HleRet{false, 0}; }   // run the original from now on
        return verify_once(s, e, false);
    }
    // run the original instead of the hook: hooks of probe triggers stay installed (skipped once), all others are removed
    void pass_through(State& s, Cpu& e) { if (probes.count(s.addr)) e.hle_skip = s.addr; else cpu.hle.erase(s.addr); e.switch_pending = true; e.switch_pc = s.addr; }

    // ---- probes (TAK2_VERIFY_PROBES=file of `trigger<TAB>target` lines, from tools/port/coverage_map.py): a function the game never calls is
    // verified from the live state at the moment a related, reached function (a virtual-table sibling or a caller) is entered, with that
    // function's entry registers as inputs. Sandboxed: both runs are undone afterwards (memory, registers, OS state), the GX FIFO is muted for both,
    // and any OS/SDK hook aborts the probe (ProbeAbort); a probe whose ORIGINAL faults, blocks or does not return in budget is discarded (no verdict).
    // The comparison is the same as for live calls; probe passes are counted separately (ppasses) and reported.
    std::map<u32, std::vector<u32>> probes; bool probing = false; int pcap = getenv("TAK2_VERIFY_PROBE_CAP") ? atoi(getenv("TAK2_VERIFY_PROBE_CAP")) : 40;
    std::unordered_set<u32> allowed;
    void load_probes() {
        const char* pf = getenv("TAK2_VERIFY_PROBES"); if (!pf) return;
        FILE* f = fopen(pf, "r"); if (!f) return; unsigned a, b; char ln[64];
        while (fgets(ln, sizeof ln, f)) if (sscanf(ln, "%x\t%x", &a, &b) == 2) probes[a].push_back(b);
        fclose(f);
    }
    void run_probes(std::vector<u32>& targets, Cpu& e) {
        int n = 0;
        for (u32 t : targets) {
            auto it = st.find(t); if (it == st.end()) continue;
            State& ts = *it->second;
            if (ts.enabled || ts.bad || ts.blocked || ts.pattempts >= pcap) continue;
            if (++n > 3) break;   // at most three probes per trigger call
            ts.pattempts++;
            if (allowed.empty()) { for (auto& kv : st) allowed.insert(kv.first); g_probe_allowed = &allowed; }
            probing = true;
            try { verify_once(ts, e, true); } catch (...) { }
            probing = false;
        }
    }

    HleRet verify_once(State& s, Cpu& e, bool sb) {
        s.calls++; if (sb) s.pcalls++; depth++; cur_entry = s.addr; g_verify_in_call = 1;
        struct Dg { int& d; ~Dg() { d--; g_verify_in_call = 0; } } dg{depth};
        const u32 sentinel = 0x80000004u, lr0 = e.lr, entry = s.addr;
        Ctx c0 = e.save(); u32 pc0 = e.pc; auto os0 = os.save();
        if (!tB.npg) { tB.init(mem.host(kVm), kVmSz, mem.host(kM1), kM1Sz); tA.init(mem.host(kVm), kVmSz, mem.host(kM1), kM1Sz); sBp.resize(kVmSz + kM1Sz); }
        struct sigaction sat = {}, old_segv_t, old_bus_t; sat.sa_sigaction = verify_fault; sat.sa_flags = SA_SIGINFO; sigemptyset(&sat.sa_mask);
        sigaction(SIGSEGV, &sat, &old_segv_t); sigaction(SIGBUS, &sat, &old_bus_t);   // page-fault tracking for both runs (the crash guard below re-installs the same handler)
        struct TrackRestore { struct sigaction a, b; ~TrackRestore() { sigaction(SIGSEGV, &a, nullptr); sigaction(SIGBUS, &b, nullptr); g_track = nullptr; } } track_restore{old_segv_t, old_bus_t};
        struct Freeze { OsHle& o; Freeze(OsHle& x) : o(x) { o.set_clock_freeze(true); } ~Freeze() { o.set_clock_freeze(false); } } freeze{os};   // identical clock for both runs
        g_track = &tB; tB.begin();
        // B: host version
        if (gx) gx->mute(true);
        struct ProbeFlag { bool on; ProbeFlag(bool b) : on(b) { if (on) { g_probe_active = 1; g_probe_aborted = 0; } } ~ProbeFlag() { if (on) { g_probe_active = 0; g_probe_aborted = 0; } } } probe_flag{sb};
        struct MuteOff { GxFifo* g; ~MuteOff() { if (g) g->mute(false); } } mute_off{gx};
        bool abortB = false;
        std::vector<GmCallRec> recH, recO; if (check_calls) gm_rec_begin(&recH);
        u32 rB = 0; double fB = 0; bool okB = true, blockedB = false;
        { static const bool vtr = getenv("TAK2_VERIFY_TRACE") != nullptr; if (vtr) { fprintf(stderr, "[vtrace] %08X\n", entry); fflush(stderr); } }
#ifdef VERIFY_SIGSAFE
        struct sigaction sa = {}, old_segv, old_bus, old_alrm; sa.sa_sigaction = verify_fault; sa.sa_flags = SA_SIGINFO; sigemptyset(&sa.sa_mask);
        static const bool noguard = getenv("TAK2_VERIFY_NOGUARD") != nullptr;   // debugging: let a faulting host version crash the process (TAK2_CRASHBT=1 prints the backtrace)
        if (!noguard) { sigaction(SIGSEGV, &sa, &old_segv); sigaction(SIGBUS, &sa, &old_bus); sigaction(SIGALRM, &sa, &old_alrm); }
        if (!noguard && sigsetjmp(g_verify_jmp, 1)) { okB = false;
            if (g_fault_sig) {   // name the fault: guest address (bad pointer into the guest window, or a host pointer used as one) and the host function it happened in
                char fb[200]; extern u8* gm_mem; long long off = (long long)((u8*)g_fault_addr - gm_mem); Dl_info di{}; const char* fn = (g_fault_pc && dladdr(g_fault_pc, &di) && di.dli_sname) ? di.dli_sname : "?";
                if (off >= -0x100000000LL && off < 0x100000000LL) snprintf(fb, sizeof fb, "host version crashed: signal %d, guest address %08X, in %s", g_fault_sig, (unsigned)(0x80000000u + (u32)off), fn);
                else snprintf(fb, sizeof fb, "host version crashed: signal %d, host address %p (not a guest address), in %s", g_fault_sig, g_fault_addr, fn);
                s.why = fb;
            } else s.why = "host version hung (no return within 10 s)";
            g_fault_sig = 0; g_fault_pc = nullptr; }
        else {
            g_verify_thread = pthread_self(); g_verify_armed = !noguard; if (!noguard) alarm(10);   // a host version that never returns (corrupt list, wrong loop bound) is a failed check, not a hung run
            try { HleRet r = s.host(e); rB = r.set ? r.value : e.r[3]; fB = e.f[1]; } catch (ProbeAbort&) { okB = false; abortB = true; } catch (VerifyBlocked&) { okB = false; blockedB = true; } catch (std::exception& ex) { okB = false; s.why = std::string("host threw: ") + ex.what(); }
        }
        alarm(0); g_verify_armed = 0; g_cpu_abort = 0; if (!noguard) { sigaction(SIGSEGV, &old_segv, nullptr); sigaction(SIGBUS, &old_bus, nullptr); sigaction(SIGALRM, &old_alrm, nullptr); }
#else
        try { HleRet r = s.host(e); rB = r.set ? r.value : e.r[3]; fB = e.f[1]; } catch (ProbeAbort&) { okB = false; abortB = true; } catch (VerifyBlocked&) { okB = false; blockedB = true; } catch (std::exception& ex) { okB = false; s.why = std::string("host threw: ") + ex.what(); }
#endif
        gm_rec_begin(nullptr);
        if (sb && g_probe_aborted) abortB = true;
        if (gx && !sb) gx->mute(false);   // a probe keeps the FIFO muted through the original too
        tB.end(); g_track = nullptr;
        for (u32 i : tB.pages) { u8* ps = tB.page_ptr(i); memcpy(&sBp[(size_t)i * tB.pg], ps, tB.pg); memcpy(ps, &tB.orig[(size_t)i * tB.pg], tB.pg); }   // keep the results of B, put the originals back
        e.load(c0); e.pc = pc0; os.restore(os0);
        if (sb && (blockedB || abortB)) { s.why.clear(); return HleRet{false, 0}; }   // probe: discarded (blocks / touches an OS hook)
        // the call switches guest threads (waits on a semaphore, sleeps, yields): it cannot be verified in this harness. Not a failure: recorded as
        // "blocked" (state file bad=2), the original runs from now on.
        if (blockedB) { s.blocked = true; s.why = "blocks (thread switch inside the call): unverifiable"; cpu.hle.erase(s.addr); e.switch_pending = true; e.switch_pc = s.addr; return HleRet{false, 0}; }   // re-enter the original at its entry (a plain hook return would skip the call)
        g_track = &tA; tA.begin();
        // A: original code, for real
        if (check_calls) rec_orig = &recO;
        bool done = false, abortA = false;
        if (sb) { g_probe_aborted = 0; try { done = run_original(s, e, 20000000ull); } catch (...) { abortA = true; } if (g_probe_aborted) abortA = true; } else done = run_original(s, e);
        tA.end(); g_track = nullptr;
        rec_orig = nullptr;
        // probe: whatever happens below, the original's effects are undone at the end (the game must not see a call it never made)
        struct Undo { bool on; DirtyTrack& t; Cpu& c; OsHle& o; Ctx& ctx; u32 pc; OsHle::Saved& os; ~Undo() { if (!on) return; for (u32 i : t.pages) memcpy(t.page_ptr(i), &t.orig[(size_t)i * t.pg], t.pg); c.load(ctx); c.pc = pc; o.restore(os); } } undo{sb, tA, e, os, c0, pc0, os0};
        if (sb && (abortA || last_blocked || !done)) { s.why.clear(); return HleRet{false, 0}; }   // the original itself faulted / blocked / ran away: no verdict
        if (last_blocked) {   // the original switched threads inside the call: undo its partial run and let the game interpret it normally
            for (u32 i : tA.pages) memcpy(tA.page_ptr(i), &tA.orig[(size_t)i * tA.pg], tA.pg);
            e.load(c0); e.pc = pc0; os.restore(os0);
            s.blocked = true; s.why = "blocks (thread switch inside the call): unverifiable"; cpu.hle.erase(s.addr); e.switch_pending = true; e.switch_pc = s.addr; return HleRet{false, 0};
        }
        if (!done) { s.bad = true; s.why = "original did not return"; return HleRet{false, 0}; }
        u32 rA = e.r[3]; double fA = e.f[1];
        // compare
        if (!okB) { s.bad = true; { char ab[200]; snprintf(ab, sizeof ab, " | call #%d args r3=%08X r4=%08X r5=%08X r6=%08X r7=%08X f1=%g f2=%g lr=%08X", s.calls, c0.r[3], c0.r[4], c0.r[5], c0.r[6], c0.r[7], c0.f[1], c0.f[2], c0.lr); s.why += ab; }   // the failing inputs, for the fixer
            if (sb) s.why = "probe: " + s.why; return HleRet{false, 0}; }
        u32 slo = c0.r[1] - 0x4000, shi = c0.r[1] + 8;
        size_t nd = 0; u32 first = 0;
        static const bool diffdump = getenv("TAK2_VERIFY_DIFFDUMP") != nullptr; std::vector<std::pair<u32, u32>> diffr; std::vector<std::string> diffv;   // TAK2_VERIFY_DIFFDUMP: print the differing ranges and both call lists of a failing call
        size_t nfn = 0;   // differing words that are float noise (see below)
        size_t nsn = 0;   // differing words that are stack addresses on both sides (see below)
        auto cmp = [&](u32 base, const u8* b, size_t n, size_t off) {
            const u8* a = mem.host(base);
            if (memcmp(a, b + off, n) == 0) return;
            for (size_t k = 0; k < n; k++) if (a[k] != b[off + k]) {
                u32 ad = base + (u32)k; if (ad >= slo && ad < shi) continue;
                if (ad >= 0x80002800u && ad < 0x80003000u) continue;   // the harness's scratch ring (gm_scratch: host string literals copied for guest callees); not game memory, excluded like it is for call arguments
                // float noise: the aligned word holds a normal float on both sides (1e-30 <= |x| <= 1e30, same sign) and the relative difference is
                // <= 1e-5 (fast-math reassociation in the original). Pointers and small integers never look like such floats. Counted in `fnoise`.
                size_t w = k & ~(size_t)3; u32 ua = (u32)a[w] << 24 | (u32)a[w + 1] << 16 | (u32)a[w + 2] << 8 | a[w + 3], ub = (u32)b[off + w] << 24 | (u32)b[off + w + 1] << 16 | (u32)b[off + w + 2] << 8 | b[off + w + 3];
                float fa, fb; memcpy(&fa, &ua, 4); memcpy(&fb, &ub, 4);
                if (std::isfinite(fa) && std::isfinite(fb) && std::fabs(fa) >= 1e-30f && std::fabs(fa) <= 1e30f && std::fabs(fb) >= 1e-30f && std::fabs(fb) <= 1e30f && (fa < 0) == (fb < 0) && std::fabs(fa - fb) <= 1e-5f * std::fabs(fb)) { nfn++; k = w + 3; continue; }
                // stack addresses (2026-10-06): both values point into the current stack window (the same window the call-argument check excludes). The host
                // version's locals live in guest-stack carve-outs, the original's in its own frame, so a local's address stored to RAM (`lbl_80406308 = &w`,
                // the display-list writer) differs by construction. Counted in `snoise`; a pointer anywhere else still counts.
                if (ua >= c0.r[1] - 0x20000 && ua < c0.r[1] + 0x2000 && ub >= c0.r[1] - 0x20000 && ub < c0.r[1] + 0x2000) { nsn++; k = w + 3; continue; }
                if (!nd) first = ad; nd++;
                if (diffdump && (diffr.empty() || ad > diffr.back().second + 16)) { if (diffr.size() < 24) diffr.push_back({ad, ad}); } else if (diffdump && ad > diffr.back().second) diffr.back().second = ad;
                if (diffdump && diffr.size() <= 24 && (diffr.back().first == ad)) { char h[80]; snprintf(h, sizeof h, "orig %02X%02X%02X%02X host %02X%02X%02X%02X", a[w], a[w+1], a[w+2], a[w+3], b[off+w], b[off+w+1], b[off+w+2], b[off+w+3]); diffv.push_back(h); }
            }
        };
        {   // pages touched by either run: the content B left vs what A left (a page only A wrote is compared with its original, which is what B left there)
            std::vector<u8> inB(tB.npg, 0); for (u32 i : tB.pages) inB[i] = 1;
            std::vector<u32> all(tB.pages); for (u32 i : tA.pages) if (!inB[i]) all.push_back(i);
            for (u32 i : all) { size_t off = (size_t)i * tB.pg; u32 base = off < kVmSz ? kVm + (u32)off : kM1 + (u32)(off - kVmSz); cmp(base, inB[i] ? sBp.data() : tA.orig.data(), tB.pg, off); }
        }
        // return value. A void host function leaves r3 as it was at entry; if the original changed r3 (e.g. a tail call that returns the callee's result) a caller
        // written in assembly could rely on it, so that counts as a difference. Floats are compared bit for bit (f1 is only meaningful for float returns, so it is
        // compared only when the host handler claims one).
        bool retdiff = s.kind == 1 && rA != rB;   // kind: 0 void (r3/f1 are junk the source never uses), 1 int/pointer, 2 float
        u32 vsite = 0; int vread = s.kind == 0 ? result_read_at(c0.lr, c0.r[1], &vsite) : 0;   // ... unless the code the call returns to reads them (build/port/ret_reads.tsv, up the back chain)
        bool voiddiff = (vread & 1 && rA != rB) || (vread & 2 && memcmp(&fA, &fB, sizeof fA) != 0 && !(std::isnan(fA) && std::isnan(fB)));
        bool fret_noise = false;
        if (s.kind == 2 && (std::isnan(fA) != std::isnan(fB) || (!std::isnan(fA) && fA != fB))) {
            // the same tolerance as float arguments and RAM floats (2026-10-06): both finite, |x| in 1e-30..1e30, same sign, relative difference <= 1e-5
            // (fused vs unfused multiply-add on the host); counted in `fnoise`, anything else is a difference
            if (std::isfinite(fA) && std::isfinite(fB) && std::fabs(fA) >= 1e-30 && std::fabs(fA) <= 1e30 && std::fabs(fB) >= 1e-30 && std::fabs(fB) <= 1e30 && (fA < 0) == (fB < 0) && std::fabs(fA - fB) <= 1e-5 * std::fabs(fB)) fret_noise = true;
            else retdiff = true;
        }
        std::string calldiff;
        if (check_calls) {   // the direct callee calls must match: same targets in the same order, same register arguments (stack/scratch pointers excluded: those differ by design); also computed when RAM differs, so the report names the call difference that usually explains it
            auto skipv = [&](u32 v) { return (v >= slo - 0x2000 && v < shi + 0x400) || (v >= 0x80002800u && v < 0x80003000u) || (v >= c0.r[1] - 0x20000 && v < c0.r[1] + 0x2000); };
            char b[200];
            if (recH.size() != recO.size()) {
                // Different call counts with identical RAM and result: ProDG inlined a callee the host build calls (or the other way round). Harmless when
                // every callee that differs is a plain game function (its effects are in RAM, which matched); an HLE stub or SDK function could have
                // host-side effects (sound, disc, card) that RAM does not show, so those still fail. Counted in `inlined` and written to the state file.
                std::multiset<u32> ta, tb; for (auto& x : recO) ta.insert(x.target); for (auto& x : recH) tb.insert(x.target);
                std::vector<u32> diff; std::set_symmetric_difference(ta.begin(), ta.end(), tb.begin(), tb.end(), std::back_inserter(diff));
                bool harmless = !diff.empty();
                for (u32 t : diff) if (!pure_libc().count(t) && (cpu.hle.count(t) || !((t >= 0x800034A0u && t < 0x80188000u) || (t >= 0x80188000u && t < 0x801AA348u) || (t >= 0x801AA348u && t < 0x8030B54Cu)))) harmless = false;   // game code (0x800034A0-0x80188000, 0x801AA348-0x8030B54C) and the C library between them (0x80188000-0x801AA348: libc/libm, no hardware access), none of them hooked by the OS layer   // pure C-library routines (mem*/str*/math, 2026-10-06): the host runs its own, the effect is entirely in RAM/result, which matched
                if (harmless) { if (nd == 0 && !retdiff) s.inlined++; }
                else { snprintf(b, sizeof b, "callee call count differs (orig %zu, host %zu)", recO.size(), recH.size()); calldiff = b; }
            }
            else for (size_t k = 0; k < recH.size() && calldiff.empty(); k++) {
                auto& h = recH[k]; auto& o = recO[k];
                if (h.target != o.target) { snprintf(b, sizeof b, "call #%zu target orig %08X host %08X", k, o.target, h.target); calldiff = b; break; }
                const int rm = callee_reads(h.target, h.ni, h.nf);   // the argument registers the callee reads (original asm), else the declared ones
                for (int j = 0; j < 8; j++) if ((rm >> j & 1) && h.ints[j] != o.ints[j] && !skipv(h.ints[j]) && !skipv(o.ints[j])) { snprintf(b, sizeof b, "call #%zu to %08X arg r%d orig %08X host %08X", k, h.target, 3 + j, o.ints[j], h.ints[j]); calldiff = b; break; }
                for (int j = 0; j < 8 && calldiff.empty(); j++) if ((rm >> (8 + j) & 1) && memcmp(&h.fl[j], &o.fl[j], 8) != 0 && !(std::isnan(h.fl[j]) && std::isnan(o.fl[j])) && !(std::fabs(h.fl[j] - o.fl[j]) <= 1e-6 + 1e-5 * std::fabs(o.fl[j]))) { snprintf(b, sizeof b, "call #%zu to %08X float arg f%d orig %g host %g", k, h.target, 1 + j, o.fl[j], h.fl[j]); calldiff = b; }
            }
        }
        char argb[160]; snprintf(argb, sizeof argb, " | args r3=%08X r4=%08X r5=%08X r6=%08X r7=%08X f1=%g f2=%g", c0.r[3], c0.r[4], c0.r[5], c0.r[6], c0.r[7], c0.f[1], c0.f[2]);   // the failing call's inputs, for the fixer
        if (diffdump && (nd || !calldiff.empty())) {
            fprintf(stderr, "[diffdump] fn %08X call #%d: %zu bytes differ in %zu ranges\n", s.addr, s.calls, nd, diffr.size());
            for (size_t q = 0; q < diffr.size(); q++) fprintf(stderr, "[diffdump]   %08X..%08X %s\n", diffr[q].first, diffr[q].second, q < diffv.size() ? diffv[q].c_str() : "");
            for (auto& x : recO) fprintf(stderr, "[diffdump]   orig call %08X r3-r10 %08X %08X %08X %08X %08X %08X %08X %08X f1-f8 %g %g %g %g %g %g %g %g\n", x.target, x.ints[0], x.ints[1], x.ints[2], x.ints[3], x.ints[4], x.ints[5], x.ints[6], x.ints[7], x.fl[0], x.fl[1], x.fl[2], x.fl[3], x.fl[4], x.fl[5], x.fl[6], x.fl[7]);
            for (auto& x : recH) fprintf(stderr, "[diffdump]   host call %08X r3-r10 %08X %08X %08X %08X %08X %08X %08X %08X f1-f8 %g %g %g %g %g %g %g %g\n", x.target, x.ints[0], x.ints[1], x.ints[2], x.ints[3], x.ints[4], x.ints[5], x.ints[6], x.ints[7], x.fl[0], x.fl[1], x.fl[2], x.fl[3], x.fl[4], x.fl[5], x.fl[6], x.fl[7]);
        }
        if (voiddiff && calldiff.empty()) { char vb[200]; if (vread & 1) snprintf(vb, sizeof vb, "declared void, but the caller reads the result at %08X: r3 orig %08X host %08X", vsite, rA, rB); else snprintf(vb, sizeof vb, "declared void, but the caller reads the result at %08X: f1 orig %.9g host %.9g", vsite, fA, fB); calldiff = vb; }
        if (nd == 0 && !retdiff && calldiff.empty()) { if (nfn || fret_noise) s.fnoise++; if (nsn) s.snoise++; if (sb) s.ppasses++; if (++s.passes >= need) s.enabled = true; }
        else if (nd == 0 && !retdiff) { s.bad = true; s.why = calldiff + argb; }
        else { s.bad = true; char b[160]; if (s.kind == 2) snprintf(b, sizeof b, "%zu bytes differ (first %08X); f1 orig %.9g host %.9g", nd, first, fA, fB); else snprintf(b, sizeof b, "%zu bytes differ (first %08X); r3 orig %08X host %08X", nd, first, rA, rB); s.why = std::string(b) + (calldiff.empty() ? "" : "; " + calldiff) + argb; }
        if (sb && s.bad) s.why = "probe: " + s.why;
        return HleRet{false, 0};
    }

    void report(const char* path) {
        if (const char* rp = getenv("TAK2_VERIFY_REPORT")) path = rp;   // per-run report (concurrent runs used to overwrite one file)
        if (const char* rf = getenv("TAK2_VERIFY_REACH")) if (FILE* g = fopen(rf, "w")) { for (auto& kv : st) if (kv.second->run_calls) fprintf(g, "%08X\t%d\n", kv.first, kv.second->run_calls); fclose(g); }
        FILE* f = fopen(path, "w"); if (!f) return;
        int en = 0, bad = 0, un = 0;
        for (auto& kv : st) {
            auto& s = *kv.second;
            const char* k = s.enabled ? "enabled" : s.bad ? "FAILED" : s.blocked ? "blocked" : s.calls ? "partial" : "never-called";
            if (s.enabled) en++; else if (s.bad) bad++; else un++;
            fprintf(f, "%08X\t%s\t%d calls\t%d passes\t%s%s%s%s\n", s.addr, k, s.calls, s.passes, s.why.c_str(), s.inlined && !s.bad ? (" [" + std::to_string(s.inlined) + " passes with a harmless call-count difference (inlining)]").c_str() : "", s.fnoise && !s.bad ? (" [" + std::to_string(s.fnoise) + " passes with float noise in RAM only]").c_str() : "", s.snoise && !s.bad ? (" [" + std::to_string(s.snoise) + " passes with stack-address differences in RAM only]" + (s.ppasses ? " [" + std::to_string(s.ppasses) + " probe-driven passes]" : std::string())).c_str() : (s.ppasses && !s.bad ? (" [" + std::to_string(s.ppasses) + " probe-driven passes]").c_str() : ""));
        }
        fclose(f);
        save_state(); save_pstate();
        if (const char* pa = getenv("TAK2_VERIFY_PROBE_ABORTS")) if (FILE* g = fopen(pa, "w")) { for (auto& kv : g_probe_abort_hooks) fprintf(g, "%08X\t%llu\n", kv.first, (unsigned long long)kv.second); fclose(g); }
        if (FILE* g = fopen(getenv("TAK2_VERIFY_ENABLED_OUT") ? getenv("TAK2_VERIFY_ENABLED_OUT") : "build/port/verify_enabled.txt", "w")) { for (auto& kv : st) if (kv.second->enabled) fprintf(g, "%08X\n", kv.second->addr); fclose(g); }
        fprintf(stderr, "override verification: %d enabled, %d failed, %d not exercised enough (see %s)\n", en, bad, un, path);
    }
};
