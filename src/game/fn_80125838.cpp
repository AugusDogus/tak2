#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) virtual void F(int, float); };
struct M { S32 v, m; };
extern "C" M kClass_Simple[];
extern "C" F32 lbl_80360B08[];
extern "C" void fn_80125838(char* p) { V* o = PORT_F(GP(V), p, 0x1c); PORT_F(U32, p, 0x10) = (PORT_F(U32, p, 0x10) | 1) & ~2; if (o && (PORT_F(S32, o, 0) & kClass_Simple[0].m) == kClass_Simple[0].v) o->F(PORT_F(S32, p, 0), lbl_80360B08[0]); }
