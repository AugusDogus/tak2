#include "port/types.h"
#include "game/vtab.h"
struct A { char a[8]; S32 v8; char b[4]; S32 v10; char c[4]; GP(struct C) v14; char d[0]; };
struct C { char a[0xc]; S32 vc; };
struct Q { S32 v0; char a[0x10]; GP(C) c14; GP(S32) v18; };
struct Ent { GP(Q) q; };
struct X { char a[4]; GP(void) v4; };
extern "C" {
int fn_802B115C(void* o);
void AnimPose__ResetChannels(void* p, int mask, int v);
}
struct Cur { S32 v0; S32 v8; S32 vc; S32 v10; S32 v14c; };
struct R { char a[8]; S32 v8; S32 vc2; };
struct G { GP(Cur) c; };
struct Qd { char a[8]; S32 v8; char b[4]; S32 v10; GP(C) c14; GP(S32) v18; };
extern "C" void AnimMixer__RemoveAnimation(X* o, GP(Qd)* pp, int v)
{
    Qd* q = *pp;
    if (q) {
        int r = fn_802B115C(q);
        if (!r) {
            C* c = (*pp)->c14;
            if (c) c->vc = r;
            (*pp)->v8 = r;
            AnimPose__ResetChannels(o->v4, (*pp)->v10, v);
            *(*pp)->v18 = r;
            if (*pp) *pp = (Qd*)r;
        }
    }
}
