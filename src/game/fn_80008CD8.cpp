#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* fn_801D5FBC(void*, void*, int); void fn_802AB564(void*, void*, int); }
// Script: is actor arg0 of type 0xba?
extern "C" void fn_80008CD8(void* a, void* b) { fn_802AB564(a, b, F(int, fn_801D5FBC(a, b, 0), 0x1fc) == 0xba); }
