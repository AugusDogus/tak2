#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct T { virtual void v(); };
typedef void (T::*PMF)();
extern "C" void fn_801863A8(char* f, F32* out) {
    if (!F(int, f, 0x0)) (F(T*, f, 0x8)->*F(PMF, f, 0xc))();
    *out = F(float, f, 0x14);
}
