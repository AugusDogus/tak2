#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
extern "C" int fn_802FB12C(char*, V3*, V3*, int);
static inline V3 Tx(const V3& v, const F32* m)
{
    return V3(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12], v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13], v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}
extern "C" int fn_802FAB84(char* o, V3* seg, int arg)
{
    F32* m = (F32*)(o + 0x4c);
    V3 a = Tx(seg[0], m);
    V3 b = Tx(seg[1], m);
    V3 d(b.x - a.x, b.y - a.y, b.z - a.z);
    return fn_802FB12C(o, &a, &d, arg);
}
