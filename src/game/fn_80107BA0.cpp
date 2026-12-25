#include "port/types.h"
#include "math/vec.h"
extern "C" float powf(float, float);   // pow
extern "C" int fn_8018123C(float, float);     // |a| below b
struct Cam { char p0[0x80]; Vec3f goal; Vec3f pos;
    Vec3f Pos() const { return pos; } Vec3f Goal() const { return goal; } };
struct Spring { char p0[8]; F32 mass, damping, power; Vec3f vel; };
static inline float Sign(float v)
{
    if (fn_8018123C(v, 1e-07f)) return 0.0f;
    if (!(v <= 0.0f)) return 1.0f;
    return -1.0f;
}
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Camera spring step: pulls the current point toward the goal with a force |offset|^power per axis;
// velocity = velocity * damping + force / mass * dt, cleared when both it and the impulse are small.
// Returns the moved point.
extern "C" Vec3f fn_80107BA0(Spring* s, Cam* o, float dt)
{
    Vec3f p = o->Pos();
    Vec3f g = o->Goal();
    Vec3f d = g - p;
    Vec3f a = Abs(d);
    d.Set(powf(a.x, s->power) * Sign(d.x), powf(a.y, s->power) * Sign(d.y), powf(a.z, s->power) * Sign(d.z));
    Vec3f f = d * (1.0f / s->mass);
    Vec3f dv = f * dt;
    if (!(LenSq(s->vel) >= 0.01f) && !(LenSq(dv) >= 0.01f))
        Zero(s->vel);
    else
        s->vel = s->vel * s->damping + dv;
    return p + s->vel * dt;
}
