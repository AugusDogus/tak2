#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float ts_PopFloat(char*, int);   // pops a float
void fn_802052A4(int, float);
}
extern "C" void Simple__SetOBBYSize(char* a, int pa4) { float v = ts_PopFloat(a, pa4); fn_802052A4(F(int, a, 0xc8), v); }
