#include "port/types.h"
#include "math/vec.h"
struct Ent { char pad[0x34]; Vec3f p; };
struct P { Vec3f v; F32 r; };
struct Slot { GP(Ent) e; char pad[0x40]; };
struct O { char pad[0x14]; Slot s[8]; S32 n; };
extern "C" void fn_802EFF48(O* o, P* p);
extern "C" int fn_802EFD9C(O* o, P* p) {
    for (int i = 0; i < o->n; i++) {
        Vec3f d = o->s[i].e->p - p->v;
        if ((d * d).Ref().Sum() < p->r) {
            fn_802EFF48(o, p);
            return 1;
        }
    }
    return 0;
}
