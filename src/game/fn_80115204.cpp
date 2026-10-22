#include "port/types.h"
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_80115440(char*, int, int);
extern "C" void fn_80115204(char* p, int i) { int f = 1; if (!fn_802AB650(PORT_F(GP(char), p, 0x80), i)) f = 0; fn_80115440(p, fn_802AB650(PORT_F(GP(char), p, 0x80), i), f); }
