#include "port/types.h"
extern "C" char lbl_8035F9D0[];
extern "C" F32 lbl_803D527C[];
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_801C0BFC(char*, char*, int);
extern "C" void fn_80131DD0(char*);
extern "C" void fn_8013E720(char* p) { char* g = PORT_F(GP(char), p, 0); if (PORT_F(S32, PORT_F(GP(char), g, 0x5bf8), 0x1b8) != PORT_F(S32, p, 0x130)) { fn_801187FC(g, 0xf000, 1, 1, 0, 1); g = PORT_F(GP(char), p, 0); PORT_F(S32, p, 0x130) = PORT_F(S32, PORT_F(GP(char), g, 0x5bf8), 0x1b8); PORT_F(F32, p, 0x134) = lbl_803D527C[0]; fn_8028D774(lbl_8035F9D0, g + 0x34, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0); fn_801C0BFC(lbl_8035F9D0, PORT_F(GP(char), p, 0) + 0x34, 0); } fn_80131DD0(PORT_F(GP(char), p, 0xf0)); }
