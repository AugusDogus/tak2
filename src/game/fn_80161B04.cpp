#include "port/types.h"
extern "C" F32 lbl_80364DAC[]; extern "C" F32 lbl_80364DB0[]; extern "C" F32 lbl_80364DB4[]; extern "C" F32 lbl_80364DB8[];
extern "C" const F32 lbl_80406F88;
extern "C" U32 kClass_Simple[];
extern "C" GP(char) gGame;
extern "C" int fn_801169A4(char*, U32*, int, char*, float, float, int, float);
extern "C" int fn_80161940(char*, char*, char*);
extern "C" void CGameMgr_ShowHint(char*, int, float, int);
extern "C" void fn_80161B04(char* p) { float k = lbl_80364DAC[0]; int s = 0; if (fn_801169A4(PORT_F(GP(char), p, 0), kClass_Simple, 0x9a, p + 0x220, lbl_80364DB4[0], lbl_80406F88 * lbl_80364DB0[0], 0, lbl_80364DB8[0]) && PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) { PORT_F(GP(char), p, 0x44) = p + 0x1a0; s = 0x2d; } else if (!PORT_F(S32, p, 0x214) && fn_80161940(p, p + 0x20c, p + 0x210) && PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) { PORT_F(GP(char), p, 0x44) = p + 0x190; s = 0x13; } if (s) CGameMgr_ShowHint(gGame + 0x516c, s, k, 0); }
