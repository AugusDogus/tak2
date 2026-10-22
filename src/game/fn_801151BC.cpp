#include "port/types.h"
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_802B01AC(char*, float);
extern "C" void fn_801151BC(char* p, int i) { float f = fn_802AB6B8(PORT_F(GP(char), p, 0x80), i); fn_802B01AC(PORT_F(GP(char), p, 0x80) + (i * 0x14 + 0x108), f); }
