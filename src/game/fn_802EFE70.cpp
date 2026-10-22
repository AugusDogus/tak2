#include "port/types.h"
extern "C" { void fn_802EFF8C(void* o, void* p); void fn_802F01F0(void* o, void* p); }
struct V { F32 x, y, z; };
struct Ent { char pad[0x34]; V p; };
struct P { V v; F32 r; S32 c10; S32 c14; S32 c18; };
struct O { char pad[0x14]; GP(Ent) e[1]; };
extern "C" void fn_802EFE70(O* o, P* p) {
    int n = *(S32*)((char*)o + 0x234);
    int i = 0;
    GP(Ent)* ep = (GP(Ent)*)((char*)o + 0x14);
    if (i < n) {
        do {
            Ent* e = *ep;
            ep = (GP(Ent)*)((char*)ep + 0x44);
            V d;
            d.x = e->p.x - p->v.x;
            d.y = e->p.y - p->v.y;
            d.z = e->p.z - p->v.z;
            V q;
            q.x = d.x * d.x; q.y = d.y * d.y; q.z = d.z * d.z;
            float s = q.x + q.y + q.z;
            if (s < p->r) return;
            i++;
        } while (i < n);
    }
    int t = *(S32*)((char*)p + 0x14);
    if (t) fn_802EFF8C(o, p);
    else { *(S32*)((char*)p + 0x18) = t; fn_802F01F0(o, p); }
}
