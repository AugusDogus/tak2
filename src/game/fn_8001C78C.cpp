#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) lbl_80404EDC; void fn_80071960(int x); }
extern "C" void fn_8001C78C(void) { fn_80071960(F(int, lbl_80404EDC, 0x54a4)); }
