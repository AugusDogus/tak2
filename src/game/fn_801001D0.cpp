#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_8021428C(Vec3f* eye, Vec3f* at, Vec3f* up, void* out);   // look-at; in a1=3 a2=3 a3=3
struct Mat33 : Mtx33 {
    Mat33() {}
    Mat33& operator=(const Mat33& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline Mat33 operator*(const Mat33& a, const Mat33& b)
{
    Mat33 r;
    r.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6];
    r.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7];
    r.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8];
    r.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6];
    r.m[4] = a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7];
    r.m[5] = a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8];
    r.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6];
    r.m[7] = a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7];
    r.m[8] = a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8];
    return r;
}
struct Target { char pad[0x34]; Vec3f pos; Mat33 rot; };
struct Cam { char pad[0x10]; GP(Target) target; Vec3f offset; Mat33 rot; };
// Camera fixed to the target's frame: eye = target position + local offset in the target's frame; the local
// rotation is applied in that frame, and its forward and up rows give the look-at point and the up vector.
extern "C" void fn_801001D0(Cam* c, void* out)
{
    PORT_TEMP(Vec3f, eye)(c->target->pos);
    Mat33 m = c->target->rot;
    Vec3f v = c->offset;
    v = v * m;
    eye += v;
    m = m * c->rot;
    PORT_TEMP0(Vec3f, at);
    at = m.Fwd();
    at += eye;
    PORT_TEMP0(Vec3f, up);
    up = m.Up();
    fn_8021428C(&eye, &at, &up, out);
}
