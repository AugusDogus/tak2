#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };
extern "C" void fn_80119478(char* p, int x) { S32 a = x; PORT_F(GP(V), p, 0x3d8)->F(&a); S32 b = 0; PORT_F(GP(V), p, 0x3bc)->F(&b); }
