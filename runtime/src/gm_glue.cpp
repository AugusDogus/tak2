// gm_glue.cpp - binds the guest-memory shim (tools/port/gmtest/gm.h) used by host-built decompiled functions to the runtime:
// guest memory base pointer, and gm_call() = "call this guest address" (interpreted code, an HLE stub, or another override).
#define GM_STR_GUEST_STRONG   // the real gm_str_guest is defined below (gm.h has a weak fallback for offline harnesses)
#include "gm.h"
#include "ppc.h"
#include "gm_rec.h"
#include <mutex>
#include <unordered_map>
#include <cstring>

u8* gm_mem = nullptr;
static Cpu* g_cpu = nullptr;

void gm_bind(Cpu& cpu, GuestMem& mem) { g_cpu = &cpu; gm_mem = mem.host(0x80000000u); }

// ---- trampolines (include/port/host_abi.h): guest addresses that run host functions. The pool lives in the unused part of the OS low-memory area. ----
namespace {
constexpr u32 kTrampBase = 0x80002000u, kTrampSlots = 256;   // 0x80002000-0x80002800
constexpr u32 kScratchBase = 0x80002800u, kScratchSize = 0x800;   // 0x80002800-0x80003000: ring for string literals handed to guest code
u32 g_scratch_pos = 0;
struct Tramp { GmHostFn fn; void* ctx; };
Tramp g_tramps[kTrampSlots];
u32 g_ntramps = 0;
}
extern "C" uint32_t gm_tramp_register(GmHostFn fn, void* ctx) {
    for (u32 i = 0; i < g_ntramps; i++) if (g_tramps[i].fn == fn && g_tramps[i].ctx == ctx) return kTrampBase + 8 * i;
    if (g_ntramps == kTrampSlots) return 0;
    u32 slot = g_ntramps++;
    g_tramps[slot] = {fn, ctx};
    u32 addr = kTrampBase + 8 * slot;
    g_cpu->set_hle(addr, [slot](Cpu& e) -> HleRet {
        u32 ii[16]; double ff[8];
        for (int k = 0; k < 8; k++) { ii[k] = e.r[3 + k]; ff[k] = e.f[1 + k]; ii[8 + k] = e.mem.rd32(e.r[1] + 8 + 4 * k); }
        GmRet r = g_tramps[slot].fn(g_tramps[slot].ctx, ii, ff);
        e.f[1] = r.f1;
        return HleRet{true, r.r3};
    });
    return addr;
}

static std::vector<GmCallRec>* g_rec = nullptr; static int g_rec_depth = 0; static u32 g_last_r3 = 0; static bool g_last_any = false;
void gm_last_reset() { g_last_any = false; }
u32 gm_last_r3(bool* any) { *any = g_last_any; return g_last_r3; }
void gm_rec_begin(std::vector<GmCallRec>* v) { g_rec = v; g_rec_depth = 0; }
extern "C" int g_gm_want_ret = 0; int g_gm_cur_want = 0;   // the host caller of the current gm_call uses its result (gm.h typed calls)
extern "C" GmRet gm_call(u32 target, const u32* ints, int ni, const double* fl, int nf) {
    int want = g_gm_want_ret; g_gm_want_ret = 0; int saved_want = g_gm_cur_want; g_gm_cur_want = want; struct RW { int v; ~RW() { g_gm_cur_want = v; } } rw{saved_want};
    u32 r3 = 0; double f1 = 0;
    if (g_rec && g_rec_depth == 0) { GmCallRec r{}; r.target = target; r.ni = ni > 8 ? 8 : ni; r.nf = nf > 8 ? 8 : nf; for (int k = 0; k < 8; k++) r.ints[k] = k < r.ni ? ints[k] : g_cpu->r[3 + k]; for (int k = 0; k < 8; k++) r.fl[k] = k < r.nf ? fl[k] : g_cpu->f[1 + k]; g_rec->push_back(r); }   // registers beyond the declared ones: what call_with leaves there (the callee may read them)
    g_rec_depth++;
    g_cpu->call_with(target, ints, ni, fl, nf, &r3, &f1, ~0ull >> 2);   // no instruction budget: a native caller's guest callee runs to completion like a `bl` (the 2M default abandoned the card save mid-way when a native virtual called the save routine: half-written save, world index left at 99, 2026-10-06)
    g_rec_depth--;
    if (g_rec_depth == 0) { g_last_r3 = r3; g_last_any = true; }
    return GmRet{r3, f1};
}

