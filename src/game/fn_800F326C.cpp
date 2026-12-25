#include "port/types.h"
extern "C" char lbl_8036A170[];
extern "C" int EffectHandle__Release(char*);
extern "C" void fn_800F326C(char* p, int f) { PORT_F(GP(char), p, 0x14) = lbl_8036A170; EffectHandle__Release(PORT_F(GP(char), p, 0x10)); PORT_F(S32, p, 0x10) = 0; if (f & 1) delete p; }
