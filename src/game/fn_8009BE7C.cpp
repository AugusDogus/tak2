#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };
extern "C" F32 lbl_8035A1F0[];
extern "C" int Emitter__Activate(char*);
extern "C" void fn_802523D0(V*);
extern "C" void Instance__SetHolographic(char*, int);
extern "C" void fn_8020B5C8(V*, int);
extern "C" void fn_8009BE7C(V* p) { char* q = PORT_F(GP(char), p, 0x5ec); if (q) Emitter__Activate(q); fn_802523D0(p); Instance__SetHolographic(PORT_F(GP(char), p, 0x80), 0); p->F(0); fn_8020B5C8(p, 0); PORT_F(F32, PORT_F(GP(char), p, 0x80), 0x8c) = lbl_8035A1F0[0]; }
