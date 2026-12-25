#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
}
struct M33 : Mtx33 {
    // Rotation about x, then z, then y.
    void SetEuler(const Vec3f& a)
    {
        float x = a.x;
        float sa = fn_8018D424(x), ca = fn_8018D25C(x);
        float y = a.y;
        float sb = fn_8018D424(y), cb = fn_8018D25C(y);
        float z = a.z;
        float sc = fn_8018D424(z), cc = fn_8018D25C(z);
        m[0] = cb * cc;
        m[1] = sc;
        m[2] = -sb * cc;
        m[3] = -ca * cb * sc + sa * sb;
        m[4] = ca * cc;
        m[5] = ca * sb * sc + sa * cb;
        m[6] = sa * cb * sc + ca * sb;
        m[7] = -sa * cc;
        m[8] = -sa * sb * sc + ca * cb;
    }
};
// Rotates the vector argument by the Euler angles argument (both z first) and pushes the result.
extern "C" void fn_801E136C(void* o, int ch)
{
    Vec3f v;
    Vec3f r;
    Vec3f ang;
    M33 m;
    Vec3f& p = v;
    ang.z = fn_802AB6B8(o, ch);
    ang.y = fn_802AB6B8(o, ch);
    ang.x = fn_802AB6B8(o, ch);
    p.z = fn_802AB6B8(o, ch);
    p.y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    m.SetEuler(ang);
    r = v * m;
    fn_802AB5A4(o, ch, r.x);
    fn_802AB5A4(o, ch, r.y);
    fn_802AB5A4(o, ch, r.z);
}
