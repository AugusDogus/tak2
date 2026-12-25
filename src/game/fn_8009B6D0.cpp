#include "port/types.h"
#include "game/vtab.h"
struct V { VS5(a) virtual char* F(); };
struct W { char pad[0x30]; VS8(a) VS3(b) virtual void G(int); };
extern "C" U32 lbl_80405708;
extern "C" char gEvents[];
extern "C" void fn_8009A874(char*, int);
extern "C" void CEventDispatcher_Send(char*, int, char*, char*, char*);
extern "C" void fn_8009B6D0(char* p, char* o) { if (PORT_F(S32, p, 0x5e0)) { PORT_F(S32, p, 0x5e4) = 0; PORT_F(S32, p, 0x5e0) = 0; PORT_F(S32, p, 0x5fc) = 0; ((W*)p)->G(0); fn_8009A874(p, 0); CEventDispatcher_Send(gEvents, 0x2003d, p, p, p + 0x194); } PORT_F(GP(char), p, 0x618) = o; V* t = PORT_F(GP(V), o, 0x98); PORT_F(GP(V), p, 0x374) = t; if (t) { PORT_F(GP(char), p, 0x28) = t->F(); char* r = PORT_F(GP(V), p, 0x374)->F(); U32 m = lbl_80405708; PORT_F(GP(char), p, 0x378) = r; if (m) PORT_F(U32, r, 0x10c) |= m; } else { PORT_F(GP(V), p, 0x28) = t; PORT_F(GP(V), p, 0x378) = t; } }

