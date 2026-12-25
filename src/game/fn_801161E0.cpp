#include "port/types.h"
extern "C" float ts_PopFloat(char*, int);
extern "C" void fn_80115880(char*, float);
extern "C" void AvatarAdjustHealth(char* p, int b) { fn_80115880(p, ts_PopFloat(PORT_F(GP(char), p, 0x80), b)); }
