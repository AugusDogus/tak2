#include "port/types.h"
#include "game/vtab.h"
struct B { S32 a; S32 b; char c[4]; F32 h; char d[8]; F32 f; char e[6]; U8 k; char g[0x25]; B() { b = 0; } };
struct V1 { char pad[4]; VS1(a) virtual void F(void*); };
extern "C" F32 lbl_803647B4[];
extern "C" F32 lbl_803647B8[];
extern "C" char lbl_80364770[];
extern "C" const F32 lbl_80406F88;
extern "C" void fn_801550F8(char*, float);
extern "C" void fn_80157A98(char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_801579A0(char* p) { fn_801550F8(p + 0xf4, lbl_803647B4[0]); PORT_F(GP(V1), PORT_F(GP(char), p, 0), 0x3bc)->F(p + 0x194); if (PORT_F(S32, p, 0x194)) { B b; PORT_F(GP(V1), PORT_F(GP(char), p, 0), 0x3c0)->F(&b); if (b.k != 0xff && !(b.f < lbl_80406F88 * lbl_803647B8[0])) fn_80157A98(p); } if (PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0x1b8) != 10) fn_80157A98(p); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80364770, 1, 0); }
