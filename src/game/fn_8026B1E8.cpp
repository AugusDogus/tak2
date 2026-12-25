#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct M4 {
    F32 m[16];
    Vec3f Xform(const Vec3f& v) const
    {
        float x = v.x, y = v.y, z = v.z;
        return Vec3f(x * m[0] + y * m[4] + z * m[8] + m[12],
                     x * m[1] + y * m[5] + z * m[9] + m[13],
                     x * m[2] + y * m[6] + z * m[10] + m[14]);
    }
};
extern "C" {
float fn_8026B89C(float d, float min, float max);
float fn_8026B8F0(Vec3f*, float);
}
// Distance and side gains of point v seen from m: 1 inside range c, else 0 with both gains 0.
extern "C" int fn_8026B1E8(M4* m, Vec3f* v, F32* o1, F32* o2, float a, float b, float c)
{
    Vec3f w = m->Xform(*v);
    float len = w.Length();
    int r = len <= c;
    if (r) {
        *o2 = fn_8026B89C(len, b, c);
        *o1 = fn_8026B8F0(&w, a);
    } else {
        *o2 = 0.0f;
        *o1 = 0.0f;
    }
    return r;
}
