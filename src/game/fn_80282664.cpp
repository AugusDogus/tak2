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
    int z = 0;
    o->f4 = (int)o + o->f4;
    o->f8 = (int)o + o->f8;
    o->fc = (int)o + o->fc;
    o->f10 = (int)o + o->f10;
    o->f14 = (int)o + o->f14;
    o->p18 = (Ent*)((int)o + (int)o->p18);
    o->f1c = (int)o + o->f1c;
    for (int i = 0; i < o->h32; i++) {
        int off = i * 0x18;
        int v = *(S32*)((char*)(off + (int)o->p18));
        void* r = a;
        if (v & 0xff000000) r = b;
        *(S32*)((char*)(off + (int)o->p18)) = fn_80275B34(r, v);
        Ent* e = (Ent*)((char*)(off + (int)o->p18));
        e->w4 = (int)o + e->w4;
        e = (Ent*)((char*)(off + (int)o->p18));
        e->w8 = (int)o + e->w8;
        e = (Ent*)((char*)(off + (int)o->p18));
        e->wc = (int)o + e->wc;
        e = (Ent*)((char*)(off + (int)o->p18));
        e->w10 = (int)o + e->w10;
    }
    o->i20 = fn_802B7EE4();
}
