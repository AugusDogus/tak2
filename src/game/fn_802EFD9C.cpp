#include "port/types.h"
extern "C" void fn_802EFF48(void* o, void* p);   // the caller's own arguments pass through (protoscan PASS, 2026-10-07)
struct V { F32 x, y, z; };
struct Ent { char pad[0x34]; V p; };
struct P { V v; F32 r; };
struct O { char pad[0x14]; GP(Ent) e[1]; };
extern "C" int fn_802EFD9C(O* o, P* p) {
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
            if (s <= p->r) { fn_802EFF48(o, p); return 1; }
            i++;
        } while (i < *(S32*)((char*)o + 0x234));
    }
    return 0;
}
