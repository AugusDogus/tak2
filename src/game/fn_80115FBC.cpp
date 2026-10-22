#include "port/types.h"
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_80115E5C(char*, char*, float);
extern "C" void fn_80115FBC(char* p, int i) { S32 own = 1; char* h = fn_802AB73C(PORT_F(GP(char), p, 0x80), i, &own); fn_80115E5C(p, h, fn_802AB6B8(PORT_F(GP(char), p, 0x80), i)); own = 0; }
