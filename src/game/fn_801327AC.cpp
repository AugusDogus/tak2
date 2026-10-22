#include "port/types.h"
extern "C" F32 lbl_803616B4[];
struct V3 { F32 x, y, z; };
extern "C" void fn_801327AC(char* p) { V3* v = (V3*)(PORT_F(GP(char), p, 0) + 0x70); float k = lbl_803616B4[0]; v->x = k; v->y = k; v->z = k; PORT_F(F32, PORT_F(GP(char), p, 0), 0x36c) = PORT_F(F32, p, 0x27ec); }
