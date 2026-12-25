#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Normalises v; false (v unchanged) when it has no length.
inline bool Normalize(Vec3f& v) {
    float l = v.Length();
    if (IsZero(l, VEC_ONE)) return false;
    v *= VEC_ONE / l;
    return true;
}
// Pushes the normalised channel vector (z first).
extern "C" void Math__Vector3SafeNormalize(void* o, int ch) {
    Vec3f v;
    Vec3f& r = v;
    v.x = ts_PopFloat(o, ch);
    r.y = ts_PopFloat(o, ch);
    r.z = ts_PopFloat(o, ch);
    Normalize(r);
    Vec3f& q = v;
    ts_PushFloat(o, ch, q.z);
    ts_PushFloat(o, ch, q.y);
    ts_PushFloat(o, ch, v.x);
}
