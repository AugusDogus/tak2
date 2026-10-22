#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801CE3A8(void*, int, int);
extern "C" void fn_8011D67C(char* a, int b) { fn_801CE3A8(F(void*, a, 0x18), b, -1); }
