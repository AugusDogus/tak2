#include "port/types.h"
#include "math/vec.h"
// Hanging bone chain (rope) embedded at +0x410 of the swing trigger; fn_800AEC94 .. fn_800AFFF4 are its members.
struct Chain {
    char p0[8];
    S32 count;               // +0x08 joints
    char pc[0x38 - 0xc];
    F32 stiffness;           // +0x38
    F32 f3c, f40;
    F32 sag;                 // +0x44
    char p48[0x5c - 0x48];
    F32 load;                // +0x5c position of the load, 0..1
    F32 weight;              // +0x60
    Vec2f swing;             // +0x64 speed split: sideways, vertical
    Vec3f vel;               // +0x6c
    char p78[0x90 - 0x78];
    Vec3f a, b;              // +0x90, +0x9c ends
    F32 len;                 // +0xa8
    F32 yaw;                 // +0xac
    char pb0[0xb8 - 0xb0];
    U32 flags;               // +0xb8: 0x80000000 loaded, 0x40000000, 0x20000000
};
extern "C" float cosf(float);    // cosf
extern "C" float sinf(float);    // sinf
struct M33 {
    F32 m[9];
    M33() {}
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
static inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
// Projection of d on the axis a.
static inline Vec3f Project(const Vec3f& a, const Vec3f& d) { return (a * Dot(a, d)).Ref() * (1.0f / LenSq(a)); }
static inline void Set(Vec2f& v, float x, float y) { v.x = x; v.y = y; }
static inline void Scale(Vec2f& v, float k) { v.x *= k; v.y *= k; }
// Splits the swing direction of an unloaded chain: the offset from pt to its start is measured along the chain's own
// sideways axis (x turned by the yaw) and along y, and the pair is scaled to length stiffness (all vertical when the
// offset is zero).
extern "C" void fn_800AF930(Chain* p, Vec3f* pt)
{
    if (p->weight != 0.0f) return;
    Vec3f d = p->a - *pt;
    Vec3f side(1.0f, 0.0f, 0.0f);
    M33 r;
    r.SetRotY(p->yaw);
    side = side * r;
    Vec3f up(0.0f, 1.0f, 0.0f);
    side = Project(side, d);
    up = Project(up, d);
    Vec2f& v = p->swing;
    Set(v, side.Length(), up.Length());
    float l = v.x * v.x + v.y * v.y;
    if (l == 0.0f) {
        v.x = 0.0f;
        v.y = p->stiffness;
        return;
    }
    l = 1.0f / sqrtf(l);
    v.x *= l;
    v.y *= l;
    Scale(v, p->stiffness);
}
