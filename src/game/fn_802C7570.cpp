#include "port/types.h"
struct Key { char pad[8]; F32 t; F32 v; };
struct O { F32 cur; F32 now; char pad[8]; unsigned char flags; char pad1[3]; GP(Key) a; GP(Key) b; char pad2[8]; GP(F32) out; GP(S32) iout; };
extern "C" { extern F32 lbl_80384FB4[]; extern F32 lbl_80384FB8[]; }
extern "C" void fn_802C7570(O* o)
{
    Key* b = o->b;
    Key* a = o->a;
    o->cur = b->v;
    float bt = b->t;
    float at = a->t;
    if (bt != at) {
        float t = (o->now - at) / (bt - at);
        float d = b->v - a->v;
        float av = a->v;
        unsigned fl = o->flags;
        if (fl & 0x20) t = t * t;
        if (fl & 0x40) {
            float k = lbl_80384FB4[0];
            float u = k - t;
            t = k - u * u;
        }
        if (fl & 0x10) {
            float t2 = t * t;
            t = t2 * (lbl_80384FB8[0] - (t + t));
        }
        if (fl & 4) o->cur = d * t + av;
        else o->cur = av;
    }
    if (o->out) *o->out = o->cur;
    if (o->iout) *o->iout = (int)o->cur;
}
