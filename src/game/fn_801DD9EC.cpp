#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void ts_PushFloat(void*, int, float);
extern "C" void Mover__GetPercentSubmerged(char* a, int b) { ts_PushFloat(a, b, F(float, F(char*, a, 0xc8), 0x58c)); }
