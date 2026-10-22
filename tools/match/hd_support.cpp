// hostdiff support: runtime helpers the old gmtest main.cpp lacks (guest-stack carve-outs, scratch, port_temp). All in the dead-stack window
// 0x80FE0000..0x81000000, which the trial comparison ignores.
#include <stdint.h>
#include <stddef.h>
extern uint8_t* gm_mem;
static uint32_t g_sp = 0x80FF0000u, g_scr = 0;
extern "C" uint32_t gm_stack_save(void) { return g_sp; }
extern "C" void gm_stack_restore(uint32_t sp) { g_sp = sp; }
extern "C" void* gm_stack_alloc(size_t n) { n = (n + 15) & ~(size_t)15; g_sp -= (uint32_t)n; if (g_sp < 0x80FE8000u) g_sp = 0x80FF0000u - (uint32_t)n; return gm_mem + (g_sp - 0x80000000u); }
extern "C" void* gm_scratch(size_t n) __attribute__((weak));
extern "C" void* gm_scratch(size_t n) { n = (n + 7) & ~(size_t)7; if (g_scr + n > 0x6000) g_scr = 0; void* p = gm_mem + (0x80FE0000u - 0x80000000u) + g_scr; g_scr += (uint32_t)n; return p; }
extern "C" void* port_temp(size_t n) __attribute__((weak));
extern "C" void* port_temp(size_t n) { return gm_scratch(n); }
// host callbacks handed to guest code: give each a fake guest address (never called back in this harness)
extern "C" uint32_t gm_tramp_register(void* fn, void* ctx) __attribute__((weak));
extern "C" uint32_t gm_tramp_register(void* fn, void* ctx) { static uint32_t n = 0; return 0x80FD0000u + ((n++ & 0xff) << 4); }
struct GmRet2 { uint32_t r3; double f1; };
extern "C" GmRet2 gm_call(uint32_t target, const uint32_t* ints, int ni, const double* fl, int nf);
extern "C" GmRet2 gm_call_va(uint32_t target, const uint32_t* ints, int ni, const double* fl, int nf) { return gm_call(target, ints, ni, fl, nf); }
extern "C" void* port_alloc(size_t n, int array) { uint32_t i[1] = {(uint32_t)n}; uint32_t r = gm_call(array ? 0x801BB95Cu : 0x801BB8D8u, i, 1, nullptr, 0).r3; return r ? gm_mem + (r - 0x80000000u) : nullptr; }
extern "C" void port_free(void* p, int array) { uint32_t i[1] = {p ? (uint32_t)((uint8_t*)p - gm_mem) + 0x80000000u : 0}; gm_call(array ? 0x801BBA44u : 0x801BB9E0u, i, 1, nullptr, 0); }

// gm.h (port, 2026-10-06): typed calls whose result is used set this flag; the offline harness only needs the definition.
extern "C" { int g_gm_want_ret = 0; }
// g++ 2.95 lowering names that some units declare and call directly (new / delete / new[] / delete[]): route them to the guest heap.
extern "C" void* __builtin_new(size_t n) { return port_alloc(n, 0); }
extern "C" void* __builtin_vec_new(size_t n) { return port_alloc(n, 1); }
extern "C" void __builtin_delete(void* p) { port_free(p, 0); }
extern "C" void __builtin_vec_delete(void* p) { port_free(p, 1); }
