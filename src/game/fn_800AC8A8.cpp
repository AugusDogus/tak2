#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_800AD1FC(char* p, float); }
extern "C" void fn_800AC8A8(char* p, float pf1) { if (F(int, p, 0x414) == 2) fn_800AD1FC(p, pf1); }
