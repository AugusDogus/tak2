#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float ts_PopFloat(char*, int);
void fn_80206BCC(int, float);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Simple__SetAlpha(char* a, int pa4) { float v = ts_PopFloat(a, pa4); fn_80206BCC(F(int, a, 0xc8), v); }
