#include "port/types.h"
#include "math/vec.h"
extern "C" { extern F32 lbl_803D5280[]; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline void Negate(Vec3f& v) { v = -v; }
struct M44 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
static inline Vec3f MulCol(const M44& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[0][1] + v.z * M.m[0][2],
                 v.x * M.m[1][0] + v.y * M.m[1][1] + v.z * M.m[1][2],
                 v.x * M.m[2][0] + v.y * M.m[2][1] + v.z * M.m[2][2]);
}
struct Tracker {
    GP(M44) view;
    Vec3f pos;
    F32 time;
    Vec3f vel;
    F32 speed;
};
// Tracks the eye position of a view matrix and its smoothed velocity.
extern "C" void fn_8025DFCC(Tracker* o)
{
    Vec3f t;
    Vec3f pos = o->view->Pos();
    t = pos;
    pos = MulCol(*o->view, t);
    Negate(pos);
    Vec3f d;
    d = pos - o->pos;
    float now = lbl_803D5280[0];
    if (!(LenSq(d) <= 900.0f)) {
        Zero(o->vel);
        o->speed = 0.0f;
    } else {
        float dt = now - o->time;
        if (!(__builtin_fabsf(dt) < 0.0000001f)) {
            Vec3f v;
            v = d * (1.0f / dt);
            o->vel = v * 0.99f + o->vel * (1.0f - 0.99f);
            o->speed = o->vel.Length();
        }
    }
    o->pos = pos;
    o->time = now;
}
