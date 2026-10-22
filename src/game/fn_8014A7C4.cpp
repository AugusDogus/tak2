#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
struct E { F32 f[9]; S32 a, b; };
extern "C" void fn_8014A7C4(char* p, int x, int y, E* s) { int i = PORT_F(GP(V), p, 0)->F(); if (i < 0) return; PORT_F(GP(E), p, 0x2c)[i].f[0] = s->f[0]; PORT_F(GP(E), p, 0x2c)[i].f[1] = s->f[1]; PORT_F(GP(E), p, 0x2c)[i].f[2] = s->f[2]; PORT_F(GP(E), p, 0x2c)[i].f[3] = s->f[3]; PORT_F(GP(E), p, 0x2c)[i].f[4] = s->f[4]; PORT_F(GP(E), p, 0x2c)[i].f[5] = s->f[5]; PORT_F(GP(E), p, 0x2c)[i].f[6] = s->f[6]; PORT_F(GP(E), p, 0x2c)[i].f[7] = s->f[7]; PORT_F(GP(E), p, 0x2c)[i].f[8] = s->f[8]; PORT_F(GP(E), p, 0x2c)[i].a = s->a; PORT_F(GP(E), p, 0x2c)[i].b = s->b; }
