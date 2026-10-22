#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };
extern "C" F32 lbl_8035A1EC[];
extern "C" void fn_80293654(char*);
extern "C" void fn_80252418(V*);
extern "C" void fn_8027734C(char*, int);
extern "C" void fn_8020B5C8(V*, int);
extern "C" void fn_8009BDE0(V* p, float v) { char* q = PORT_F(GP(char), p, 0x5ec); if (q) fn_80293654(q); fn_80252418(p); fn_8027734C(PORT_F(GP(char), p, 0x80), 1); if (v == lbl_8035A1EC[0]) { p->F(1); fn_8020B5C8(p, 1); } else PORT_F(F32, PORT_F(GP(char), p, 0x80), 0x8c) = v; }
