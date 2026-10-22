#include "port/types.h"
extern "C" int fn_802936D0(char*);
extern "C" void fn_802935D0(char*);
extern "C" void fn_800EA4F4(char* p) { if (PORT_F(GP(char), p, 0x234) && !fn_802936D0(PORT_F(GP(char), p, 0x234))) fn_802935D0(PORT_F(GP(char), p, 0x234)); }
