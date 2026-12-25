#include "port/types.h"
struct Ent { S32 w0, w4, w8, wc, w10, w14; };
struct O {
    char pad[4];
    S32 f4, f8, fc, f10, f14;
    GP(Ent) p18;
    S32 f1c;
    S32 i20;
    char pad2[0x32 - 0x24];
    U16 h32;
};
extern "C" {
int fn_80275B34(void*, int);
int fn_802B7EE4(void);
}
extern "C" void fn_80282664(O* o, void* a, void* b) {
    o->f4 = (int)o + o->f4;
    o->f8 = (int)o + o->f8;
    o->fc = (int)o + o->fc;
    o->f10 = (int)o + o->f10;
    o->f14 = (int)o + o->f14;
    o->p18 = (Ent*)((int)o + (int)o->p18);
    o->f1c = (int)o + o->f1c;
    for (int i = 0; i < o->h32; i++) {
        if (o->p18[i].w0 & 0xff000000) o->p18[i].w0 = fn_80275B34(b, o->p18[i].w0);
        else o->p18[i].w0 = fn_80275B34(a, o->p18[i].w0);
        o->p18[i].w4 = (int)o + o->p18[i].w4;
        o->p18[i].w8 = (int)o + o->p18[i].w8;
        o->p18[i].wc = (int)o + o->p18[i].wc;
        o->p18[i].w10 = (int)o + o->p18[i].w10;
    }
    o->i20 = fn_802B7EE4();
}
