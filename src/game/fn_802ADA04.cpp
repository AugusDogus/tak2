#include "port/types.h"
struct M16 {
    F32 f[16];
    M16& operator=(const M16& o) {
        f[0]=o.f[0]; f[1]=o.f[1]; f[2]=o.f[2]; f[3]=o.f[3]; f[4]=o.f[4]; f[5]=o.f[5]; f[6]=o.f[6]; f[7]=o.f[7];
        f[8]=o.f[8]; f[9]=o.f[9]; f[10]=o.f[10]; f[11]=o.f[11]; f[12]=o.f[12]; f[13]=o.f[13]; f[14]=o.f[14]; f[15]=o.f[15];
        return *this;
    }
};
struct P {
    M16 a;
    M16 b;
    char pad[0xc8 - 0x80];
    GP(void) pc8;
    char pad2[0xdc - 0xcc];
    union { U32 flags; U8 top; };   // guest memory: portable members (top = the big-endian high byte at +0xdc), 2026-10-07
};
struct O { char pad[0x10]; GP(P) p; S32 f14; S32 f18; };
extern "C" void fn_802AD530(P*);
extern "C" void fn_802ADAF8(void*);
extern "C" void Bone__UpdateTransform(O* o) {
    P* p = o->p;
    if (p->flags & 0x800000) {
        p->a = p->b;
        if (p->top != 0x20) fn_802AD530(p);
        p->flags = p->flags & ~0x800000;
    }
    if (p->pc8) fn_802ADAF8(p->pc8);
    o->f18 = 0;
}
