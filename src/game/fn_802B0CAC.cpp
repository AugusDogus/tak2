#include "port/types.h"
#include "game/vtab.h"
struct S { char a[2]; U16 h2; };
struct P { S32 v0; GP(void) v4; S32 v8; GP(void) vc; };
extern "C" {
void* MemAlloc(int n, int a);
void* memset(void* p, int c, unsigned n);
void* AnimPose__Create(S* s);
}
extern "C" P* AnimMixer__Create(int n, S* s)
{
    int sz = n * 0x1c;
    P* p = (P*)MemAlloc(0x10, 8);
    void* q = MemAlloc(sz, 8);
    memset(q, 0, sz);
    p->vc = q;
    p->v0 = n;
    p->v8 = s->h2;
    p->v4 = AnimPose__Create(s);
    return p;
}
