#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_802CA01C(char* p); }
extern "C" void fn_802CB960(char* p) { if (F(int, p, 0xc0) == 0x0) fn_802CA01C(p); }
