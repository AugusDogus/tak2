#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float ts_PopFloat(char*, int);
int fn_80205190(int, float);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Simple__SetOBBXSize(char* a, int pa4) { float v = ts_PopFloat(a, pa4); fn_80205190(F(int, a, 0xc8), v); }
