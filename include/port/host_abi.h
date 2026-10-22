// port/host_abi.h - the (tiny) interface the HOST build needs from the runtime. Implemented in runtime/src/gm_glue.cpp.
#ifndef PORT_HOST_ABI_H
#define PORT_HOST_ABI_H
#include <stdint.h>
#include <stddef.h>

extern uint8_t* gm_mem;                      // host address of guest 0x80000000 (the guest reservation is contiguous: the VM heap at 0x7E000000 is below it)
struct GmRet { uint32_t r3; double f1; };
extern "C" GmRet gm_call(uint32_t target, const uint32_t* ints, int ni, const double* fl, int nf);   // ni <= 16: integer arguments beyond 8 go on the guest stack
extern "C" GmRet gm_call_va(uint32_t target, const uint32_t* ints, int ni, const double* fl, int nf);   // variadic callee: also sets CR1 EQ (the EABI "floating-point arguments follow" flag) when nf > 0   // call guest code at `target`
extern "C" GmRet gm_call_ov(uint32_t target, const uint32_t* ints, int ni, const double* fl, int nf, const uint32_t* ov, int nov);   // arguments beyond r10/f8 in ARGUMENT ORDER, one word each (floats as single-precision bits, ProDG's layout), written at 8(r1)

// Trampolines: a guest address that, when guest code calls it, runs a host function. `fn` receives the guest argument registers (integer r3..r10, float f1..f8)
// and returns the integer/float result. Slots are a fixed pool: the same host pointer always gets the same address.
typedef GmRet (*GmHostFn)(void* ctx, const uint32_t* ints, const double* fl);
extern "C" uint32_t gm_tramp_register(GmHostFn fn, void* ctx);   // returns the guest address (0 if the pool is full)
#endif
