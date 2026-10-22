#include "port/types.h"
extern "C" unsigned fn_80190E70(char*);
extern "C" void fn_80190DEC(char*, char*);
extern "C" int fn_801ACEE0(char* p, char* s) { if (fn_80190E70(s) > 0x1f) return 11; fn_80190DEC(PORT_F(GP(char), p, 0x64), s); return 0; }
