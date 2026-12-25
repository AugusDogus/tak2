#include "port/types.h"
extern "C" char lbl_8035BB80[];
extern "C" int AvatarGetScriptVarInt(char*, char*, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8013E620(char* p) { if (AvatarGetScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035BB80, 0)) { CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0xf100, 1, 1, 0, 1); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035BB80, 0, 0); } }
