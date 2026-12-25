#include "port/types.h"
extern "C" char lbl_80360E14[];
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8015A27C(char* p) { short s = ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) { if (s != 0x4500) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x4500, 0, 1, 0, 1); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80360E14, 1, 0); } }
