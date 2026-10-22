#include "port/types.h"
struct A { S32 v[8]; S32& operator[](int i) { return v[i]; } };
struct P { char pad[0x64]; S32 x; char pad2[4]; A a; };
extern "C" int fn_8031B610(int, int);
extern "C" int fn_801AE11C(P*, int);
extern "C" void fn_801AD9B8(P* p, int i) { int r = fn_801AE11C(p, fn_8031B610(i, p->x)); p->a[i] = r; }
