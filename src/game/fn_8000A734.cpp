#include "port/types.h"
#include "math/vec.h"
struct Model { char p0[0x104]; U32 flags; };
struct Actor {
    char p0[0x34];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Model) model;
    char p84[0x2a0 - 0x84];
    Vec3f ang;
    char p2AC[0x534 - 0x2ac];
    F32 gravity;
};
struct Script { char p0[0xc8]; GP(Actor) self; };
struct Hit { Vec3f pos, normal; GP(char) surface; };
struct Segment { Vec3f a, b; Segment(const Vec3f& x, const Vec3f& y) : a(x), b(y) {} };
extern "C" {
extern GP(void) gWater;
extern GP(void) gSplashes;
float sinf(float);
float cosf(float);
float fn_801B6C44(float, float, float, float);       // ballistic range
int fn_802DD678(void*, Segment*, Hit*, int);       // ray vs world
int fn_802FC184(void*, Segment*, Hit*, int);       // ray vs objects (-1: none)
void ts_PushFloat(void*, void*, float);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void ReturnVec(void* a, void* b, const Vec3f& v) {
    ts_PushFloat(a, b, v.x);
    ts_PushFloat(a, b, v.y);
    ts_PushFloat(a, b, v.z);
}

// Script: predicted landing point of a jump along the caller's heading (30 deg launch at speed
// 10). Returns the point; (0, 0, 0) and flag 0x100 if there is no ground there.
extern "C" void Gator__GetLeaperGuard2Position(Script* a, void* b) {
    Actor* self = a->self;
    Vec3f p = self->pos;
    Vec3f& ang = self->ang;
    Vec3f dir(sinf(ang.y), 0.0f, cosf(ang.y));
    float pitch = 0.5235987306f;
    dir *= cosf(pitch) * 10.0f;
    dir.y = sinf(pitch) * 10.0f;
    float t = fn_801B6C44(0.0f, 0.0f, dir.y, self->gravity);
    Vec3f& rd = dir;
    rd.y = 0.0f;
    p += dir * t;
    Hit hit;
    Segment s(p, p);
        Vec3f& rp = p;
    s.a.y = rp.y + 5.0f;
    s.b.y = rp.y - 5.0f;
    if (!fn_802DD678(gWater, &s, &hit, 0) && fn_802FC184(gSplashes, &s, &hit, 0) == -1) {
        Zero(p);
        self->model->flags |= 0x100;
    }
    ReturnVec(a, b, p);
}
