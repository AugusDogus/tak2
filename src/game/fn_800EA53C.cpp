#include "port/types.h"
extern "C" int fn_802936D0(char*);
extern "C" void fn_80293654(char*);
extern "C" void fn_800EA53C(char* p) { if (PORT_F(GP(char), p, 0x234) && fn_802936D0(PORT_F(GP(char), p, 0x234))) fn_80293654(PORT_F(GP(char), p, 0x234)); }
