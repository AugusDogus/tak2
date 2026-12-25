#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) gGame; void fn_8003BA4C(int x); }
extern "C" void Cutscene__RemoveBlackCinemaBars(void) { fn_8003BA4C(F(int, gGame, 0x54a0)); }
