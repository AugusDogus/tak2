#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Tri { S32 a, b, c; };
struct Edge { S32 a, b; };
struct O { char pad[4]; F32 v[7]; GP(F32) m; GP(V3) t; };
extern "C" {
extern Tri lbl_803A80A4[];
extern Edge lbl_803A8104[];
void fn_801BDA74(V3*, V3*, int); // in a1=3 a2=3
}
extern "C" void fn_80229490(O* o, int col)
{
    V3 pts[8];
    F32* m = o->m;
    V3* t = o->t;
    Tri* p = lbl_803A80A4;
    for (int i = 0; i < 8; i++) {
        V3 q(o->v[p->a], o->v[p->b], o->v[p->c]);
        p++;
        V3 r(q.x * m[0] + q.y * m[3] + q.z * m[6], q.x * m[1] + q.y * m[4] + q.z * m[7], q.x * m[2] + q.y * m[5] + q.z * m[8]);
        V3 s(r.x + t->x, r.y + t->y, r.z + t->z);
        pts[i] = s;
    }
    Edge* e = lbl_803A8104;
    do {
        fn_801BDA74(pts + e->a, pts + e->b, col);
        e++;
    } while (e <= (Edge*)((char*)lbl_803A8104 + 0x58));
}
