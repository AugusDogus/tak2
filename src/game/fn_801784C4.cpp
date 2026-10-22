#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; VS6(a) virtual void G(); VS8(b) VS8(c) VS8(d) VS1(e) virtual void F(int, int, int, int); };
extern "C" void fn_80177C6C(char*, int);
extern "C" void fn_801784C4(char* p) { fn_80177C6C(p, 0); PORT_F(S32, p, 0x48) = 0; W* o = PORT_F(GP(W), p, 0x2c); if (o) { o->F(0xff, 0x20, 0x20, 0xff); PORT_F(GP(W), p, 0x2c)->G(); } }