extern "C" GmRet gm_call_ov(u32 target, const u32* ints, int ni, const double* fl, int nf, const u32* ov, int nov) { g_cpu->call_ov = ov; g_cpu->call_nov = nov; return gm_call(target, ints, ni > 8 ? 8 : ni, fl, nf > 8 ? 8 : nf); }
extern "C" GmRet gm_call_va(u32 target, const u32* ints, int ni, const double* fl, int nf) { g_cpu->call_cr1 = nf > 0 ? 1 : 0; return gm_call(target, ints, ni, fl, nf); }

// String literals of host-built units: the address of the identical string in the game's .rodata (4-byte aligned, preceded by a NUL or the section
// start, exactly as the compiler placed literals), cached per literal; a scratch-ring copy when the text is not there (a literal the port added).
extern "C" void* gm_scratch(size_t n);
extern "C" const char* gm_str_guest(const char* s) {
    static std::mutex mu; static std::unordered_map<const char*, const char*> cache;
    { std::lock_guard<std::mutex> lk(mu); auto it = cache.find(s); if (it != cache.end()) return it->second; }
    const u32 lo = 0x80344B40u, hi = 0x80390900u;   // main.dol .rodata
    size_t n = strlen(s) + 1; const char* found = nullptr;
    const char* base = (const char*)gm_mem + (lo - 0x80000000u); size_t len = hi - lo;
    for (size_t off = 0; off + n <= len && !found; off += 4)
        if ((off == 0 || base[off - 1] == 0) && memcmp(base + off, s, n) == 0) found = base + off;
    const char* r = found;
    if (!r) { char* d = (char*)gm_scratch(n); memcpy(d, s, n); r = d; }
    if (found) { std::lock_guard<std::mutex> lk(mu); cache[s] = r; }   // scratch copies are not cached (the ring is reused)
    return r;
}

extern "C" void* gm_scratch(size_t n) {
    if (n > kScratchSize) n = kScratchSize;
    n = (n + 7) & ~(size_t)7;
    if (g_scratch_pos + n > kScratchSize) g_scratch_pos = 0;
    void* p = gm_mem + (kScratchBase - 0x80000000u) + g_scratch_pos;
    g_scratch_pos += (u32)n;
    return p;
}

// the game's allocator, for host code (include/port/host_types.h PORT_NEW and gm.h gm_op_new): operator new / new[] / delete / delete[] live in guest code
extern "C" void* port_alloc(size_t n, int array) {
    u32 i[1] = {(u32)n};
    return from_guest(gm_call(array ? 0x801BB95Cu : 0x801BB8D8u, i, 1, nullptr, 0).r3);
}
extern "C" void port_free(void* p, int array) {
    u32 i[1] = {to_guest(p)};
    gm_call(array ? 0x801BBA44u : 0x801BB9E0u, i, 1, nullptr, 0);
}
extern "C" void* port_temp(size_t n) { return gm_scratch(n); }

// guest stack carve-outs for host locals that are passed to guest code (gm.h GmStackScope). r1 is lowered so nested guest calls (call_with) use the stack below.
extern "C" uint32_t gm_stack_save(void) { return g_cpu->r[1]; }
extern "C" void gm_stack_restore(uint32_t sp) { g_cpu->r[1] = sp; }
extern "C" void* gm_stack_alloc(size_t n) { n = (n + 15) & ~(size_t)15; g_cpu->r[1] -= (u32)n; return from_guest(g_cpu->r[1]); }

#ifdef __APPLE__
#define BSYM "_"   // asm labels are not underscore-prefixed on Mach-O, C names are
#else
#define BSYM ""
#endif
// g++ 2.95's operator new / new[] / delete / delete[] entry points, called by name from decompiled units: route them to the game's allocator
extern "C" void* host_builtin_new(unsigned n) asm(BSYM "__builtin_new");
extern "C" void* host_builtin_vec_new(unsigned n) asm(BSYM "__builtin_vec_new");
extern "C" void host_builtin_delete(void* p) asm(BSYM "__builtin_delete");
extern "C" void host_builtin_vec_delete(void* p) asm(BSYM "__builtin_vec_delete");
extern "C" void* host_builtin_new(unsigned n) { return port_alloc(n, 0); }
extern "C" void* host_builtin_vec_new(unsigned n) { return port_alloc(n, 1); }
extern "C" void host_builtin_delete(void* p) { port_free(p, 0); }
extern "C" void host_builtin_vec_delete(void* p) { port_free(p, 1); }

