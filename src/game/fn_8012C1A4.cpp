#include "port/types.h"
extern "C" char lbl_8035FAA4[];
extern "C" int fn_8010F17C(char*);
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" int AvatarGetScriptVarInt(char*, char*, int);
extern "C" void fn_8012E60C(char*);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_8012C1A4(char* p) { if (!fn_8010F17C(PORT_F(GP(char), p, 0))) return; short s = ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (s == 0x4100 || s == 0x4400) return; ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 1); if (AvatarGetScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035FAA4, 1)) return; fn_8012E60C(p); CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x400, 0, 1, 1, 1); }
