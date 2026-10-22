#include "port/types.h"
extern "C" void fn_801BAC74(char*);
extern "C" void fn_80306BF8(char* p, int f) { if (PORT_F(GP(char), p, 0x14)) fn_801BAC74(PORT_F(GP(char), p, 0x14)); if (f & 1) delete p; }
