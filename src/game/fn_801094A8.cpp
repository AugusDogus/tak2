#include "port/types.h"
#include "game/vtab.h"
struct B { char a[0xc]; S32 c; char r[8]; };
struct V; struct C { char pad[0x3e4]; GP(V) v; inline void Get(B* b); inline void Set(B* b); };
struct V { char pad[4]; virtual void G(B*); virtual void F(B*); };
inline void C::Get(B* b) { v->F(b); }
inline void C::Set(B* b) { v->G(b); }
extern "C" char lbl_8035F4A0[];
extern "C" char lbl_8035F4B4[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8010F194(char*, char*);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_801094A8(char* p) { B b; PORT_F(GP(C), p, 0)->Get(&b); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035F4A0, 1, 0); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_8035F4B4, 1, 0); fn_8010F194(PORT_F(GP(char), p, 0), p + 8); if (b.c == 5) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x7300, 1, 0, 0, 1); else CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x200, 1, 0, 0, 1); b.c = 0; PORT_F(GP(C), p, 0)->Set(&b); }
