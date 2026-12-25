#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Normalises v; false (v unchanged) when it has no length.
inline bool Normalize(Vec3f& v) {
    float l = v.Length();
    if (IsZero(l, VEC_ONE)) return false;
    v *= VEC_ONE / l;
    return true;
}
// Pushes the normalised channel vector (z first).
extern "C" void fn_801E0F3C(void* o, int ch) {
    Vec3f v;
    Vec3f& r = v;
    v.x = fn_802AB6B8(o, ch);
    r.y = fn_802AB6B8(o, ch);
    r.z = fn_802AB6B8(o, ch);
    Normalize(r);
    Vec3f& q = v;
    fn_802AB5A4(o, ch, q.z);
    fn_802AB5A4(o, ch, q.y);
    fn_802AB5A4(o, ch, v.x);
}
