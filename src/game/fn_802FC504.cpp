// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Box {
    Vec3f mn, mx;
    const Vec3f& Min() const { return mn; }
    const Vec3f& Max() const { return mx; }
    int Contains(const Vec3f& p) const {
        int r = 0;
        if (!(p.x < Min().x) && !(p.x > Max().x) && !(p.y < Min().y) && !(p.y > Max().y) && !(p.z < Min().z) && p.z <= Max().z) r = 1;
        return r;
    }
};
struct Mtx44 {
    F32 m[16];
    Vec3f Transform(const Vec3f& v) const {
        float x = v.x, y = v.y, z = v.z;
        return Vec3f(x * m[0] + y * m[4] + z * m[8] + m[12],
                     x * m[1] + y * m[5] + z * m[9] + m[13],
                     x * m[2] + y * m[6] + z * m[10] + m[14]);
    }
};
struct Def { char pad[0x60]; Box box; };
struct Water { char pad[0x44]; GP(Def) def; char pad2[4]; Mtx44 mt; char pad3[0x400 - 0x8c]; S32 i400; };
extern "C" void fn_802FC62C(Water*, Vec3f*, float);
// Splats weight w at the world point p if it lies inside the water's bounds.
extern "C" void fn_802FC504(Water* o, Vec3f* p, float w) {
    if (o->i400) {
        if (o->def->box.Contains(*p)) {
            Vec3f q = o->mt.Transform(*p);
            fn_802FC62C(o, &q, w);
        }
    }
}
