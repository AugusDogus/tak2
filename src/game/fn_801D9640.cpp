#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float fn_802AB6B8(char*, int);   // pops a float
void fn_802052A4(int, float);
}
extern "C" void fn_801D9640(char* a, int pa4) { float v = fn_802AB6B8(a, pa4); fn_802052A4(F(int, a, 0xc8), v); }
