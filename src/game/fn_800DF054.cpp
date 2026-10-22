#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xa0]; VS8(a) VS4(b) virtual void A(float); VS2(c) virtual void C(float); virtual void B(float); };
extern "C" F32 lbl_8035D4A8[];
extern "C" void fn_800DF054(char* p) { V* o = (V*)(p + 0x40c); o->A(lbl_8035D4A8[0]); float k = lbl_8035D4A8[0]; PORT_F(F32, p, 0x4dc) = k; o->B(k); o->C(k); PORT_F(F32, p, 0x898) = k; PORT_F(S32, p, 0x894) = 0; }
