#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80151F44(int, float);
}
extern "C" void fn_80152DE0(char* p, float pf1) { fn_80151F44(F(int, p, 0xf0), pf1); }
