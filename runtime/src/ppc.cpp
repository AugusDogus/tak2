#include <exception>
#include <stdexcept>
#include "ppc_exec.h"

void Cpu::set_hle(u32 addr, HleFn fn) {
    hle[addr] = std::move(fn);
    if (!aot_list.empty()) if (auto it = std::find(aot_addr.begin(), aot_addr.end(), addr); it != aot_addr.end()) aot_list[it - aot_addr.begin()] = nullptr;
    if (mask_hi == 0) { mask_lo = 0x80000000u; mask_hi = 0x80000000u + 0x03a00000u; hle_mask.assign((mask_hi - mask_lo) / 4 / 8 + 1, 0); }
    if (hle_set.empty()) hle_set.assign(hle_mask.size(), 0);
    if (addr >= mask_lo && addr < mask_hi) { u32 s = (addr - mask_lo) >> 2; hle_mask[s >> 3] |= 1u << (s & 7); hle_set[s >> 3] |= 1u << (s & 7); }
}

void Cpu::set_aot(u32 addr, AotFn fn) {
    if (mask_hi == 0) { mask_lo = 0x80000000u; mask_hi = 0x80000000u + 0x03a00000u; hle_mask.assign((mask_hi - mask_lo) / 4 / 8 + 1, 0); }
    if (addr < mask_lo || addr >= mask_hi) return;
    aot_addr.push_back(addr); aot_list.push_back(nullptr); aot_near = aot_list.data();
    if (aot_tab.empty()) aot_tab.assign((mask_hi - mask_lo) / 4, nullptr);
    u32 s = (addr - mask_lo) >> 2; aot_tab[s] = fn; hle_mask[s >> 3] |= 1u << (s & 7);   // the run loop's "hooked address" test also finds translated entries
}

void Cpu::link_aot() {
    const bool direct = !call_hook && !record_calls;
    for (size_t i = 0; i < aot_addr.size(); i++) aot_list[i] = direct && !hle.count(aot_addr[i]) ? aot_tab[(aot_addr[i] - mask_lo) >> 2] : nullptr;
}

bool Cpu::poll_now(u32 pc_here) {
    next_poll = (steps | 0xFFFF) + 1; if (poll) poll();
    if (!stop_flag) return false;
    pc = pc_here; aot_div = true; return true;
}

volatile int g_exec_mode = 0;   // profiling: 0 interpreter, 1 HLE / host-native override, 2 ahead-of-time translated code
struct ModeGuard { int prev; explicit ModeGuard(int m) : prev(g_exec_mode) { g_exec_mode = m; } ~ModeGuard() { g_exec_mode = prev; } };
bool Cpu::aot_call(u32 target, u32 ret, u32 site, int kind) {
    lr = ret;
    if (call_hook || record_calls) note_call(target, site, kind);
    return aot_tail(target, site) ? true : false;
}

bool Cpu::aot_tail(u32 target, u32 site) {
    u32 ret = lr & ~3u;
    if (target - mask_lo < mask_hi - mask_lo) {
        u32 s = (target - mask_lo) >> 2;
        if (hle_set.empty() || !(hle_set[s >> 3] & (1u << (s & 7))) || !hle.count(target)) {
            if (AotFn fn = aot_tab.empty() ? nullptr : aot_tab[s]) { aot_div = false; fn(*this); return aot_div; }
        }
    }
    pc = target;
    if (run(~0ull, ret)) return false;     // the callee (interpreted or an HLE handler) returned to `ret`
    aot_div = true; return true;           // run() stopped early (stop_flag): pc says where
}

u32 Cpu::func_of(u32 p) const {
    auto it = std::upper_bound(fstarts.begin(), fstarts.end(), p);
    return it == fstarts.begin() ? 0 : *(it - 1);
}

