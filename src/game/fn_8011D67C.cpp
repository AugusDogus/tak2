#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int CSurfaceTable_FindType(void*, int, int);
extern "C" void fn_8011D67C(char* a, int b) { CSurfaceTable_FindType(F(void*, a, 0x18), b, -1); }
