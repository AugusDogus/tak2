#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802ABAD4(void*, int, int);
extern "C" int fn_8011515C(char* a, int b, int c) { return fn_802ABAD4(F(void*, a, 0x80), c, b); }
