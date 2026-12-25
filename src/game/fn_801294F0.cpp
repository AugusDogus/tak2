#include "port/types.h"
extern "C" char lbl_8035F4A0[];
extern "C" char lbl_8035F4B4[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8010F194(char*, char*);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_80140B64(char*, char*);
extern "C" void fn_80140BC0(char*, char*);
extern "C" void fn_801294F0(char* p) { CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035F4A0, 1, 0); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035F4B4, 1, 0); fn_8010F194(PORT_F(GP(char), p, 0), p + 8); CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x200, 0, 0, 0, 1); char* q = PORT_F(GP(char), p, 0xf0); fn_80140B64(q + 0x128, q + 0x208); q = PORT_F(GP(char), p, 0xf0); fn_80140BC0(q + 0x128, q + 0x568); }
