#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS5(a) virtual int F(int); };
struct A { S32 v[8]; S32& operator[](int i) { return v[i]; } };
struct P { V v; char pad[0x6c - sizeof(V)]; A a; };
extern "C" int fn_80317774(int, S32*, S32*);
extern "C" int fn_801AE11C(P*, int);
extern "C" void fn_801AE010(P* p, int i, S32* o1, S32* o2) { S32 x, y; int r = fn_80317774(i, &x, &y); *o1 = y; V* pv = &p->v; *o2 = pv->F(x); p->a[i] = fn_801AE11C(p, r); }
