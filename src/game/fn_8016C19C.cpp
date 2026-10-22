#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };
extern "C" F32 lbl_803658D0[]; extern "C" F32 lbl_803658D4[];
extern "C" char lbl_8035BE70[]; extern "C" char lbl_80361658[];
extern "C" void fn_8010F108(char*, int);
extern "C" void fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_801C09A4(char*, GP(char)*, float, float);
extern "C" void fn_801C0E08(char*, float, float);
extern "C" void fn_8026A5CC(char*, int);
extern "C" void fn_80118C20(char*);
extern "C" void fn_8016C19C(char* p) { char* g = PORT_F(GP(char), p, 0); if (PORT_F(S32, g, 0x636c) > 0) { ((V*)g)->F(1); float k = lbl_803658D0[0]; PORT_F(F32, PORT_F(GP(char), p, 0), 0x6370) = k; fn_8010F108(PORT_F(GP(char), p, 0), 0); fn_8028D774(lbl_8035BE70, PORT_F(GP(char), p, 0) + 0x34, 0, 0, 0, 0, lbl_803658D4[0], k, k, k, 0, -1, 0, 0); GP(char) h; fn_801C09A4(lbl_80361658, &h, k, lbl_803658D4[0]); fn_801C0E08(h, k, k); if (h) fn_8026A5CC(h, 3); fn_80118C20(PORT_F(GP(char), p, 0)); } PORT_F(S32, PORT_F(GP(char), p, 0), 0x636c)++; }
