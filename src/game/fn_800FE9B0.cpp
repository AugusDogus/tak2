#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" void fn_800FE9B0(char* p) { V3* a = (V3*)(p + 0x7c); *a = *(V3*)(PORT_F(GP(char), p, 0x10) + 0x34); a->y = a->y + PORT_F(F32, p, 0x14c); *(V3*)(p + 0x70) = *(V3*)(PORT_F(GP(char), p, 0x10) + 0x34); }