Ctx Cpu::save() const {
    Ctx c; memcpy(c.r, r, sizeof r); memcpy(c.f, f, sizeof f); memcpy(c.f1, f1, sizeof f1);
    c.cr = cr; c.xer = xer; c.lr = lr; c.ctr = ctr; return c;
}
void Cpu::load(const Ctx& c) {
    memcpy(r, c.r, sizeof r); memcpy(f, c.f, sizeof f); memcpy(f1, c.f1, sizeof f1);
    cr = c.cr; xer = c.xer; lr = c.lr; ctr = c.ctr;
}

u32 Cpu::call_func(u32 addr, std::initializer_list<u32> args, u64 max_steps) {
    Ctx sv = save(); u32 svpc = pc;
    const u32 sentinel = 0x80000004u;
    int k = 3; for (u32 a : args) r[k++] = a;
    r[1] = (r[1] - 0x100) & ~15u;
    lr = sentinel;
    pc = addr;
    run(steps + max_steps, sentinel);
    u32 ret = r[3];
    load(sv); pc = svpc;
    return ret;
}

void Cpu::call_with(u32 addr, const u32* ii, int ni, const double* ff, int nf, u32* r3, double* f1ret, u64 max_steps) {
    Ctx sv = save(); u32 svpc = pc;
    const u32 sentinel = 0x80000004u;
    for (int k = 0; k < ni && k < 8; k++) r[3 + k] = ii[k];
    for (int k = 0; k < nf && k < 8; k++) f[1 + k] = ff[k];
    r[1] = (r[1] - 0x100) & ~15u;
    for (int k = 8; k < ni && k < 16; k++) mem.wr32(r[1] + 8 + 4 * (k - 8), ii[k]);   // EABI: integer arguments beyond r10 live at 8(r1)...
    if (call_ov) { for (int k = 0; k < call_nov; k++) mem.wr32(r[1] + 8 + 4 * k, call_ov[k]); call_ov = nullptr; call_nov = 0; }   // mixed int/float overflow in argument order (gm_call_ov)
    if (call_cr1 >= 0) { cr = (cr & ~0x02000000u) | (call_cr1 ? 0x02000000u : 0); call_cr1 = -1; }
    lr = sentinel; pc = addr;
    bool returned = run(steps + max_steps, sentinel);
    if (!returned && !stop_flag) { static int warned = 0; if (warned++ < 20) fprintf(stderr, "[call_with] %08X did not return within %llu instructions: the rest of the call was ABANDONED (pc %08X)\n", addr, (unsigned long long)max_steps, pc); }
    if (r3) *r3 = r[3];
    if (f1ret) *f1ret = f[1];
    load(sv); pc = svpc;
}

