#include "port/types.h"
struct V3 { F32 x, y, z; };


extern "C" void fn_80133558(char* p, V3* o, float t) { float k = 0.0f; char* q = PORT_F(GP(char), p, 0); V3* v = (V3*)(q + 0x64); v->x = k; v->y = -PORT_F(F32, q, 0x2d4) * t + PORT_F(F32, q, 0x3a8);  v->z = k;  float u = t * (-0.5f); char* t1 = PORT_F(GP(char), p, 0); q = t1;   o->y = (PORT_F(F32, q, 0x2d4) * u + PORT_F(F32, q, 0x3a8)) * t; V3* w = (V3*)(p + 0x28b0); o->x = k; o->z = k; w->x = k; w->y = k; w->z = k;  }
