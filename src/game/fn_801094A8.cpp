#include "port/types.h"
#include "game/vtab.h"
struct B { char a[0xc]; S32 c; char r[8]; };
struct V; struct C { char pad[0x3e4]; GP(V) v; inline void Get(B* b); inline void Set(B* b); };
struct V { char pad[4]; virtual void G(B*); virtual void F(B*); };
inline void C::Get(B* b) { v->F(b); }
inline void C::Set(B* b) { v->G(b); }
extern "C" char lbl_8035F4A0[];
extern "C" char lbl_8035F4B4[];
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_8010F194(char*, char*);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_801094A8(char* p) { B b; PORT_F(GP(C), p, 0)->Get(&b); fn_801150F4(PORT_F(GP(char), p, 0), lbl_8035F4A0, 1, 0); fn_801150F4(PORT_F(GP(char), p, 0), lbl_8035F4B4, 1, 0); fn_8010F194(PORT_F(GP(char), p, 0), p + 8); if (b.c == 5) fn_801187FC(PORT_F(GP(char), p, 0), 0x7300, 1, 0, 0, 1); else fn_801187FC(PORT_F(GP(char), p, 0), 0x200, 1, 0, 0, 1); b.c = 0; PORT_F(GP(C), p, 0)->Set(&b); }
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x810003e4=0x81001000,0x81001004=0x81002000,0x81002010=0,0x81002014=0x81003000,0x81002008=0,0x8100200c=0x81004000 PPC_AFTER=V@81003000:a2+0xc=5
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x810003e4=0x81001000,0x81001004=0x81002000,0x81002010=0,0x81002014=0x81003000,0x81002008=0,0x8100200c=0x81004000
