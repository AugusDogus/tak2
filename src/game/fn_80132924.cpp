#include "port/types.h"
extern "C" F32 lbl_803616D0[];
struct V3 { F32 x, y, z; };
extern "C" void fn_80132924(char* p) { V3* v = (V3*)(PORT_F(GP(char), p, 0) + 0x70); float k = lbl_803616D0[0]; v->x = k; v->y = k; v->z = k; }