// SDK functions that some generated units still call by their real name: forward to the guest implementation (host pointers become guest addresses)
#define P(x) to_guest((const void*)(x))
extern "C" void AISetStreamPlayState(int a) { u32 v[1] = {(u32)(a)};  gm_call(0x801A9B60, v, 1, nullptr, 0); }
extern "C" void AISetStreamVolLeft(int a) { u32 v[1] = {(u32)(a)};  gm_call(0x801A9E20, v, 1, nullptr, 0); }
extern "C" void AISetStreamVolRight(int a) { u32 v[1] = {(u32)(a)};  gm_call(0x801A9E4C, v, 1, nullptr, 0); }
extern "C" int ARGetDMAStatus(void) { u32 v[1] = {0}; return (int) gm_call(0x8030E338, v, 0, nullptr, 0).r3; }
extern "C" void ARStartDMA(int a, void* b, int c, int d) { u32 v[4] = {(u32)(a),(u32)(P(b)),(u32)(c),(u32)(d)};  gm_call(0x8030E374, v, 4, nullptr, 0); }
extern "C" void DCFlushRange(void* a, unsigned n) { u32 v[2] = {(u32)(P(a)),(u32)(n)};  gm_call(0x801984D4, v, 2, nullptr, 0); }
extern "C" void DCFlushRangeNoSync(void* a, unsigned n) { u32 v[2] = {(u32)(P(a)),(u32)(n)};  gm_call(0x80198534, v, 2, nullptr, 0); }
extern "C" void DCInvalidateRange(void* a, unsigned n) { u32 v[2] = {(u32)(P(a)),(u32)(n)};  gm_call(0x801984A8, v, 2, nullptr, 0); }
extern "C" void DCStoreRange(void* a, int n) { u32 v[2] = {(u32)(P(a)),(u32)(n)};  gm_call(0x80198504, v, 2, nullptr, 0); }
extern "C" int DVDCancel(void* a) { u32 v[1] = {(u32)(P(a))}; return (int) gm_call(0x801A0EE8, v, 1, nullptr, 0).r3; }
extern "C" int DVDClose(void* a) { u32 v[1] = {(u32)(P(a))}; return (int) gm_call(0x8019E4C8, v, 1, nullptr, 0).r3; }
extern "C" int DVDConvertPathToEntrynum(const char* a) { u32 v[1] = {(u32)(P(a))}; return (int) gm_call(0x8019E098, v, 1, nullptr, 0).r3; }
extern "C" int DVDReadAsyncPrio(void* a, void* b, unsigned c, unsigned d, void* e, int f) { u32 v[6] = {(u32)(P(a)),(u32)(P(b)),(u32)(c),(u32)(d),(u32)(P(e)),(u32)(f)}; return (int) gm_call(0x8019E710, v, 6, nullptr, 0).r3; }
extern "C" void OSCancelThread(void* a) { u32 v[1] = {(u32)(P(a))};  gm_call(0x8019CE68, v, 1, nullptr, 0); }
extern "C" int OSEnableInterrupts(void) { u32 v[1] = {0}; return (int) gm_call(0x8019A1B8, v, 0, nullptr, 0).r3; }
extern "C" void OSRestoreInterrupts(int a) { u32 v[1] = {(u32)(a)};  gm_call(0x8019A1CC, v, 1, nullptr, 0); }
extern "C" int OSResumeThread(void* a) { u32 v[1] = {(u32)(P(a))}; return (int) gm_call(0x8019D164, v, 1, nullptr, 0).r3; }
extern "C" int OSSuspendThread(void* a) { u32 v[1] = {(u32)(P(a))}; return (int) gm_call(0x8019D3EC, v, 1, nullptr, 0).r3; }
extern "C" void VISetBlack(int a) { u32 v[1] = {(u32)(a)};  gm_call(0x801A44E8, v, 1, nullptr, 0); }
extern "C" void VIWaitForRetrace(void) { u32 v[1] = {0};  gm_call(0x801A32C8, v, 0, nullptr, 0); }
