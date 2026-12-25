#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; VS6(a) virtual void G(); VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS7(g) virtual void F(); };
extern "C" F32 lbl_803D5278[];
extern "C" void fn_800EF224(char* p) { if (PORT_F(F32, p, 0x14) > 0.0f) { PORT_F(F32, p, 0x14) -= lbl_803D5278[0]; if (!(PORT_F(F32, p, 0x14) > 0.0f)) { PORT_F(GP(W), p, 0x10)->F(); PORT_F(GP(W), p, 0x10)->G(); PORT_F(S32, p, 8) = 1; } } }
