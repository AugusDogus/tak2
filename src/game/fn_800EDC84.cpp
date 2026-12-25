#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int CSurfaceTable_FindType(void*, int, int);
extern "C" void fn_800EDC84(char* a, int b) { CSurfaceTable_FindType(F(void*, a, 0x14), b, -1); }
