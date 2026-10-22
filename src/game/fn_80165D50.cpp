#include "port/types.h"
#include "game/vtab.h"
struct B { char d[0x48]; };
struct V { char pad[4]; VS1(a) virtual void F(B*); };
extern "C" F32 lbl_80365018[];
extern "C" int fn_80165D50(char* p) { if (!PORT_F(S32, p, 0x554)) return 0; B b; PORT_F(S32, &b, 4) = 0; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3f0)->F(&b); if (PORT_F(U8, &b, 0x22) != 0xff && PORT_F(S32, &b, 0x30) && PORT_F(F32, &b, 0x34) < lbl_80365018[0]) return 1; return 0; }
