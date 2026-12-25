#include "port/types.h"
extern "C" char lbl_80360EA4[];
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_8012E33C(char* p) { ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80360EA4, 0x35, 0); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x6a00, 0, 1, 0, 1); else return CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x6a00, 0, 1, 0, 1); }
