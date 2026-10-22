#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8010F194(void*, void*);
extern "C" void fn_80150B20(char* a) { fn_8010F194(F(void*, a, 0x0), a + 0x8); }
