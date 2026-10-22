#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* fn_801D5FBC(void*, void*, int); void fn_802AB5A4(void*, void*, float); }
extern "C" void fn_801DDADC(void* a, void* b) { fn_802AB5A4(a, b, F(float, fn_801D5FBC(a, b, 0), 0x534)); }
