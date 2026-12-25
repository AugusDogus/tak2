#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) { x = a; y = b; z = c; }
    V3 Set(float a, float b, float c) { x = a; y = b; z = c; return *this; }   // by value, like the other setters
    V3 operator-(const V3& o) const { return V3(x - o.x, y - o.y, z - o.z); }
};
struct Mtx44 {
    F32 m[16];
    void Transform(V3& d, const V3& v) const {
        d.Set(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
              v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
              v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
    }
};
struct Seg { V3 a, b; };
struct Water { char pad[0x4c]; Mtx44 toLocal; };
extern "C" int fn_802FB12C(Water*, Seg*, V3*, V3*);
extern "C" int fn_802FAB84(Water* o, Seg* seg, V3* out)
{
    Seg s;
    o->toLocal.Transform(s.a, seg->a);
    o->toLocal.Transform(s.b, seg->b);
    V3 d = s.b - s.a;
    return fn_802FB12C(o, &s, &d, out);
}
