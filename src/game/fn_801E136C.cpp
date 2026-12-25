#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
float sinf(float);   // sinf
float cosf(float);   // cosf
}
struct M33 : Mtx33 {
    // Rotation about x, then z, then y.
    void SetEuler(const Vec3f& a)
    {
        float x = a.x;
        float sa = sinf(x), ca = cosf(x);
        float y = a.y;
        float sb = sinf(y), cb = cosf(y);
        float z = a.z;
        float sc = sinf(z), cc = cosf(z);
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
extern "C" void RotateVector(void* o, int ch)
{
    Vec3f v;
    Vec3f r;
    Vec3f ang;
    M33 m;
    Vec3f& p = v;
    ang.z = ts_PopFloat(o, ch);
    ang.y = ts_PopFloat(o, ch);
    ang.x = ts_PopFloat(o, ch);
    p.z = ts_PopFloat(o, ch);
    p.y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    m.SetEuler(ang);
    r = v * m;
    ts_PushFloat(o, ch, r.x);
    ts_PushFloat(o, ch, r.y);
    ts_PushFloat(o, ch, r.z);
}
