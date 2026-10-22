#include "port/types.h"
extern "C" void fn_802AB940(char*, int, int, int);
extern "C" void fn_801150F4(char* p, int a, int b, int c) { fn_802AB940(PORT_F(GP(char), p, 0x80), c, a, b); }
