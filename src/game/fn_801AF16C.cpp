#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
// Infinity or NaN
static inline bool IsBad(float f) { return (*(int*)&f & 0x7f800000) == 0x7f800000; }
static inline bool IsBad(const Vec3f& v) { return IsBad(v.x) || IsBad(v.y) || IsBad(v.z); }
struct M33 : public Mtx33 {
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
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
static inline bool IsBad(const M33& a)
{
    return IsBad(a.m[0]) || IsBad(a.m[1]) || IsBad(a.m[2]) || IsBad(a.m[3]) || IsBad(a.m[4]) || IsBad(a.m[5])
        || IsBad(a.m[6]) || IsBad(a.m[7]) || IsBad(a.m[8]);
}
struct Body {
    U8 pad000[0x1a0];
    F32 invMass;      // 0x1a0
    M33 inertia;      // 0x1a4
    M33 invInertia;   // 0x1c8
    U8 pad1ec[0x21c - 0x1ec];
    Vec3f center;     // 0x21c the body's state in its principal frame
    M33 orient;       // 0x228
    Vec3f vel;        // 0x24c
    Vec3f angVel;     // 0x258
    Vec3f center0;    // 0x264 the state at the start of the step
    M33 orient0;      // 0x270
    Vec3f vel0;       // 0x294
    Vec3f angVel0;    // 0x2a0
    U8 pad2ac[0x30c - 0x2ac];
    Vec3f force;      // 0x30c
    Vec3f torque;     // 0x318
    Vec3f force2;     // 0x324
    Vec3f torque2;    // 0x330
    F32 step;         // 0x33c
};
extern "C" {
void fn_801B77D8(const char*, ...);                   // warning message (format, file, line)
void fn_801B1F34(Body*, float, F32* s, F32* c);       // sine and cosine of a small angle
void fn_801B05A4(Body*);                              // derive the object's transform and velocities
}
// Rigid body: first half of the integration step. Linear: acceleration from the summed forces through the world matrix and
// the inverse mass, mid-step velocity. Angular: Euler's equations in body space, mid-step angular velocity, orientation
// advanced by the three small angles, body-space angular velocity carried into the new frame (capped at 50). Each result
// is checked for inf/NaN and reset with an assert message.
extern "C" void fn_801AF16C(Body* b, float dt)
{
    float half = dt * 0.5f;
    Vec3f a, v;
    a = (b->force + b->force2) * b->orient0 * (half * b->invMass);
    v = a + b->vel0;
    b->vel = a + v;
    if (IsBad(b->vel)) {
        Zero(b->vel);
        fn_801B77D8("WARNING - %s(%d): CG Velocity is NaN\n", "c:/dev/Avalanche/Tak2_Gamelib/physics/RigidBody.cpp", 0x73);
    }
    b->center = b->center0 + v * dt;
    if (IsBad(b->center)) {
        Zero(b->center);
        fn_801B77D8("WARNING - %s(%d): CG in World is NaN\n", "c:/dev/Avalanche/Tak2_Gamelib/physics/RigidBody.cpp", 0x80);
    }
    v.Set(-Y(b->angVel0) * Z(b->angVel0), X(b->angVel0) * Z(b->angVel0), X(b->angVel0) * Y(b->angVel0));
    a = (b->torque + b->torque2 - v * b->inertia - Cross(b->angVel0, b->angVel0 * b->inertia)) * b->invInertia;
    a = a * half;
    v = a + b->angVel0;
    Vec3f ang = v * dt;
    F32 sx, cx, sy, cy, sz, cz;
    fn_801B1F34(b, ang.x, &sx, &cx);
    fn_801B1F34(b, ang.y, &sy, &cy);
    fn_801B1F34(b, ang.z, &sz, &cz);
    M33 r;
    r.m[0] = cy * cz - sx * sy * sz;
    r.m[1] = cy * sz - sx * sy * cz;
    r.m[2] = -cx * sy;
    r.m[3] = -cx * sz;
    r.m[4] = cx * cz;
    r.m[5] = sx;
    r.m[6] = sy * cz + sx * cy * sz;
    r.m[7] = sy * sz - sx * cy * cz;
    r.m[8] = cx * cy;
    b->orient = r * b->orient0;
    if (IsBad(b->orient)) {
        b->orient.SetIdentity();
        fn_801B77D8("WARNING - %s(%d): CG to World is NaN\n", "c:/dev/Avalanche/Tak2_Gamelib/physics/RigidBody.cpp", 0xc3);
    }
    v = a + v;
    b->angVel.Set(X(v) * cy - Z(v) * cx * sy, Z(v) * sx + Y(v), Z(v) * cx * cy + X(v) * sy);
    if (IsBad(b->angVel)) {
        Zero(b->angVel);
        fn_801B77D8("WARNING - %s(%d): Omega is NaN\n", "c:/dev/Avalanche/Tak2_Gamelib/physics/RigidBody.cpp", 0xdc);
    } else {
        float d = (b->angVel * b->angVel).Ref().Sum();
        if (!(d <= 2500.0f)) b->angVel = b->angVel * (50.0f / fn_8018CF54(d));
    }
    fn_801B05A4(b);
    b->step = dt;
}
