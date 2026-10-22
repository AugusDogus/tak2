#include "port/types.h"
extern "C" S32 lbl_8040564C;
extern "C" S32 lbl_80405650;
extern "C" S32 lbl_803D5260[];
extern "C" char* fn_801B8C10(char*, char*, S32*);
extern "C" int fn_801AB5F4(char*, char*);
extern "C" void fn_801BAC74(char*);
extern "C" void fn_801AB624(char* p) { if (PORT_F(S32, p, 0x10) != 2) return; if (!PORT_F(S32, p, 0x1c)) { S32 t; char* r = fn_801B8C10(p + 0x24, p + 0x1c, &t); PORT_F(GP(char), p, 0x18) = r; PORT_F(GP(char), p, 0x14) = r; lbl_8040564C = 1; } int n = fn_801AB5F4(p, PORT_F(GP(char), p, 0x18)); PORT_F(S32, p, 0x20) += n; PORT_F(GP(char), p, 0x18) += n; S32 v = *(S32*)PORT_F(GP(char), p, 0x18); lbl_80405650 = v; PORT_F(GP(char), p, 0x18) += 4; PORT_F(S32, p, 0x20) += 4; if (PORT_F(S32, p, 0x20) >= PORT_F(S32, p, 0x1c) || v == -1) { PORT_F(S32, p, 0x10) = 3; fn_801BAC74(PORT_F(GP(char), p, 0x14)); lbl_8040564C = 0; lbl_80405650 = lbl_803D5260[0]; } }
// ppcdiff-run: PPC_POKE=a1+0x10=2,a1+0x1c=0
// ppcdiff-run: PPC_POKE=a1+0x10=2,a1+0x1c=0x7fffffff,a1+0x20=0,a1+0x18=0x92000000,0x92000000=5 PPC_RET=fn_801AB5F4=0
// ppcdiff-run: PPC_POKE=a1+0x10=2,a1+0x1c=0x7fffffff,a1+0x20=0,a1+0x18=0x92000000,0x92000000=0xffffffff PPC_RET=fn_801AB5F4=0
// ppcdiff-run: PPC_POKE=a1+0x10=3
