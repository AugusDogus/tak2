#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
struct Bounds {
    Vec3f mn, mx;
    const Vec3f& Min() const { return mn; }
    const Vec3f& Max() const { return mx; }
    bool Contains(const Vec3f& p) const {
        return p.x >= Min().x && p.x <= Max().x && p.y >= Min().y && p.y <= Max().y &&
               p.z >= Min().z && p.z <= Max().z;
    }
};
struct M4 {
    F32 m[16];
    Vec3f Transform(const Vec3f& v) const {
        float x = v.x, y = v.y, z = v.z;
        return Vec3f(x * m[0] + y * m[4] + z * m[8] + m[12],
                     x * m[1] + y * m[5] + z * m[9] + m[13],
                     x * m[2] + y * m[6] + z * m[10] + m[14]);
    }
};
struct D { char pad[0x60]; Bounds b; };
struct OO { char pad[0x4c]; M4 mt; GP(D) d; char pad2[0x374 - 0x90]; S32 i374; };
extern "C" void fn_80308400(OO*, const Vec3f&, float);
extern "C" void fn_802E2010(OO* o, Vec3f* p, float pf1) {
    if (o->d && o->i374) {
        if (o->d->b.Contains(*p)) fn_80308400(o, o->mt.Transform(*p), pf1);
    }
}
