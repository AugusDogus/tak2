#include "port/types.h"
extern "C" int fn_802936D0(char*);
extern "C" void fn_802935D0(char*);
extern "C" void fn_800EA5E4(char* p) { if (PORT_F(GP(char), p, 0x238) && !fn_802936D0(PORT_F(GP(char), p, 0x238))) fn_802935D0(PORT_F(GP(char), p, 0x238)); }
