#include "port/types.h"
extern "C" F32 lbl_8035FAA0[];
extern "C" char lbl_8035FA94[];
extern "C" int fn_80115264(char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
static inline bool On(char* q) { bool r = true; if (!PORT_F(S32, q, 0xf4)) r = false; return r; }
extern "C" void fn_80115318(char* p, int v) { if (!fn_80115264(p) || !On(PORT_F(GP(char), p, 0x80))) return; if (!v) PORT_F(F32, p, 0x6754) = lbl_8035FAA0[0]; CActor_SetAnimScriptVarInt(p, lbl_8035FA94, v, 1); }
