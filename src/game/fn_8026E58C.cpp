#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Rec { char pad[0x14]; F32 f14, f18; };
struct O { char pad[8]; F32 f8; char pad1[0x14 - 0xc]; GP(char) vt; S32 cnt; GP(V3) pts; S32 n; GP(Rec) r; char pad3[0x78 - 0x28]; S32 h78, h7c, h80; };
extern "C" {
extern char lbl_80382E20[];
void* fn_8026E740(void*, int, int, int, int);
int fn_8026DF2C(int, V3*);
}
extern "C" O* fn_8026E58C(O* o, int a, int b, int c, O* h)
{
    fn_8026E740(o, a, b, c, 0);
    V3 v;
    o->h78 = (int)h;
    o->vt = lbl_80382E20;
    v = o->pts[0];
    o->h7c = fn_8026DF2C((int)h, &v);
    v = o->pts[o->cnt - 1];
    o->h80 = fn_8026DF2C(o->h78, &v);
    float lo = ((O*)o->h78)->r[o->h7c].f18;
    float hi = ((O*)o->h78)->r[o->h80].f18;
    float span = hi - lo;
    int i = 0;
    if (i < o->n) {
        do {
            Rec* p = &o->r[i];
            i++;
            p->f14 = p->f14 / o->f8 * span;
        } while (i < o->n);
    }
    i = 0;
    float acc = lo;
    if (i < o->n) {
        do {
            Rec* p = &o->r[i];
            i++;
            p->f18 = acc;
            acc += p->f14;
        } while (i < o->n);
    }
    Rec* last = &o->r[o->n - 1];
    last->f14 = hi - last->f18;
    o->f8 = span;
    return o;
}
