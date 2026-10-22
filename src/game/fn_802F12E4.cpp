#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
extern "C" {
extern const F32 lbl_8038A324[];
float fn_8018CF54(float);
}
static inline V3 Cross(const V3& a, const V3& b)
{
    return V3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
extern "C" void fn_802F12E4(V3* a, V3* b, char* o)
{
    V3 c = Cross(*a, *b);
    V3 sq(c.x * c.x, c.y * c.y, c.z * c.z);
    float k = lbl_8038A324[0] / fn_8018CF54(sq.x + sq.y + sq.z);
    V3 n(c.x * k, c.y * k, c.z * k);
    V3 d = Cross(n, *a);
    *(V3*)o = n;
    *(V3*)(o + 0x10) = *a;
    *(V3*)(o + 0x20) = d;
}
