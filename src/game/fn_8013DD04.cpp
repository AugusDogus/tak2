#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80133728(int, float);
}
extern "C" void fn_8013DD04(char* p, float pf1) { fn_80133728(F(int, p, 0xf0), pf1); }
