#include "port/types.h"
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
struct S { F32 a, b, c; V3 v; };
struct V { char pad[4]; virtual void F(S*); };
extern "C" void fn_8010F2C8(char* p, V3* v, float a, float b, float c) { S s; s.a = a; s.b = b; s.c = c; s.v = *v; PORT_F(GP(V), p, 0x3ec)->F(&s); }
