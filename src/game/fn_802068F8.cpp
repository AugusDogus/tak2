#include "port/types.h"
struct V3 {
    F32 x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
inline void SetDiv(V3& v, const V3& a, const V3& b) { v.Set(a.x / b.x, a.y / b.y, a.z / b.z); }
struct O { char pad[0x2c4]; V3 size; V3 base; };
extern "C" void fn_8020679C(O* o, V3* v);
// Rescales from the current size over the base size (a factor next to 1 becomes 1), after which *src is the new base.
extern "C" void fn_802068F8(O* o, V3* src)
{
    V3 v;
    V3& r = v;
    SetDiv(r, o->size, o->base);
    if (__builtin_fabsf(r.x - 1.0f) < 1e-7f) r.x = 1.0f;
    if (__builtin_fabsf(r.y - 1.0f) < 1e-7f) r.y = 1.0f;
    if (__builtin_fabsf(r.z - 1.0f) < 1e-7f) r.z = 1.0f;
    o->base = *src;
    fn_8020679C(o, &v);
}
