#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); virtual void G(); };
extern "C" int fn_80166CBC(char* p) { V* cur = PORT_F(GP(V), p, 0x12c); V* n = (V*)(p + 0x134); PORT_F(GP(V), p, 0x130) = n; if (n != cur) { cur->G(); PORT_F(GP(V), p, 0x130)->F(); PORT_F(GP(V), p, 0x12c) = PORT_F(GP(V), p, 0x130); } return PORT_F(S32, p, 0x12c); }
