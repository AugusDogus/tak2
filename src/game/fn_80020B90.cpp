#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) lbl_80404F64; void fn_8005F40C(int x); }
extern "C" void fn_80020B90(void) { fn_8005F40C(F(int, lbl_80404F64, 0x388c)); }
