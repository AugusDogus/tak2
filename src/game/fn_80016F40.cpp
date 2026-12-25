#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) gGame; void fn_8003B8E8(int x); }
extern "C" void Cutscene__AddBlackCinemaBars(void) { fn_8003B8E8(F(int, gGame, 0x54a0)); }
