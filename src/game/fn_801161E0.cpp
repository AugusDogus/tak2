#include "port/types.h"
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_80115880(char*, float);
extern "C" void fn_801161E0(char* p, int b) { fn_80115880(p, fn_802AB6B8(PORT_F(GP(char), p, 0x80), b)); }
