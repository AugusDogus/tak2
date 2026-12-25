#include "port/types.h"
extern "C" char lbl_80364428[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8015CD8C(char* p) { if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) { CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x300, 0, 0, 0, 1); char* q = PORT_F(GP(char), p, 0xf0) + 0x128; float v = PORT_F(F32, q, 0x4dc); PORT_F(F32, p, 0x1a8) = v; PORT_F(F32, p, 0x1ac) = v; PORT_F(F32, p, 0x1b0) = v; PORT_F(F32, p, 0x1bc) = PORT_F(F32, q, 0x4f0); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80364428, 1, 0); } }
