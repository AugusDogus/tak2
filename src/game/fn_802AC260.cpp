#include "port/types.h"
struct Out { F32 f[10]; };
struct In { U16 mask; char pad[6]; GP(char) p; };
extern "C" {
extern Out lbl_803D6AE4;
float fn_802ABFF8(char*, int);
int fn_8020F15C(F32*);
}
extern "C" int AnimationTrack__Sample(Out* o, In* in, int a, int flip)
{
    unsigned mask = in->mask;
    char* p = in->p;
    *o = lbl_803D6AE4;
    int r = 0;
    if (mask & 7) {
        r = 1;
        if (mask & 1) {
            float v = fn_802ABFF8(p, a);
            p += 12;
            o->f[0] = v;
        }
        if (mask & 2) {
            float v = fn_802ABFF8(p, a);
            p += 12;
            o->f[1] = v;
        }
        if (mask & 4) {
            float v = fn_802ABFF8(p, a);
            p += 12;
            o->f[2] = v;
        }
    }
    if (mask & 0x38) {
        if (mask & 8) {
            float v = fn_802ABFF8(p, a);
            p += 12;
            o->f[3] = v;
        }
        if (mask & 0x10) {
            float v = fn_802ABFF8(p, a);
            p += 12;
            o->f[4] = v;
        }
        if (mask & 0x20) {
            float v = fn_802ABFF8(p, a);
            p += 12;
            o->f[5] = v;
        }
    }
    if (mask & 0x40) {
        float v = fn_802ABFF8(p, a);
        p += 12;
        o->f[6] = v;
    }
    F32* q = o->f + 6;
    if (mask & 0x80) {
        float v = fn_802ABFF8(p, a);
        p += 12;
        q[1] = v;
    }
    if (mask & 0x100) {
        float v = fn_802ABFF8(p, a);
        p += 12;
        q[2] = v;
    }
    if (mask & 0x200)
        o->f[9] = fn_802ABFF8(p, a);
    if (flip) {
        o->f[6] = -o->f[6];
        o->f[9] = -o->f[9];
        o->f[0] = -o->f[0];
    }
    fn_8020F15C(q);
    return r;
}