volatile int g_cpu_abort = 0;
volatile int g_probe_active = 0; volatile int g_probe_aborted = 0; std::unordered_map<uint32_t, uint64_t> g_probe_abort_hooks; const std::unordered_set<uint32_t>* g_probe_allowed = nullptr;
volatile int g_verify_in_call = 0;   // see os_hle.h   // set by the verifier's watchdog (SIGALRM): the running guest/host mix throws at the next hook dispatch or poll
bool Cpu::run(u64 max_steps, u32 stop_pc) {
    while (steps < max_steps && !stop_flag) {
        if (pc == stop_pc) return true;
        bool hooked = false;
        if (pc - mask_lo < mask_hi - mask_lo) { u32 s = (pc - mask_lo) >> 2; hooked = hle_mask[s >> 3] & (1u << (s & 7)); }
        else if ((pc & 0xfffffff0u) == 0x80000000u) hooked = !hle.empty();
        if (hooked) {
            if (__builtin_expect(g_cpu_abort, 0)) { g_cpu_abort = 0; throw std::runtime_error("verify watchdog: no return in time"); }
            auto it = hle.find(pc);
            if (pc == hle_skip) { hle_skip = 0; it = hle.end(); }   // interpret the original this once
            if (it != hle.end() && g_probe_active && (!g_probe_allowed || !g_probe_allowed->count(pc))) {
                // a probe reached an OS/SDK hook: never run it (host-side effects). No exception (unwinding through host destructors that call guest code
                // ends in std::terminate); mark the probe aborted, return 0 and let both runs finish: the verifier discards the probe and undoes everything
                if (!g_probe_aborted) g_probe_abort_hooks[pc]++;   // the first hook that discarded this probe
                g_probe_aborted = 1; pc = lr & ~3u; r[3] = 0; continue;
            }
            if (it != hle.end()) {
                switch_pending = false;
                HleRet rr; { ModeGuard mg(1); rr = it->second(*this); }
                if (switch_pending) { pc = switch_pc; switch_pending = false; continue; }
                if (rr.set) r[3] = rr.value;
                pc = lr & ~3u;
                continue;
            }
            if (!aot_tab.empty()) {
                if (AotFn fn = aot_tab[(pc - mask_lo) >> 2]) {   // ahead-of-time translated function entered from the interpreter
                    aot_div = false; { ModeGuard mg(2); fn(*this); }
                    if (aot_div) { aot_div = false; continue; }
                    pc = lr & ~3u; continue;
                }
            }
        }
        u32 i = mem.rd32(pc);
        steps++;
        if (steps >= next_poll) { next_poll = (steps | 0xFFFF) + 1; if (g_cpu_abort) { g_cpu_abort = 0; throw std::runtime_error("verify watchdog: no return in time"); } if (poll) poll(); }
        u32 op = i >> 26;
        u32 npc = pc + 4;
        u32 rd = (i >> 21) & 31, ra = (i >> 16) & 31, rb = (i >> 11) & 31;
        switch (op) {
        case 18: {
            s32 li = (s32)(i & 0x03fffffc); if (li & 0x02000000) li -= 0x04000000;
            u32 tgt = ((i & 2) ? 0 : pc) + (u32)li;
            if (i & 1) { lr = npc; note_call(tgt, pc, 0); }
            else if (record_calls || call_hook) {
                u32 cur = func_of(pc);
                if (cur != tgt && std::binary_search(fstarts.begin(), fstarts.end(), tgt)) {
                    auto fs = fsize.find(cur);
                    u32 sz = fs == fsize.end() ? 0 : fs->second;
                    if (!(cur <= tgt && tgt < cur + sz)) note_call(tgt, pc, 3);
                }
            }
            npc = tgt; break;
        }
        case 16: {
            u32 bo = rd, bi = ra;
            if (!(bo & 4)) ctr--;
            bool ok = ((bo & 4) || ((ctr != 0) ^ ((bo >> 1) & 1))) && ((bo & 16) || (crbit(bi) == (bool)((bo >> 3) & 1)));
            if (i & 1) lr = npc;
            if (ok) { s32 d = (s32)(i & 0xfffc); if (d & 0x8000) d -= 0x10000; npc = ((i & 2) ? 0 : pc) + (u32)d; }
            break;
        }
        case 19: {
            u32 xo = (i >> 1) & 0x3ff;
            if (xo == 16 || xo == 528) {
                u32 bo = rd, bi = ra;
                if (xo == 16 && !(bo & 4)) ctr--;
                bool ok = ((bo & 4) || ((ctr != 0) ^ ((bo >> 1) & 1))) && ((bo & 16) || (crbit(bi) == (bool)((bo >> 3) & 1)));
                if (ok) {
                    u32 tgt = (xo == 16 ? lr : ctr) & ~3u;
                    if (i & 1) { lr = npc; note_call(tgt, pc, xo == 16 ? 1 : 2); }
                    else if (xo != 16 && (record_calls || call_hook) && std::binary_search(fstarts.begin(), fstarts.end(), tgt)) note_call(tgt, pc, 4);
                    npc = tgt;
                }
            } else exec(i, pc);
            break;
        }
        default: exec(i, pc); break;
        }
        pc = npc;
    }
    return pc == stop_pc;
}
