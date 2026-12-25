#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float ts_PopFloat(char*, int);   // pops a float
int fn_802053BC(int, float);
}
extern "C" void Simple__SetOBBZSize(char* a, int pa4) { float v = ts_PopFloat(a, pa4); fn_802053BC(F(int, a, 0xc8), v); }
