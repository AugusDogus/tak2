#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS1(g) virtual void F(int); };
extern "C" void fn_80125D20(char* p) { V* o = PORT_F(GP(V), p, 0x24); if (o) { o->F(PORT_F(S32, p, 0)); PORT_F(S32, p, 0x24) = 0; } PORT_F(U32, PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0x104) &= ~0x200; PORT_F(S32, PORT_F(GP(char), p, 0), 0x28) = 0; }
