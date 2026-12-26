// ppc.h - PowerPC 750CL (Gekko) interpreter. Behavioural twin of tools/port/dolemu.py: same instruction coverage, same
// rounding (double arithmetic, single results rounded to f32), same call recording, same HLE hook protocol. No MMU, no
// exceptions/interrupts; `sc`, `rfi` and unimplemented opcodes throw Halt.
#pragma once
#include "guest_mem.h"
#include <cmath>
#include <map>
#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <exception>
// probe mode (runtime/src/verify.h): while g_probe_active, entering any HLE hook that is not in g_probe_allowed (OS/SDK functions with host-side
// effects) throws ProbeAbort, so a sandboxed probe can never touch the disc, audio, card or threads
extern volatile int g_probe_active; extern volatile int g_probe_aborted; extern std::unordered_map<uint32_t, uint64_t> g_probe_abort_hooks;   // which OS hooks discarded probes
extern const std::unordered_set<uint32_t>* g_probe_allowed;
struct ProbeAbort : std::exception { const char* what() const noexcept override { return "probe aborted (OS/SDK hook)"; } };

struct Cpu;
struct Ctx {
    u32 r[32]; double f[32]; double f1[32]; u32 cr, xer, lr, ctr;
};
// HLE entry: runs when pc reaches a registered address; the interpreter then returns to LR unless the handler redirects (switch_pc)
struct HleRet { bool set; u32 value; };
typedef std::function<HleRet(Cpu&)> HleFn;

struct CallRec { u32 target, caller; u8 kind; u64 step; };   // kind: 0 bl, 1 blrl, 2 bctrl, 3 tail, 4 tail-ind

typedef void (*AotFn)(Cpu&);   // ahead-of-time translated guest function (tools/port/aot.py); returns when the guest function returns (or aot_div is set)

struct Cpu {
    GuestMem& mem;
    // the members that translated code uses all the time come first: near the start of the object they take shorter instructions
    u64 steps = 0;
    u64 next_poll = 0x10000;         // the interpreter and translated code call poll() when steps reaches this
    AotFn* aot_near = nullptr;       // the translated functions by their number in the list, for calls whose target is known; null: take the long way (link_aot)
    u32 cr = 0, xer = 0, lr = 0, ctr = 0;
    u32 pc = 0;
    bool aot_div = false;            // set by translated code that handed control back to the interpreter: pc says where to continue
    u32 r[32] = {}; double f[32] = {}; double f1[32] = {};
    u32 msr = 0x2000;
    std::map<u32, u32> spr;
    std::function<u64()> tb_hook;     // guest time base (mftb); null = steps * 4

    std::unordered_map<u32, HleFn> hle;
    std::vector<u8> hle_mask;           // bit per instruction slot of .text for a cheap "is this a hooked address" test
    std::vector<u8> hle_set;            // the same for the slots that ever had an entry in `hle` (hle_mask also marks the translated functions)
    u32 mask_lo = 0, mask_hi = 0;
    bool switch_pending = false; u32 switch_pc = 0; u32 hle_skip = 0;   // hle_skip: the next dispatch at this pc interprets the original instead of calling the hook (once)   // set by an HLE handler that replaced the running context
    u32 sentinel_stop = 0xffffffffu;

    // function table for tail-call detection (sorted starts + sizes)
    std::vector<u32> fstarts; std::unordered_map<u32, u32> fsize;
    bool record_calls = true;
    std::vector<CallRec> calls;
    std::function<void(u32 target, u32 caller, int kind)> call_hook;

    // ---- ahead-of-time translated functions (runtime/aot/*.cpp) ----
    std::vector<AotFn> aot_tab;      // indexed by (addr - mask_lo) / 4
    std::vector<AotFn> aot_list; std::vector<u32> aot_addr;   // behind aot_near, in the order of set_aot
    void set_aot(u32 addr, AotFn fn);
    void link_aot();                 // before a run: lets aot_near go straight to the functions that nothing replaces; with a call hook every call goes the long way
    // translated-code services: all return true when the caller must unwind (control was diverted to the interpreter at c.pc)
    inline bool aot_tick(u32 pc_here) {
        return __builtin_expect(steps >= next_poll, 0) && poll_now(pc_here);
    }
    [[gnu::cold, gnu::noinline]] bool poll_now(u32 pc_here);
    inline bool aot_bl(u32 number, u32 target, u32 ret, u32 site) {   // bl to the translated function `number`
        if (AotFn fn = aot_near[number]; __builtin_expect(fn != nullptr, 1)) { lr = ret; fn(*this); return aot_div; }
        return aot_call(target, ret, site, 0);
    }
    bool aot_call(u32 target, u32 ret, u32 site, int kind);   // bl / blrl / bctrl: sets lr = ret and runs the callee to completion
    bool aot_tail(u32 target, u32 site);                      // tail jump to another function: the callee returns to our caller
    inline bool bc_ok(u32 bo, u32 bi) {
        if (!(bo & 4)) ctr--;
        return ((bo & 4) || ((ctr != 0) ^ ((bo >> 1) & 1))) && ((bo & 16) || (crbit(bi) == (bool)((bo >> 3) & 1)));
    }

    explicit Cpu(GuestMem& m) : mem(m) {}
    void set_hle(u32 addr, HleFn fn);
    u32 func_of(u32 pc) const;
    Ctx save() const; void load(const Ctx& c);
    // run until steps >= max_steps, or pc == stop_pc. returns true if stopped at stop_pc
    bool run(u64 max_steps, u32 stop_pc = 0xffffffffu);
    // call guest function addr(args...) to completion on the current context (used for callbacks); returns r3
    u32 call_func(u32 addr, std::initializer_list<u32> args, u64 max_steps = 2000000);
    // same, with integer and float argument registers; returns r3 and f1
    void call_with(u32 addr, const u32* ii, int ni, const double* ff, int nf, u32* r3, double* f1ret, u64 max_steps = 2000000);
    std::function<void()> poll;   // called every 65536 instructions when set (interrupt-like delivery for guest spin loops)
    bool stop_flag = false;      // set from a hook to leave run() at the next instruction boundary
    const u32* call_ov = nullptr; int call_nov = 0;   // call_with: overflow argument words for the next call (gm_call_ov), replacing ii[8..]
    int call_cr1 = -1;           // call_with: 1 sets / 0 clears CR1 EQ for the next call (variadic callees), -1 leaves CR alone

    void exec(u32 i, u32 pc);   // all non-branch instructions (ppc_exec.h)
public:
    void op31(u32 i, u32 pc);
    void fp(u32 i, u32 op, u32 pc);
    void ps(u32 i, u32 op, u32 pc);
    inline void note_call(u32 target, u32 caller, int kind) {
        if (call_hook) call_hook(target, caller, kind);
        if (record_calls) calls.push_back({target, caller, (u8)kind, steps});
    }
    void setcr0(u32 v);
    void setcrf(int fld, bool lt, bool gt, bool eq, bool so);
    inline bool crbit(int b) const { return (cr >> (31 - b)) & 1; }
    inline void crset(int b, bool v) { u32 m = 1u << (31 - b); cr = v ? (cr | m) : (cr & ~m); }
    u32 qload_gqr(int idx) { auto it = spr.find(912 + idx); return it == spr.end() ? 0 : it->second; }
    void qload(u32 ea, u32 gqr, bool w, double out[2]);
    void qstore(u32 ea, u32 gqr, bool w, double v0, double v1);
};
