#include "port/types.h"
#include "math/vec.h"
struct M33 {
    F32 m[9];
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
};
struct M4 {
    F32 m[16];
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[4], m[5], m[6]); }
};
struct Model {
    char pad0[0x104];
    U32 flags;                           // +0x104
};
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    M33 rot;                             // +0x40
};
struct Tracker { S32 state; };           // trick tracker
struct Ride {
    GP(Player) player;
    char pad4[0x95c - 4];
    S32 wasGrounded;                     // +0x95c
    char pad960[0x9a8 - 0x960];
    F32 drag, steer;                     // +0x9a8
    char pad9b0[0x9b4 - 0x9b0];
    F32 level;                           // +0x9b4 degrees turned toward level so far
    char pad9b8[0x9c4 - 0x9b8];
    F32 m9c4, m9c8;                      // +0x9c4
    char pad9cc[0xa5c - 0x9cc];
    Tracker tracker;                     // +0xa5c
    char pada60[0xbec - 0xa60];
    Vec3f speed;                         // +0xbec
};
struct HitRec {
    S32 obj, sub;
    Vec3f pos, nrm;                      // +8
    char rest[0x44 - 0x20];
    HitRec() { sub = 0; }
};
extern "C" {
extern F32 lbl_80406F8C;                 // radians to degrees
void fn_80176980(Ride*);
int fn_80171538(Ride*, Vec3f*, Vec3f*, HitRec*, F32*, int);   // out a4=18 a5=1   (ground probe)
void fn_80170A74(Ride*, M4*);            // out a2=16
float fn_8018BDD4(float);                // acos
void fn_80177E10(Tracker*, float, int);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline float ACos(float d)
{
    if (!(d >= -1.0f)) d = -1.0f;
    if (!(d <= 1.0f)) d = 1.0f;
    return fn_8018BDD4(d);
}
// Board ride, airborne update: turns the board toward the plane of the ground below it (at most 20 degrees per second),
// lets forward and side speed decay and adds the steering. The angle of the second axis is computed but not used.
extern "C" void fn_80175140(Ride* s, Model* model, float dt)
{
    if (s->wasGrounded) {
        fn_80176980(s);
        s->level = 0.0f;
    }
    PORT_TEMP0(M4, m);
    Vec3f normal, up, right, mup, mright, v;
    PORT_TEMP0(HitRec, rec);
    PORT_TEMP0(F32, depth);
    normal.Set(0.0f, 1.0f, 0.0f);
    Player* p = s->player;
    up = p->rot.Up();
    right = p->rot.Right();
    {
        PORT_TEMP(Vec3f, at)(p->pos);
        PORT_TEMP(Vec3f, d)(normal);
        if (fn_80171538(s, &at, &d, &rec, &depth, 0)) normal = rec.nrm;
    }
    fn_80170A74(s, &m);
    float ang = 0.0f;
    mup = m.Up();
    mright = m.Right();
    if (!(__builtin_fabsf(normal.y) <= 0.05f)) {
        v = right;
        v.y = right.y - Dot(right, normal) / normal.y;
        NormFast(v);
        ang = -(ACos(Dot(right, v)) * lbl_80406F8C) - s->level;
        if (!(Dot(right, normal) >= 0.0f)) ang = -ang;
        v = mright;
        v.y = mright.y - Dot(mright, normal) / normal.y;
        NormFast(v);
        float b = -(ACos(Dot(mright, v)) * lbl_80406F8C);
        if (!(Dot(mright, normal) >= 0.0f)) b = -b;
    }
    float d = ang * dt;
    if (!(d <= dt * 20.0f)) d = dt * 20.0f;
    if (!(d >= dt * -20.0f)) d = dt * -20.0f;
    s->level += d;
    fn_80177E10(&s->tracker, d, 2);
    if (!(s->speed.x <= 0.0f)) {
        s->speed.x -= s->drag * dt;
        if (!(s->speed.x >= 0.01f)) s->speed.x = 0.01f;
    } else if (!(s->speed.x >= 0.0f)) {
        s->speed.x += s->drag * dt;
        if (!(s->speed.x <= -0.01f)) s->speed.x = -0.01f;
    }
    if (!(Z(s->speed) <= 0.0f)) {
        SetZ(s->speed, Z(s->speed) - s->drag * dt);
        if (!(Z(s->speed) >= 0.0f)) SetZ(s->speed, 0.0f);
    } else if (!(Z(s->speed) >= 0.0f)) {
        SetZ(s->speed, Z(s->speed) + s->drag * dt);
        if (!(Z(s->speed) <= 0.0f)) SetZ(s->speed, 0.0f);
    }
    float k = s->steer * s->m9c4 * dt * (1.0f / 150.0f);
    SetY(s->speed, Y(s->speed) + k * s->m9c8);
    model->flags &= ~0x10000000;
}
