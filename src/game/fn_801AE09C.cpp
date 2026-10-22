#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS5(a) virtual int F(int); };
struct A { S32 v[8]; S32& operator[](int i) { return v[i]; } };
struct P { V v; char pad[0x6c - sizeof(V)]; A a; };
extern "C" int fn_803178C4(int, U16*);
extern "C" int fn_801AE11C(P*, int);
extern "C" void fn_801AE09C(P* p, int i, S32* out) { U16 b[2]; int r = fn_803178C4(i, b); V* pv = &p->v; *out = pv->F(b[0] << 17); p->a[i] = fn_801AE11C(p, r); }
