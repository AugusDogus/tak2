#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) gGame; int fn_8007220C(int x); }
extern "C" void fn_80044B84(void) { fn_8007220C(F(int, gGame, 0x54a4)); }
