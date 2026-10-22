#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) lbl_80404EDC; void fn_8003B8E8(int x); }
extern "C" void fn_80016F40(void) { fn_8003B8E8(F(int, lbl_80404EDC, 0x54a0)); }
