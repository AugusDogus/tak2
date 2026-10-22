#include "port/types.h"
extern "C" char lbl_803671C0[];
extern "C" char lbl_803671A0[];
extern "C" char lbl_803670D0[];
extern "C" char lbl_80367268[];
extern "C" void fn_800B1E70(char*, int);
extern "C" void fn_801E44C8(char*, int);
extern "C" void fn_800B16D0(char* p, int f) { int n = PORT_F(S32, p, 0x5d0); PORT_F(GP(char), p, 0x190) = lbl_803671C0; PORT_F(GP(char), p, 0x1ac) = lbl_803671A0; PORT_F(GP(char), p, 0x4ac) = lbl_803670D0; PORT_F(GP(char), p, 0x30) = lbl_80367268; for (int i = n - 1; i >= 0; i--) fn_800B1E70(p, i); if (PORT_F(GP(char), p, 0x5cc)) delete PORT_F(GP(char), p, 0x5cc); fn_801E44C8(p, f); }
// ppcdiff-plain: off random element counts loop for billions of iterations
// ppcdiff-run: PPC_POKE=a1+0x5d0=3
// ppcdiff-run: PPC_POKE=a1+0x5d0=0,a1+0x5cc=0
