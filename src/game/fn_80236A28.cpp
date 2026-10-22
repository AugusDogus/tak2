#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_803A81F4[];
extern const F32 lbl_8037FB60[];
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    return Vec3f(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
}
static inline float Dot(const Vec3f& n, const Vec3f& c)
{
    Vec3f p(n.x * c.x, n.y * c.y, n.z * c.z);
    return p.x + p.y + p.z;
}
extern "C" int fn_80236A28(char* o, Vec3f* p)
{
    char* V = lbl_803A81F4[F(unsigned char, o, 0x1f)];
    int a = F(int, o, 0x14);
    int b = F(int, o, 0x18);
    int c = F(unsigned char, o, 0x1c) | (F(unsigned char, o, 0x1d) << 8) | (F(unsigned char, o, 0x1e) << 16);
    Vec3f& A = F(Vec3f, V, a * 12);
    Vec3f ap(p->x - A.x, p->y - A.y, p->z - A.z);
    Vec3f ab(F(float, V, b * 12) - A.x, F(float, V, b * 12 + 4) - A.y, F(float, V, b * 12 + 8) - A.z);
    Vec3f n = F(Vec3f, o, 8);
    Vec3f x1 = Cross(ab, ap);
    Vec3f cr1 = x1;
    float d1 = Dot(n, cr1);
    if (!(d1 >= lbl_8037FB60[0]))
        return 0;
    Vec3f ac(F(float, V, c * 12) - A.x, F(float, V, c * 12 + 4) - A.y, F(float, V, c * 12 + 8) - A.z);
    Vec3f x2 = Cross(ap, ac);
    Vec3f cr2 = x2;
    float d2 = Dot(n, cr2);
    if (d2 < lbl_8037FB60[0])
        return 0;
    float tot = d1 + d2;
    Vec3f x3 = Cross(ab, ac);
    Vec3f cr3 = x3;
    float d3 = Dot(n, cr3);
    return tot <= d3;
}
