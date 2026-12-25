#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a4=2
// ppcdiff-run: PPC_ARGS=a5=2
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float Abs(float f) { return __builtin_fabsf(f); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(Abs(v.x), Abs(v.y), Abs(v.z)); }
// Separating axis test of a segment (centre c, half extents d) against a box: 0 without contact, 1-6 for a face,
// 7 for an edge, with the way out in push. depth gets the squared penetration.
extern "C" int fn_8024DE20(int unused, int unused2, Vec3f* c, Vec3f* d, Vec3f* box, F32* depth, Vec3f* push)
{
    Vec3f ad;
    float cross[3];
    float scale[3];
    float pen[6];
    ad = Abs(*d);
    pen[0] = X(*box) + X(ad) - Abs(X(*c));
    if (pen[0] < 0.0f) return 0;
    pen[1] = Y(*box) + Y(ad) - Abs(Y(*c));
    if (pen[1] < 0.0f) return 0;
    pen[2] = Z(*box) + Z(ad) - Abs(Z(*c));
    if (pen[2] < 0.0f) return 0;
    cross[0] = Z(*c) * Y(*d) - Y(*c) * Z(*d);
    pen[3] = Y(*box) * Z(ad) + Z(*box) * Y(ad) - Abs(cross[0]);
    if (pen[3] < 0.0f) return 0;
    cross[1] = X(*c) * Z(*d) - Z(*c) * X(*d);
    pen[4] = X(*box) * Z(ad) + Z(*box) * X(ad) - Abs(cross[1]);
    if (pen[4] < 0.0f) return 0;
    cross[2] = Y(*c) * X(*d) - X(*c) * Y(*d);
    pen[5] = X(*box) * Y(ad) + Y(*box) * X(ad) - Abs(cross[2]);
    if (pen[5] < 0.0f) return 0;
    float t;
    int axis = pen[0] < pen[1] ? (pen[0] < pen[2] ? 0 : 2) : (pen[1] < pen[2] ? 1 : 2);
    *depth = pen[axis] * pen[axis];
    scale[0] = pen[3] / (Y(*d) * Y(*d) + Z(*d) * Z(*d));
    t = pen[3] * scale[0]; if (t < *depth) { *depth = t; axis = 3; }
    scale[1] = pen[4] / ( X(*d) * X(*d) + Z(*d) * Z(*d) );
    t = pen[4] * scale[1]; if (t < *depth) { *depth = t; axis = 4; }
    scale[2] = pen[5] / (X(*d) * X(*d) + Y(*d) * Y(*d));
    t = pen[5] * scale[2]; if (t < *depth) { *depth = t; axis = 5; }
    switch (axis) {
    case 0:
        return X(*c) < 0.0f ? 2 : 1;
    case 1:
        return Y(*c) < 0.0f ? 4 : 3;
    case 2:
        return Z(*c) < 0.0f ? 6 : 5;
    case 3:
        push->x = 0.0f;
        if (cross[0] >= 0.0f) {
            push->y = -scale[0] * Z(*d);
            push->z = scale[0] * Y(*d);
        } else {
            push->y = scale[0] * Z(*d);
            push->z = -scale[0] * Y(*d);
        }
        break;
    case 4:
        push->y = 0.0f;
        if (cross[1] >= 0.0f) {
            push->x = scale[1] * Z(*d);
            push->z = -scale[1] * Z(*d);
        } else {
            push->x = -scale[1] * Z(*d);
            push->z = scale[1] * Z(*d);
        }
        break;
    default:
        push->z = 0.0f;
        if (cross[2] >= 0.0f) {
            push->x = -scale[2] * Y(*d);
            push->y = scale[2] * X(*d);
        } else {
            push->x = scale[2] * Y(*d);
            push->y = -scale[2] * X(*d);
        }
        break;
    }
    return 7;
}
