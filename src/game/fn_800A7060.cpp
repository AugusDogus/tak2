#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS1(g) virtual void F(char*); };
struct M { S32 v, m; };
extern "C" M kClass_Protagonist[];
extern "C" void fn_8020B464(V*, int, int, char*);
extern "C" void fn_800A7060(V* p, unsigned id, int b, char* o) { if ((U16)id == 0x23 && o && (PORT_F(S32, o, 0) & kClass_Protagonist[0].m) == kClass_Protagonist[0].v) p->F(o); fn_8020B464(p, id, b, o); }
