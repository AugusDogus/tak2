#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; VS6(a) virtual void G(); VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS7(g) virtual void F(); };
extern "C" F32 lbl_8035E198[];
extern "C" F32 lbl_803D5278[];
extern "C" void fn_800EF224(char* p) { float k = lbl_8035E198[0]; float t = PORT_F(F32, p, 0x14); if (t > k) { t -= lbl_803D5278[0]; PORT_F(F32, p, 0x14) = t; if (!(t > k)) { PORT_F(GP(W), p, 0x10)->F(); PORT_F(GP(W), p, 0x10)->G(); PORT_F(S32, p, 8) = 1; } } }
