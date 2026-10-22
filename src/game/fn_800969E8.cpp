#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802AB564(char*, int, int);
}
extern "C" void fn_800969E8(char* a, int b) { fn_802AB564(a, b, F(int, F(char*, a, 0xc8), 0x4f0)); }
