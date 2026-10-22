#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x34]; VS1(a) virtual void F(); };
struct W { char pad[0x34]; virtual void D(int); };
struct A { GP(V) v[1]; GP(V)& operator[](int i) { return v[i]; } };
struct P { char pad[0x588]; A a; };
extern "C" int fn_800A2D20(P* p, int i) { p->a[i]->F(); V* o = p->a[i]; if (o) ((W*)o)->D(3); p->a[i] = 0; return 0; }
