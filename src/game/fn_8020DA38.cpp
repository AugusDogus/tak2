#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037ED0C[];
extern const F32 lbl_8037ED10[];
extern const F32 lbl_8037ED14[];
extern const F32 lbl_8037ED18[];
}
extern "C" int fn_8020DA38(F32* m, F32* R, F32* sx, F32* sy, F32* sz, F32* hxy, F32* hxz, F32* hyz)
{
    float A1 = m[3] * m[8] - m[6] * m[5];
    float A0 = m[4] * m[8] - m[7] * m[5];
    float A2 = m[3] * m[7] - m[6] * m[4];
    float det = m[2] * A2 + (m[0] * A0 - m[1] * A1);
    if (det < lbl_8037ED0C[0] && det > lbl_8037ED10[0])
        return 0;
    Vec3f a = F(Vec3f, m, 0);
    Vec3f b = F(Vec3f, m, 0xc);
    Vec3f c = F(Vec3f, m, 0x18);
    float len = a.Length();
    *sx = len;
    float one = lbl_8037ED14[0];
    float inv = one / len;
    a = a * inv;
    float d1 = (a * b).Ref().Sum();
    *hxy = d1;
    Vec3f t = a * d1;
    b = b - t;
    float len2 = b.Length();
    float inv2 = one / len2;
    *sy = len2;
    b = b * inv2;
    *hxy = *hxy * inv2;
    float d2 = (a * c).Ref().Sum();
    *hxz = d2;
    float d3 = (b * c).Ref().Sum();
    *hyz = d3;
    Vec3f u = b * d3;
    Vec3f v = a * d2;
    Vec3f w = v + u;
    c = c - w;
    float len3 = c.Length();
    float inv3 = one / len3;
    *sz = len3;
    *hxz = *hxz * inv3;
    c = c * inv3;
    *hyz = *hyz * inv3;
    F(Vec3f, R, 0) = a;
    F(Vec3f, R, 0xc) = b;
    F(Vec3f, R, 0x18) = c;
    float det2 = a.x * (b.y * c.z - c.y * b.z) - a.y * (b.x * c.z - c.x * b.z) + a.z * (b.x * c.y - c.x * b.y);
    if (!(det2 >= lbl_8037ED18[0])) {
        *sx = -*sx;
        *sy = -*sy;
        *sz = -*sz;
    }
    return 1;
}
