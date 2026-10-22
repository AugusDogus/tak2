#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS8(a) VS8(b) VS8(c) VS7(d) virtual void F(); };
extern "C" void fn_8010F194(char*, char*);
extern "C" void fn_801257EC(V* p) { fn_8010F194(PORT_F(GP(char), p, 0), (char*)p + 0x54); p->F(); }
