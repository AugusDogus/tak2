#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) gGame; void ts_PushInt(void*, void*, int); }
extern "C" void DinkyTemple__GetLastPlayerToWin(void* a, void* b) { ts_PushInt(a, b, F(int, F(char*, gGame, 0xdc), 0x94)); }
