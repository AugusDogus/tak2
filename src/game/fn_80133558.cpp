#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" F32 lbl_80361738[];
extern "C" F32 lbl_8036173C[];
extern "C" void fn_80133558(char* p, V3* o, float t) { float k = lbl_80361738[0]; char* q = PORT_F(GP(char), p, 0); V3* v = (V3*)(q + 0x64); v->x = k; v->z = k; v->y = -PORT_F(F32, q, 0x2d4) * t + PORT_F(F32, q, 0x3a8); float u = t * lbl_8036173C[0]; q = PORT_F(GP(char), p, 0); o->z = k; o->x = k; o->y = (PORT_F(F32, q, 0x2d4) * u + PORT_F(F32, q, 0x3a8)) * t; V3* w = (V3*)(p + 0x28b0); w->x = k; w->z = k; w->y = k; }
