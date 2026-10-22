#include "port/types.h"
extern "C" F32 lbl_803616D4[];
struct V3 { F32 x, y, z; };
extern "C" void fn_80132944(char* p, float a, float b) { V3* v = (V3*)(PORT_F(GP(char), p, 0) + 0x70); float k = lbl_803616D4[0]; v->x = k; v->y = b; v->z = k; PORT_F(F32, PORT_F(GP(char), p, 0), 0x36c) = a; }
