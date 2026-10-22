#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802AB5A4(void*, int, float);
extern "C" void fn_801DD9EC(char* a, int b) { fn_802AB5A4(a, b, F(float, F(char*, a, 0xc8), 0x58c)); }
