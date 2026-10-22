#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80345A70[]; int fn_802ABAD4(void*, int, const char*); void fn_8000C024(int, void*, void*); }
extern "C" void fn_8000BFD8(char* p, void* x, void* y) { fn_8000C024(fn_802ABAD4(F(void*, p, 0x80), 3, lbl_80345A70), x, y); }
