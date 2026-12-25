#include "port/types.h"
#include "math/vec.h"
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    char p40[0x24];
    Vec3f vel;                           // +0x64
    char p70[0x304];
    Vec3f oldPos;                        // +0x374
    char p380[0x24];
    Vec3f oldVel;                        // +0x3a4
};
struct Rail { char p0[0x504]; S32 f504; };
struct Zip {
    GP(Actor) pl;
    S32 f4;
    U32 flags;                           // +0x08: 0x80000000 = at full speed, 0x40000000 = facing along the rail
    GP(Rail) rail;                       // +0x0c
    char p10[0x10];
    Vec3f accel;                         // +0x20
    F32 speed;                           // +0x2c
    Vec3f dir;                           // +0x30
    char p3c[0x18];
    S32 sound;                           // +0x54
};
extern "C" {
void fn_80153FC4(Zip*, float);
int fn_801C0D58(int handle, float vol);
}
static inline float LenSq(const Vec3f& a) { return (a * a).Ref().Sum(); }
static inline void NormFast(Vec3f& r)
{
    float l = r.Length();
    r *= 1.0f / l;
}
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
// Slide / zip-line step f(s, dt): on a guided section (target s+0xc flagged) the velocity is the guide direction
// (s+0x30) times the signed speed s+0x2c; otherwise the velocity accelerates by s+0x20 (capped at 8, which latches
// the top flag of s+8) and the slide sound follows the speed. The position is the anchor (own+0x374) plus the step,
// and the signed travelled distance is passed on.
extern "C" void fn_80153634(Zip* s, float dt)
{
    if (!s->rail) return;
    int back = 0;
    if (s->rail->f504 < 0) {
        s->pl->vel = s->dir * s->speed;
        back = s->speed < 0.0f;
        if (!(s->flags & 0x40000000)) {
            Flip(s->pl->vel);
            back = back == 1 ? 0 : 1;
        }
    } else if (!(s->flags & 0x80000000)) {
        s->pl->vel = s->pl->oldVel + s->accel * dt;
        if (LenSq(s->pl->vel) >= 64.0f) {
            NormFast(s->pl->vel);
            s->pl->vel *= 8.0f;
            s->flags |= 0x80000000;
        }
        fn_801C0D58(s->sound, LenSq(s->pl->vel) * 0.015625f);
    }
    s->pl->pos = s->pl->oldPos + s->pl->vel * dt;
    float len = (s->pl->oldPos - s->pl->pos).Length();
    if (back) len = -len;
    fn_80153FC4(s, len);
}
