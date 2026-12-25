#include "port/types.h"
extern "C" char lbl_8035FAB0[];
extern "C" char lbl_8035FAA4[];
extern "C" int fn_80119C38(char*, int);
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" int AvatarGetScriptVarInt(char*, char*, int);
extern "C" int fn_8010F17C(char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8012C1A4(char*);
extern "C" void fn_8012C018(char* p) { if (fn_80119C38(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x330), 9)) return; S16 k = ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (k == 0x4301) return; if (k == 0x4305) return; if (!fn_8010F17C(PORT_F(GP(char), p, 0))) return; int a = AvatarGetScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035FAB0, 1); int b = AvatarGetScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035FAA4, 1); if (a) return; if (b) return; CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035FAB0, 1, 1); fn_8012C1A4(p); }
