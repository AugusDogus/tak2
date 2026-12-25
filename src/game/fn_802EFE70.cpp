#include "port/types.h"
#include "math/vec.h"
struct Ent { char pad[0x34]; Vec3f p; };
struct P { Vec3f v; F32 r; S32 c10; S32 c14; S32 c18; };
struct Slot { GP(Ent) e; char pad[0x40]; };
struct O { char pad[0x14]; Slot s[8]; S32 n; };
extern "C" { void LeafSystem__DestroyCluster(O* o, P* p); void LeafSystem__HideCluster(O* o, P* p); }
extern "C" void fn_802EFE70(O* o, P* p) {
    for (int i = 0; i < o->n; i++) {
        Vec3f d = o->s[i].e->p - p->v;
        if ((d * d).Ref().Sum() < p->r) return;
    }
    if (p->c14) LeafSystem__DestroyCluster(o, p);
    else { p->c18 = 0; LeafSystem__HideCluster(o, p); }
}
