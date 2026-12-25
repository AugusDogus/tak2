#include "port/types.h"
extern "C" char lbl_80360DCC[];
extern "C" const F32 lbl_80360DE0[];
extern "C" int fn_801152A8(char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_8012BAB0(char* p) { if (fn_801152A8(PORT_F(GP(char), p, 0))) return; if (!PORT_F(S32, p, 0x31c)) return; char* q = PORT_F(GP(char), p, 0xf0); S32 v = PORT_F(S32, q, 0x2824); if (v) return; char* g = PORT_F(GP(char), p, 0); if (PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), g, 0x80), 0xf0), 0xa) != 0x300) return; if (PORT_F(F32, g, 0x68) <= PORT_F(F32, PORT_F(GP(char), q, 0x128), 0x40)) return; CActor_SetAnimScriptVarInt(g, lbl_80360DCC, 1, 0); CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x4000, PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824) ^ 1, 0, 0, 1); PORT_F(S32, p, 0x2f0) = -1; PORT_F(F32, p, 0x2ec) = lbl_80360DE0[0]; PORT_F(S32, p, 0x324) = v; PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2818)++; PORT_F(S32, p, 0x320) = 1; }
