#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) virtual void G(char*, float); virtual void F(char*); };
extern "C" U32 kClass_Simple[];
extern "C" int fn_80250BD4(char*, char*);
extern "C" void fn_8013C2A4(char* p, char* o) { if (o == PORT_F(GP(char), p, 0x2828)) return; fn_80250BD4(PORT_F(GP(char), p, 0), o); char* c = PORT_F(GP(char), p, 0x2828); if (c && (PORT_F(U32, c, 0) & kClass_Simple[1]) == kClass_Simple[0]) ((V*)c)->F(PORT_F(GP(char), p, 0)); PORT_F(GP(char), p, 0x2828) = o; if (o && (PORT_F(U32, o, 0) & kClass_Simple[1]) == kClass_Simple[0]) ((V*)o)->G(PORT_F(GP(char), p, 0), PORT_F(F32, PORT_F(GP(char), p, 0x128), 0x44)); }
