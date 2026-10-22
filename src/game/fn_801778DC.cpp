#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); };
extern "C" int fn_801778DC(char* p) { PORT_F(S32, p, 0xd0c) = 0; V* o = (V*)(p + 8); PORT_F(GP(V), p, 0xd10) = o; PORT_F(GP(V), p, 0xd14) = o; o->F(); return PORT_F(S32, p, 0xd10); }
