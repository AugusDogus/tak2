#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float ts_PopFloat(char*, int);
int fn_801E4CF0(int, float);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Mover__SetStepupHeight(char* a, int pa4) { float v = ts_PopFloat(a, pa4); fn_801E4CF0(F(int, a, 0xc8), v); }
