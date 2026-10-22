#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); };
extern "C" char* fn_8010F4E0(char*);
extern "C" int fn_80125CA4(char* p) { PORT_F(S32, p, 0x188) = 0; V* o = (V*)(p + 8); PORT_F(GP(V), p, 0x18c) = o; PORT_F(GP(V), p, 0x190) = o; o->F(); char* r = fn_8010F4E0(PORT_F(GP(char), p, 0)); PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x28) = r; if (r) PORT_F(U32, r, 0x10c) |= 0x10000; return PORT_F(S32, p, 0x18c); }
