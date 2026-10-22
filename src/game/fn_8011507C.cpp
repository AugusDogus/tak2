#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802AB564(void*, int, int);
extern "C" void fn_8011507C(char* a, int b, int c) { fn_802AB564(F(void*, a, 0x80), c, b); }
