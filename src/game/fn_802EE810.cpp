#include "port/types.h"
#include "math/vec.h"
static inline void Negate(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
struct M4 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
    Vec3f Col2() const { return Vec3f(m[0][2], m[1][2], m[2][2]); }
    Vec3f Unrotate(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[0][1] + v.z * m[0][2],
                     v.x * m[1][0] + v.y * m[1][1] + v.z * m[1][2],
                     v.x * m[2][0] + v.y * m[2][1] + v.z * m[2][2]);
    }
};
struct Group { char pad[0x6c]; GP(Group) next; };
struct Patch { char pad[0x18]; S32 dead; char pad1c[0x10]; GP(Patch) next; };
struct Mgr { char pad[0x238]; GP(Group) groups; char pad23c[0x18]; GP(Patch) patches; };
extern "C" {
void fn_802EEBBC(Mgr*);
void fn_802EF1C8(Mgr*, Group*, Vec3f*, Vec3f*, int);
int fn_802EFD9C(Mgr*, Patch*);
void fn_802F0054(Mgr*, Patch*);
void fn_802EFE70(Mgr*, Patch*);
}
extern "C" void fn_802EE810(Mgr* o, M4* A, M4* B)
{
    fn_802EEBBC(o);
    Vec3f v[2];
    Vec3f u[2];
    int n = 1;
    Vec3f p;
    p = A->Pos();
    v[0] = A->Unrotate(p); Negate(v[0]);
    u[0] = A->Col2(); Negate(u[0]);
    if (B) {
        n = 2;
        p = B->Pos();
        v[1] = B->Unrotate(p); Negate(v[1]);
        u[1] = B->Col2(); Negate(u[1]);
    }
    for (Group* g = o->groups; g; g = g->next) fn_802EF1C8(o, g, v, u, n);
    for (Patch* q = o->patches; q;) {
        Patch* next = q->next;
        if (q->dead || fn_802EFD9C(o, q)) {
            fn_802F0054(o, q);
            fn_802EFE70(o, q);
        }
        q = next;
    }
}
