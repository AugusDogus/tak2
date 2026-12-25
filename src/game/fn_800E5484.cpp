#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS7(f) virtual void G(char*); VS1(g) virtual void F(char*); };
struct T { char pad[0x2bd4]; GP(char) e[8]; };
extern "C" U32 kClass_Simple[];
extern "C" int fn_80250BD4(char*, char*);
extern "C" void fn_800E5484(char* p) { char* t = 0; if (PORT_F(S32, p, 0x2bf4) > 1) t = ((T*)p)->e[PORT_F(S32, p, 0x2bf8)]; char* c = PORT_F(GP(char), p, 0x2bfc); if (t == c) return; if (c) ((V*)c)->F(p); if (t && (PORT_F(U32, t, 0) & kClass_Simple[1]) == kClass_Simple[0]) PORT_F(GP(char), p, 0x2bfc) = t; else PORT_F(S32, p, 0x2bfc) = 0; c = PORT_F(GP(char), p, 0x2bfc); if (c) { ((V*)c)->G(p); fn_80250BD4(p, PORT_F(GP(char), p, 0x2bfc)); PORT_F(U32, PORT_F(GP(char), p, 0x2bfc), 0x10c) |= 0x20000; } }
