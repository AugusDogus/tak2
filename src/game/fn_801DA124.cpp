#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void ts_PushInt(char*, int, int);
}
extern "C" void Simple__RotatingToYAngle(char* a, int b) { ts_PushInt(a, b, F(int, F(char*, a, 0xc8), 0x210)); }
