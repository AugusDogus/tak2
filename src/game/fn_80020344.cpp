#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) lbl_80404EDC; void fn_802AB564(void*, void*, int); }
extern "C" void fn_80020344(void* a, void* b) { fn_802AB564(a, b, F(int, F(char*, lbl_80404EDC, 0xdc), 0x7c)); }
