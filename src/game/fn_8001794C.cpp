#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) lbl_8040572C; char* fn_8021467C(void*, int); void fn_802AB5A4(void*, void*, float); }
extern "C" void fn_8001794C(void* a, void* b) { fn_802AB5A4(a, b, F(float, fn_8021467C(lbl_8040572C + 0x70, 0xa), 0x164)); }
