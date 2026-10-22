#include "port/types.h"
struct A { S32 v[8]; S32& operator[](int i) { return v[i]; } };
struct P { char pad[0x6c]; A a; };
extern "C" int fn_8031A294(int);
extern "C" int fn_801AE11C(P*, int);
extern "C" int fn_801AD2F4(P* p, int i) { int r = 13; if (p->a[i] != 13) { r = fn_801AE11C(p, fn_8031A294(i)); p->a[i] = r; } return r; }
