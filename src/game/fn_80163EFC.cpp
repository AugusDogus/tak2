// ppcdiff-run: PPC_POKE=a1+0x150=7,a1+0x164=0x81000000
// ppcdiff-run: PPC_POKE=a1+0x150=7,a1+0x164=0
// ppcdiff-run: PPC_POKE=a1+0x150=6
#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" F32 lbl_80364EF4[];
extern "C" F32 lbl_80364EF8[];
extern "C" F32 lbl_803D527C[];
extern "C" GP(char) lbl_80404EDC;
extern "C" void fn_801CA6EC(char*, int, int, int, char*);
extern "C" void fn_8005559C(char*, int, int, float);
extern "C" void fn_80163EFC(char* p) { if (PORT_F(S32, p, 0x150) != 7) return; char* o = PORT_F(GP(char), p, 0x164); fn_801CA6EC(lbl_803D5340, 0x200b9, 0, PORT_F(S32, p, 0x154), o ? o + 0x194 : 0); PORT_F(S32, p, 0x150) = 9; PORT_F(F32, p, 0x174) = lbl_803D527C[0] + lbl_80364EF4[0]; fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, lbl_80364EF8[0]); }
