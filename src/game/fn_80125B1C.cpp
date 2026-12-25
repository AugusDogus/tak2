#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS1(g) virtual void F(char*); };
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_80125B1C(char* p) { if (PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0xf0), 0xa) != 0x901) return; int z = 0; V* o = PORT_F(GP(V), p, 0x1c); PORT_F(S32, p, 0xc) = z; PORT_F(U32, p, 0x10) &= ~1; if (o) { o->F(PORT_F(GP(char), p, 0)); PORT_F(S32, p, 0x1c) = z; } CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0xb01, 0, 0, 0, 1); }
