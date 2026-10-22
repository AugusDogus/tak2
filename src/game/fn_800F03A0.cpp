#include "port/types.h"
#include "game/vtab.h"
struct O { char pad[0x198]; VS6(a) virtual void F6(); VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS5(g) virtual void F52(); VS1(h) virtual void F54(); VS8(i) VS8(j) VS2(k) virtual int F73(); };
extern "C" F32 lbl_8035E260[]; extern "C" F32 lbl_8035E264[];
extern "C" void fn_800F03A0(char* p, int f, float d) { if (f) { PORT_F(F32, p, 0x14) = PORT_F(F32, p, 0x14) + d; if (!PORT_F(GP(O), p, 0x10)->F73() && PORT_F(F32, p, 0x14) > lbl_8035E260[0]) { PORT_F(GP(O), p, 0x10)->F52(); PORT_F(GP(O), p, 0x10)->F6(); } } else { PORT_F(F32, p, 0x14) = lbl_8035E264[0]; if (PORT_F(GP(O), p, 0x10)->F73()) { PORT_F(GP(O), p, 0x10)->F54(); PORT_F(GP(O), p, 0x10)->F6(); } } }
