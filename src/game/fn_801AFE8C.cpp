#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
struct M33 : public Mtx33 {
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33 operator*(const M33& b) const
    {
        M33 r;
        r.m[0] = m[0] * b.m[0] + m[1] * b.m[3] + m[2] * b.m[6];
        r.m[1] = m[0] * b.m[1] + m[1] * b.m[4] + m[2] * b.m[7];
        r.m[2] = m[0] * b.m[2] + m[1] * b.m[5] + m[2] * b.m[8];
        r.m[3] = m[3] * b.m[0] + m[4] * b.m[3] + m[5] * b.m[6];
        r.m[4] = m[3] * b.m[1] + m[4] * b.m[4] + m[5] * b.m[7];
        r.m[5] = m[3] * b.m[2] + m[4] * b.m[5] + m[5] * b.m[8];
        r.m[6] = m[6] * b.m[0] + m[7] * b.m[3] + m[8] * b.m[6];
        r.m[7] = m[6] * b.m[1] + m[7] * b.m[4] + m[8] * b.m[7];
        r.m[8] = m[6] * b.m[2] + m[7] * b.m[5] + m[8] * b.m[8];
        return r;
    }
};
struct Body {
    U8 pad000[0x34];
    Vec3f pos;        // 0x34 the object's transform and velocities
    M33 rot;          // 0x40
    Vec3f linVel;     // 0x64
    Vec3f rotVel;     // 0x70
    U8 pad07c[0x1ec - 0x7c];
    Vec3f offset;     // 0x1ec centre of mass in object space
    M33 toObject;     // 0x1f8 principal axes in object space
    Vec3f center;     // 0x21c the body's state in its principal frame
    M33 orient;       // 0x228
    Vec3f vel;        // 0x24c
    Vec3f angVel;     // 0x258
    U8 pad264[0x2ac - 0x264];
    Vec3f shapePos;   // 0x2ac shape transform in the world
    M33 shapeRot;     // 0x2b8
    Vec3f shapeOff;   // 0x2dc shape transform in object space
    M33 shapeAxes;    // 0x2e8
};
// M * v (v as a column vector), which is v * transpose(M)
static inline Vec3f operator*(const M33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// Derive the body state and the shape's transform from the object's transform and velocities
// (the inverse of fn_801B05A4).
extern "C" void fn_801AFE8C(Body* o)
{
    o->center = o->pos + o->offset * o->rot;
    o->orient = o->toObject * o->rot;
    o->vel = o->linVel + Cross(o->rotVel, o->offset) * o->rot;
    o->angVel = o->toObject * o->rotVel;
    o->shapePos = o->pos + o->shapeOff * o->rot;
    o->shapeRot = o->shapeAxes * o->rot;
}
