#include "port/types.h"
#include "game/vtab.h"
struct B { VS8(a) VS3(b) virtual void F(); virtual void G(); };
struct V : B { char pad[0x18]; S32 init; };
extern "C" void fn_80306B70(V* p) { if (p->init) p->F(); else { p->init = 1; p->F(); p->G(); } }
