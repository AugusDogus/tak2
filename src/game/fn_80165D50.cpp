#include "port/types.h"
#include "game/vtab.h"
extern "C" F32 lbl_80365018[];
struct B { S32 a, b; char c[0x1a]; U8 kind; char d[0xd]; S32 hit; F32 dist; char e[0x10]; B() { b = 0; } };
struct V { char pad[4]; VS1(a) virtual void F(B*); };
extern "C" int fn_80165D50(char* p) { if (!PORT_F(S32, p, 0x554)) return 0; B b; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3f0)->F(&b); if (b.kind != 0xff && b.hit && b.dist < lbl_80365018[0]) return 1; return 0; }
