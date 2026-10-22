#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); virtual void G(); };
extern "C" int fn_8012A0B8(char* p) { V* cur = PORT_F(GP(V), p, 8); if (PORT_F(GP(V), p, 0xc) != cur) { cur->G(); PORT_F(GP(V), p, 0xc)->F(); PORT_F(GP(V), p, 8) = PORT_F(GP(V), p, 0xc); } char* o = PORT_F(GP(char), p, 0x538); PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x28) = o; if (o) PORT_F(U32, o, 0x10c) |= 0x10000; return PORT_F(S32, p, 8); }
