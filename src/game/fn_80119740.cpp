#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801C0E70(void*);
extern "C" void fn_80119740(char* p) { if (F(int, p, 0x652c)) fn_801C0E70(p + 0x652c); }
