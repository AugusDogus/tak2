#include "port/types.h"
#include "math/vec.h"
struct M33 : Mtx33 {
    M33() {}
    M33(const M33& b) { *(Mtx33*)this = b; }
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33 operator*(const M33& r) const {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        return t;
    }
};
struct Rider { S32 obj; F32 mass; };
struct Riders { Rider r[3]; };
struct Flags { S32 bits; };              // a one-word class in the original
struct Sprung {                          // spring-mounted platform
    char p0[0x34];
    Vec3f pos;
    M33 rot;
    Vec3f vel, spin;
    char p7c[0x134 - 0x7c];
    S32 flags;
    char p138[0x27c - 0x138];
    Vec3f center, centerOff;
    char p294[0x418 - 0x294];
    Vec3f axis, anchor;
    M33 frame;
    S32 empty;
    F32 mass, f45c;
    F32 ext, extVel, extAcc;             // spring extension along the axis
    Vec3f worldAnchor;
    M33 worldFrame;
    Vec3f worldVel;
    char p4a8[0x4c0 - 0x4a8];
    Riders was, riders;
};
extern "C" {
extern Flags lbl_80405BEC, lbl_80405C00;
void fn_800A83B0(Sprung*);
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
// The riders of platform o changed: recompute the sprung mass. An empty platform settles at once (extension 0): refresh
// the world-space attachment point, frame, velocity and centre. The word at +0x134 tells the two states apart.
extern "C" void fn_800A8400(Sprung* o)
{
    o->was = o->riders;
    fn_800A83B0(o);
    if (o->empty) {
        o->ext = 0.0f;
        o->extVel = 0.0f;
        o->extAcc = 0.0f;
        Vec3f p = o->anchor + o->axis * o->ext;
        o->worldAnchor = p * o->rot + o->pos;
        o->worldFrame = o->frame * o->rot;
        o->worldVel = (Cross(o->spin, p) + o->axis * o->extVel) * o->rot + o->vel;
        o->center = o->centerOff * o->worldFrame + o->worldAnchor;
        o->flags = lbl_80405BEC.bits;
    } else {
        o->flags = lbl_80405C00.bits;
    }
}
