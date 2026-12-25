#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void ts_PushFloat(void*, int, float);
extern "C" void Floater__GetPathCurrentSpeed(char* a, int b) { ts_PushFloat(a, b, F(float, F(char*, a, 0xc8), 0x438)); }
