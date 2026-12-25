#include "port/types.h"
#include "game/vtab.h"
struct B { S32 a; F32 lo; F32 hi; char r[0xc]; };
struct V { char pad[4]; VS1(a) virtual void F(B*); };
extern "C" char lbl_80364428[];
extern "C" F32 lbl_80364434[];
extern "C" F32 lbl_80364438[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_801565DC(char* p) { PORT_F(S32, p, 0x12c) = 1; CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80364428, 1, 0); B b; PORT_F(F32, p, 0x128) = PORT_F(F32, p, 0x138); PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3ec)->F(&b); if (!(b.hi - b.lo >= lbl_80364434[0])) PORT_F(F32, p, 0x124) = lbl_80364438[0]; else { float v = PORT_F(F32, p, 0x124) + PORT_F(F32, p, 0x13c); PORT_F(F32, p, 0x124) = v; if (v > PORT_F(F32, p, 0x140)) PORT_F(F32, p, 0x124) = PORT_F(F32, p, 0x140); } }
