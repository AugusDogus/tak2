#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
struct E { F32 x0, x1, x2, x3, x4, x5, x6, x7, x8; S32 a, b; };
extern "C" void fn_8014A714(char* p) { int i = PORT_F(GP(V), p, 0)->F(); if (i >= 0) { E* s = (E*)(i * 0x2c + PORT_F(GP(char), p, 0x2c)); E e; e.x0 = s->x0; e.x1 = s->x1; e.x2 = s->x2; e.x3 = s->x3; e.x4 = s->x4; e.x5 = s->x5; e.x6 = s->x6; e.x7 = s->x7; e.x8 = s->x8; e.a = s->a; e.b = s->b; } }
