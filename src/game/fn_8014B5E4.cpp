#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8014ED4C(int, float);
}
extern "C" void fn_8014B5E4(char* p, float pf1) { fn_8014ED4C(F(int, p, 0xf0), pf1); }
