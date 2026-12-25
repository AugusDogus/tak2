#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); };
extern "C" char lbl_80364428[];
extern "C" F32 lbl_80364474[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" int fn_80156E20(V*);
extern "C" int fn_80156E28(V* p, F32* o, int f) { if (f) { o[0] = PORT_F(F32, p, 0x124); o[1] = PORT_F(F32, p, 0x128); } else { p->F(); if (PORT_F(S32, p, 0x12c)) { float y = o[1]; float k = lbl_80364474[0]; PORT_F(F32, p, 0x128) = y; if (y > k) CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80364428, 1, 0); } PORT_F(F32, p, 0x124) = o[0]; } return fn_80156E20(p); }
