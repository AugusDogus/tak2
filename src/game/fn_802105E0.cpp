#include "port/types.h"
#include "math/vec.h"
static inline float Len(const Vec3f& v) { return fn_8018CF54((v * v).Ref().Sum()); }
static inline void Norm(Vec3f& v) { float l = Len(v); v *= 1.0f / l; }
// Fills the twelve start vertices and normalizes each of them to unit length.
extern "C" void fn_802105E0(Vec3f* o)
{
    o[0].Set(0.0f, 1.0f, 0.0f);
    o[1].Set(0.0f, -1.0f, 0.0f);
    o[2].Set(1.0f, 0.0f, 0.0f);
    o[3].Set(-1.0f, 0.0f, 0.0f);
    o[4].Set(1.0f, 1.0f, 1.0f);
    o[5].Set(-1.0f, 1.0f, 1.0f);
    o[6].Set(1.0f, -1.0f, 1.0f);
    o[7].Set(-1.0f, -1.0f, 1.0f);
    o[8].Set(0.0f, 1.0f, 0.0f);
    o[9].Set(-1.0f, 0.0f, 0.0f);
    o[10].Set(0.0f, -1.0f, 0.0f);
    o[11].Set(-1.0f, 0.0f, 0.0f);
    for (int i = 0; i < 12; i++) {
        Norm(o[i]);
        o[i] *= 1.0f;
    }
}
