#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x34]; VS1(a) virtual void F(); };
struct W { char pad[0x34]; virtual void D(int); };
struct P { char pad[0x588]; GP(V) a[2]; };
extern "C" int fn_800A2D20(P* p, int i) { p->a[i]->F(); V* o = p->a[i]; if (o) ((W*)o)->D(3); p->a[i] = 0; return 0; }
