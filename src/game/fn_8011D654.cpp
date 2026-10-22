#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801CE3A8(void*, int, int);
extern "C" void fn_8011D654(char* a, int b) { fn_801CE3A8(F(void*, a, 0x14), b, -1); }
