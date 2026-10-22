#include "port/types.h"
#include "math/vec.h"
struct Pn { char pad[0x34]; Vec3f c; };
struct Nd { GP(Pn) p0; char pad[4]; F32 f8; char pad2[0x14 - 0xc]; F32 f14; char pad3[0x44 - 0x18]; };
struct O { char pad[0x14]; Nd nd[1]; };
struct Q { Vec3f v; F32 pad; F32 f10; char pad2[0x20 - 0x14]; GP(char) p20; S32 n24; };
extern "C" float lbl_803D5278[];
extern "C" void fn_802F0678(O*, Nd*, float, char*);
extern "C" void fn_802F0054(O* o, Q* q) {
    Nd* best = 0;
    int n = *(S32*)((char*)o + 0x234);
    for (int i = 0; i < *(S32*)((char*)o + 0x234); i++) {
        Nd* e = &o->nd[i];
        Vec3f d = q->v - e->p0->c;
        float d2 = (d * d).Ref().Sum();
        e->f14 = d2;
        float r = e->f8 + q->f10;
        r = r * r;
        if (!(d2 >= r)) {
            if (!best || d2 < best->f14) best = e;
        }
    }
    for (int j = 0; j < q->n24; j++) fn_802F0678(o, best, lbl_803D5278[0], q->p20 + j * 0x1c0);
}
