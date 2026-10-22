#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802646B0(int, int, float);
}
extern "C" int fn_8023DBF8(char* p, int pa4, float pf1) { return fn_802646B0(F(int, p, 0x4), pa4, pf1); }
