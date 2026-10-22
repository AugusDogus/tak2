#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=2
struct S1 { char pad[0x38]; S32 f38; };
struct E { char pad[8]; signed char b; char pad1[0x1c - 9]; GP(S1) s; char pad2[0x30 - 0x20]; GP(S32) v; GP(unsigned char) t; };
struct O { char pad[0xf0]; GP(E) e[1]; };
extern "C" int fn_802A989C(O* o, int idx, S32* cnt)
{
    E* e = o->e[idx];
    if (e) {
        if (e->s->f38)
            *cnt = *cnt + 4;
    }
    int b = e->b;
    int t1 = e->t[b];
    S32* v1 = e->v + b;
    e->b = b - 1;
    int b2 = (signed char)(b - 1);
    int t2 = e->t[b2];
    S32* v2 = e->v + b2;
    e->b = b - 2;
    int r;
    int done = 0;
    if (t1 == 1) {
        if (t2 == 1) {
            int x = *v1;
            int y = *v2;
            if (y < x)
                r = -1;
            else if (y <= x)
                r = 0;
            else
                r = 1;
            done = 1;
        } else
            *(F32*)v1 = (float)*v1;
    }
    if (!done) {
        if (t2 == 1)
            *(F32*)v2 = (float)*v2;
        float a = *(F32*)v2;
        float f = *(F32*)v1;
        if (a < f)
            r = -1;
        else if (a >= f && !(a <= f))
            r = 1;
        else
            r = 0;
    }
    e->b = e->b + 1;
    e->v[e->b] = r;
    e->t[e->b] = 1;
    return 0;
}
