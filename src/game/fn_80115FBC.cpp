#include "port/types.h"
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" float ts_PopFloat(char*, int);
extern "C" int fn_80115E5C(char*, char*, float);
extern "C" void AvatarSay(char* p, int i) { S32 own = 1; char* h = ts_PopString(PORT_F(GP(char), p, 0x80), i, &own); fn_80115E5C(p, h, ts_PopFloat(PORT_F(GP(char), p, 0x80), i)); own = 0; }
