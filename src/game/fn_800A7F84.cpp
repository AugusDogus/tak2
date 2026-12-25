#include "port/types.h"
#include "math/vec.h"
struct Body { char p0[0x64]; Vec3f vel; const Vec3f& Vel() const { return vel; } };
struct Rider { GP(Body) obj; F32 mass; };
struct Riders { Rider r[3]; };
struct Sprung {                          // spring-mounted platform
    char p0[0x34];
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel, spin;
    char p7c[0x134 - 0x7c];
    S32 flags;
    char p138[0x188 - 0x138];
    S32 asleep;
    char p18c[0x27c - 0x18c];
    Vec3f center, centerOff;
    char p294[0x418 - 0x294];
    Vec3f axis, anchor;
    Mtx33 frame;
    S32 empty;
    F32 mass, f45c;
    F32 ext, extVel, extAcc;             // spring extension along the axis
    Vec3f worldAnchor;
    Mtx33 worldFrame;
    Vec3f worldVel;
    char p4a8[0x4c0 - 0x4a8];
    Riders was, riders;
    S32 changed;
};
extern "C" {
void fn_800A8400(Sprung*);
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b) {
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    Vec3f r;
    SetCross(r, a, b);
    return r;
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// Something of mass `mass` (object o) lands on the sprung platform p. Unless o is already one of its (up to 3)
// riders, the platform's velocity along its spring axis becomes the momentum-weighted mean of its own and the
// lander's. The speed of the spring attachment point along the axis is stored in extVel, o joins the riders and the
// platform is woken (changed when asleep in a group, else fn_800A8400).
extern "C" void fn_800A7F84(Sprung* p, float mass, Body* o)
{
    if (!o) return;
    int slot = -1;
    for (int i = 0; i < 3; i++) {
        if (o == p->riders.r[i].obj) return;
        if (!p->riders.r[i].obj) slot = i;
    }
    Vec3f axis = p->axis * p->rot;
    float own = Dot(p->worldVel, axis);
    float his = Dot(o->Vel(), axis);
    float dv = (p->mass * own + mass * his) / (mass + p->mass) - own;
    p->worldVel += axis * dv;
    Vec3f at = p->anchor + p->axis * p->ext;
    Vec3f v = MulCol(p->rot, p->worldVel - p->vel) - Cross(p->spin, at);
    p->extVel = Dot(v, p->axis);
    if (slot >= 0) {
        p->riders.r[slot].obj = o;
        p->riders.r[slot].mass = mass;
    }
    if (p->asleep) p->changed = 1;
    else fn_800A8400(p);
}
