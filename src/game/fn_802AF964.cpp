#include "port/types.h"
#include "game/vtab.h"
struct S { U16 h0; U16 h2; };
struct P { S32 v0; GP(S) v4; GP(void) v8; };
extern "C" {
void* MemAlloc(int n, int a);
void fn_802AFB8C(P* p);
}
extern "C" P* AnimPose__Create(S* src)
{
    P* p = (P*)MemAlloc(0xc, 8);
    void* q = MemAlloc(src->h2 * 0x2c, 8);
    p->v8 = q;
    p->v4 = src;
    p->v0 = src->h2;
    fn_802AFB8C(p);
    return p;
}
