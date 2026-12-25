#include "port/types.h"
#include "math/vec.h"
struct M33 {
    F32 m[9];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
// Normalises v; false (v unchanged) when it has no length.
inline bool Normalize(Vec3f& v) {
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
extern "C" int fn_8020D3A0(M33*, Vec3f*, int, int, int);
extern "C" int fn_8020D210(M33* o, const Vec3f* in, int a, int b, int c)
{
    Vec3f v = *in;
    if (!Normalize(v)) {
        o->SetIdentity();
        return 0;
    }
    return fn_8020D3A0(o, &v, a, b, c);
}
