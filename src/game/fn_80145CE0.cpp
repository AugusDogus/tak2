#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80142F0C(int, float);
}
extern "C" void fn_80145CE0(char* p, float pf1) { fn_80142F0C(F(int, p, 0xc), pf1); }
