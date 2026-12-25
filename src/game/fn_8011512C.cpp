#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802AB988(void*, int, int, float);
extern "C" void fn_8011512C(char* a, int b, float pf1, int c) { fn_802AB988(F(void*, a, 0x80), c, b, pf1); }
