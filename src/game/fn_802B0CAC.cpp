#include "port/types.h"
#include "game/vtab.h"
struct S { char a[2]; U16 h2; };
struct P { S32 v0; GP(void) v4; S32 v8; GP(void) vc; };
extern "C" {
void* fn_801BA0CC(int n, int a);
void* memset(void* p, int c, unsigned n);
void* fn_802AF964(S* s);
}
extern "C" P* fn_802B0CAC(int n, S* s)
{
    int sz = n * 0x1c;
    P* p = (P*)fn_801BA0CC(0x10, 8);
    void* q = fn_801BA0CC(sz, 8);
    memset(q, 0, sz);
    p->vc = q;
    p->v0 = n;
    p->v8 = s->h2;
    p->v4 = fn_802AF964(s);
    return p;
}
