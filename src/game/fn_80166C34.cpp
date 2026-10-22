#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); };
extern "C" int fn_80166C34(char* p) { V* o = (V*)(p + 0x134); PORT_F(GP(V), p, 0x130) = o; PORT_F(GP(V), p, 0x12c) = o; o->F(); return PORT_F(S32, p, 0x12c); }
