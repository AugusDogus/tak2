#include "port/types.h"
#include "math/vec.h"
struct M44 {
    F32 m[16];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
// Normalises v; false (v unchanged) when it has no length.
inline bool Normalize(Vec3f& v) {
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
extern "C" int fn_8020EE2C(M44*, Vec3f*, int, int, int);
extern "C" int fn_8020EC80(M44* o, const Vec3f* in, int a, int b, int c)
{
    Vec3f v = *in;
    if (!Normalize(v)) {
        o->SetIdentity();
        return 0;
    }
    return fn_8020EE2C(o, &v, a, b, c);
}
