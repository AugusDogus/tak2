#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) lbl_80404EDC; void fn_8007220C(int x); }
extern "C" void fn_80044B84(void) { fn_8007220C(F(int, lbl_80404EDC, 0x54a4)); }
