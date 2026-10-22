#include "port/types.h"
struct M9 { F32 m[9]; };
struct Sub { char pad[0xde]; unsigned char b; };
struct P { GP(Sub) s; };
struct O { char pad[0x40]; F32 a[9]; char pad2[0x574 - 0x64]; GP(P) p; };
extern "C" void fn_8023BC20(O*, int, M9*); // out a3=9
extern "C" void fn_801E8700(O* o, F32* out)
{
    M9 b;
    fn_8023BC20(o, o->p->s->b, &b);
    F32* a = o->a;
    M9 r;
    r.m[0] = b.m[0] * a[0] + b.m[1] * a[3] + b.m[2] * a[6];
    r.m[1] = b.m[0] * a[1] + b.m[1] * a[4] + b.m[2] * a[7];
    r.m[2] = b.m[0] * a[2] + b.m[1] * a[5] + b.m[2] * a[8];
    r.m[3] = b.m[3] * a[0] + b.m[4] * a[3] + b.m[5] * a[6];
    r.m[4] = b.m[3] * a[1] + b.m[4] * a[4] + b.m[5] * a[7];
    r.m[5] = b.m[3] * a[2] + b.m[4] * a[5] + b.m[5] * a[8];
    r.m[6] = b.m[6] * a[0] + b.m[7] * a[3] + b.m[8] * a[6];
    r.m[7] = b.m[6] * a[1] + b.m[7] * a[4] + b.m[8] * a[7];
    r.m[8] = b.m[6] * a[2] + b.m[7] * a[5] + b.m[8] * a[8];
    M9 c = r;
    out[0] = c.m[0];
    out[8] = c.m[8];
    out[1] = c.m[1];
    out[2] = c.m[2];
    out[3] = c.m[3];
    out[4] = c.m[4];
    out[5] = c.m[5];
    out[6] = c.m[6];
    out[7] = c.m[7];
}
