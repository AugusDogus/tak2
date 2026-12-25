#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) gGame; void fn_80071960(int x); }
extern "C" void SaveGame__BookmarkLevel(void) { fn_80071960(F(int, gGame, 0x54a4)); }
