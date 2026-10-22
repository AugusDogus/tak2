#include "port/types.h"
extern "C" const F32 lbl_803D527C[];
extern "C" const F32 lbl_8035CB3C[];
extern "C" const F32 lbl_8035CB40[];
extern "C" const F32 lbl_8035CB44[];
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800939F8(char*, int);
extern "C" int fn_8011B0F8(char*, int, float);
extern "C" void fn_802066D8(char*, float);   // the original passes the compared constant (0.0f) in f1
extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800CBB54(char* p) { switch (PORT_F(S32, p, 0x934)) { case 0: PORT_F(F32, p, 0x968) = lbl_803D527C[0] + lbl_8035CB3C[0]; fn_800B6808(p, 5); break; case 5: { fn_800939F8(p, 0); float t = lbl_803D527C[0]; if (t > PORT_F(F32, p, 0x968)) { PORT_F(F32, p, 0x968) = t + lbl_8035CB3C[0]; fn_8011B0F8(PORT_F(GP(char), PORT_F(GP(char), p, 0x908), 0x5bf8), 1, lbl_8035CB40[0]); } if (!(PORT_F(F32, PORT_F(GP(char), p, 0x908), 0x21c) > lbl_8035CB44[0])) { fn_802066D8(p, lbl_8035CB44[0]); fn_800B65C8(p, 5); } break; } } }
// ppcdiff-run: PPC_POKE=a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x934=5,a1+0x968=0xc6000000
// ppcdiff-run: PPC_POKE=a1+0x934=5,a1+0x968=0x46000000
// ppcdiff-run: PPC_POKE=a1+0x934=3
