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
// Matrix times column vector
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline void Add(Vec3f& r, const Vec3f& v) { r += v.Ref(); }
// Result of a tire force model, 0x2c bytes.
struct TireForce {
    Vec3f force;                    // +0x00 (wheel space)
    Vec3f moment;                   // +0x0c
    Vec3f slip;                     // +0x18
    F32 f24;
    U8 model;                       // +0x28 which force model made it
};
struct Wheel {
    char p0[0xa4];
    S32 fa4;                        // +0xa4
    char pa8[4];
    S32 fac;                        // +0xac
    Vec3f force;                    // +0xb0 force on the body, world space
    char pbc[0xf0 - 0xbc];
    Vec3f pos;                      // +0xf0
    const Vec3f& Force() const { return force; }
    const Vec3f& Pos() const { return pos; }
    bool Locked() const { return fa4 || fac; }
};
struct Vehicle {
    char p0[0x1ec];
    Vec3f center;                   // +0x1ec
    Mtx33 orient;                   // +0x1f8
    char p21c[0x30c - 0x21c];
    Vec3f force;                    // +0x30c (body space)
    Vec3f torque;                   // +0x318 (body space)
    char p324[0x580 - 0x324];
    F32 speed;                      // +0x580
    char p584[0x2bc8 - 0x584];
    S32 frozen;                     // +0x2bc8
    // Add a force applied at a world point.
    void AddForce(const Vec3f& f, const Vec3f& p)
    {
        Vec3f bf = MulCol(orient, f);
        Add(force, bf);
        torque += Cross(MulCol(orient, p - center), bf);
    }
};
extern "C" {
void fn_800EC6F0(Wheel*);
int fn_800ECE60(Wheel*, F32* lo, F32* hi, TireForce*, float);
int fn_800ED060(Wheel*, Vec3f*, F32* lo, F32* hi, float, TireForce*);
int fn_800ED140(Wheel*, float, float, TireForce*);
int fn_800ED2E0(Wheel*, TireForce*, float, float);
void fn_800ED52C(Wheel*, TireForce*);
}
// Vehicle wheel step: pick the wheel's force model (three solvers tried in turn; the first two must also bracket the
// vehicle speed), apply it to the wheel, and unless the vehicle is frozen accumulate the wheel force, rotated into body
// space, into the body force and its moment about the centre into the torque.
extern "C" void fn_800E5EB8(Vehicle* o, Wheel* w, float dt)
{
    PORT_TEMP0(TireForce, f);
    PORT_TEMP0(F32, lo);
    PORT_TEMP0(F32, hi);
    fn_800EC6F0(w);
    if (!(fn_800ECE60(w, &lo, &hi, &f, dt) && (w->Locked() || (o->speed >= lo && o->speed <= hi))) &&
        !(fn_800ED060(w, &f.slip, &lo, &hi, dt, &f) && (w->Locked() || (o->speed >= lo && o->speed <= hi)))) {
        if (!fn_800ED140(w, o->speed, dt, &f)) fn_800ED2E0(w, &f, o->speed, dt);
    }
    if (o->speed == 0.0f) Zero(f.force);
    PORT_TEMP(TireForce, applied)(f);
    fn_800ED52C(w, &applied);
    if (!o->frozen) {
        o->AddForce(w->Force(), w->Pos());
    }
}
