#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801C0E70(void*);
extern "C" void fn_80146658(char* p) { if (F(int, p, 0x170)) fn_801C0E70(p + 0x170); }
