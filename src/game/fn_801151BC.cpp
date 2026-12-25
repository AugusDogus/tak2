#include "port/types.h"
extern "C" float ts_PopFloat(char*, int);
extern "C" void fn_802B01AC(char*, float);
extern "C" void SetAnimationRate(char* p, int i) { float f = ts_PopFloat(PORT_F(GP(char), p, 0x80), i); fn_802B01AC(PORT_F(GP(char), p, 0x80) + (i * 0x14 + 0x108), f); }
