// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: vsret=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    Self(r).Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
    return r;
}
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
static inline float Clamp(float v, float lo, float hi)
{
    if (!(v >= lo)) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
struct Mat3 {
    F32 m[9];
    Vec3f Row(int i) const { return Vec3f(m[i * 3], m[i * 3 + 1], m[i * 3 + 2]); }
    void SetRow(int i, const Vec3f& v) { m[i * 3] = v.x; m[i * 3 + 1] = v.y; m[i * 3 + 2] = v.z; }
};
struct Up { char p0[0x14]; VS2(a) virtual Vec3f Normal(float t); };         // surface below the walker
struct Path { char p0[0x14]; VS1(a) virtual Vec3f At(float s); };
extern "C" float fn_8026BB1C(Path*);                                  // length of the path
struct Walker {
    char p0[0x34];
    Vec3f pos;
    Mat3 rot;
    char p64[0x70 - 0x64];
    Vec3f vel;
    char p7c[0x410 - 0x7c];
    GP(Up) ground;
    char p414[0x428 - 0x414];
    F32 time;
    char p42c[0x698 - 0x42c];
    F32 start;
    GP(Path) path;
    F32 speed;
};

// Turns the walker toward the point its path (+0x69c) reaches at the current time: up comes from the ground, the
// side axis is up x direction, flipped to stay near the old side axis. Does nothing when the point is below.
extern "C" void fn_800F42A4(Walker* p)
{
    Zero(p->vel);
    float t = p->time;
    p->start = t;
    Vec3f up = p->ground->Normal(t);
    Vec3f old;
    old = p->rot.Row(0);
    Vec3f to = p->path->At(Clamp(p->start * p->speed, 0.0f, fn_8026BB1C(p->path)));
    Vec3f dir = to - p->pos;
    if (dir.y < 0.0f) return;
    Norm(dir);
    Vec3f side = Cross(up, dir);
    Norm(side);
    if (Dot(side, old) < 0.0f) side *= -1.0f;
    Vec3f fwd = Cross(up, side);
    if (side.y < 0.0f) return;
    p->rot.SetRow(0, Unit(side));
    p->rot.SetRow(1, Unit(fwd));
    p->rot.SetRow(2, Unit(up));
}
