#include "port/types.h"
extern "C" char TakFreeCamera__vtable[];
extern "C" int fn_802165EC(char*);
extern "C" char* TakFreeCamera__ctor(char* p) { fn_802165EC(p); PORT_F(S32, p, 0x40c) = 0; PORT_F(GP(char), p, 0xc) = TakFreeCamera__vtable; return p; }
