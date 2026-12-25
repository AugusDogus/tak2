// ppcdiff-run: PPC_RETF=fn_8016AFE0=0.0,fn_8026BB1C=100.0 PPC_POKE=a1+0x9f0=0x3f800000,a1+0x954=1
// ppcdiff-run: PPC_RETF=fn_8016AFE0=0.0,fn_8026BB1C=100.0 PPC_POKE=a1+0x9f0=0x3f800000,a1+0x954=0,a1+0x95c=1
// ppcdiff-run: PPC_RETF=fn_8016AFE0=0.0,fn_8026BB1C=0.5 PPC_POKE=a1+0x9f0=0x3f800000,a1+0x954=1
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Mtx33r {
    F32 m[9];
    Vec3f Row(int k) const { return Vec3f(m[k * 3], m[k * 3 + 1], m[k * 3 + 2]); }
};
struct Player {
    char pad[0x34];
    Vec3f pos;          // +0x34
    Mtx33r rot;         // +0x40
    Vec3f vel;          // +0x64
};
struct Rail;
struct Tracker {
    S32 state;
    GP(Rail) rail;
    Rail* GetRail() const { return rail; }
    void SetRail(Rail* r) { rail = r; }
};
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 airborne;       // +0x954
    S32 f958;
    S32 f95c;           // +0x95c
    char pad960[0x988 - 0x960];
    char sound[0x9c4 - 0x988];  // +0x988
    F32 slopeRate;      // +0x9c4
    char pad9c8[0x9f0 - 0x9c8];
    F32 railT;          // +0x9f0
    char pad9f4[0xa5c - 0x9f4];
    Tracker tracker;    // +0xa5c
    char pada64[0xbec - 0xa64];
    Vec3f vel;          // +0xbec
    const Vec3f& Vel() const { return vel; }
};
extern "C" {
Vec3f fn_80171310(Ride* s, int plain);
Vec3f fn_8016AD48(Rail* rail, float t);
Vec3f fn_8016ABE8(Rail* rail, float t);
float fn_8016AFE0(Vec3f* vel, Vec3f* dir, Vec3f* pos);
void fn_80173DE4(Ride* s, Vec3f dir, Vec3f up);
float fn_8026BB1C(Rail* rail);
void fn_80177E74(Tracker*, int, float);
void fn_801C0E70(char*);
int fn_801187FC(Player*, int, int, int, int, int);
}
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline int SameSign(float a, float b)
{
    if (a == 0.0f || b == 0.0f || (!(a >= 0.0f) && !(b >= 0.0f))) return 1;
    return !(a <= 0.0f) && b > 0.0f;
}

// Slide the ride along its rail (+0xa60): keep the speed +0xbec outside the dead zone, advance the rail position
// +0x9f0, turn to the rail's direction and move; at the end of the rail (or when the flag says so) leave the slide.
extern "C" void fn_80173874(Ride* s, float dt)
{
    int slope = 0;      // both switched off: no slope acceleration, no forced stop
    int stop = 0;
    int off = 0;
    if (!s->airborne && s->f95c) off = 1;
    Rail* rail = s->tracker.GetRail();
    s->vel.z = 0.0f;
    if (!(s->vel.x < 0.0f) && s->vel.x < 8.0f) s->vel.x = 8.0f;
    else if (!(s->Vel().x > 0.0f) && !(s->Vel().x <= -8.0f)) s->vel.x = -8.0f;
    Vec3f dir, vel, up, fwd, pos;
    fwd = s->player->rot.Row(0);
    vel = fn_80171310(s, 0);
    dir = fn_8016AD48(rail, s->railT);
    pos = fn_8016ABE8(rail, s->railT);
    float k = fn_8016AFE0(&vel, &dir, &pos);
    s->railT += __builtin_fabsf(s->vel.x) * dt * k;
    up.Set(0.0f, 1.0f, 0.0f);
    dir = fn_8016AD48(rail, s->railT);
    if (!(Dot(fwd, dir) >= 0.0f)) dir = Neg(dir);
    NormFast(dir);
    fn_80173DE4(s, dir, up);
    if (slope) {
        float f = s->slopeRate * Dot(dir, up);
        if (SameSign(f, s->vel.x)) s->vel.x += dt * f;
    }
    if (s->railT < 0.0f || s->railT > fn_8026BB1C(rail) || off || stop) {
        s->player->pos += s->player->vel * dt;
        if (!off) {
            fn_80177E74(&s->tracker, 0, 0.0f);
            fn_80177E74(&s->tracker, 1, 0.0f);
            fn_80177E74(&s->tracker, 2, 0.0f);
        }
        s->tracker.state = 3;
        s->tracker.SetRail(0);
        fn_801C0E70(s->sound);
        fn_801187FC(s->player, 0x2009, 0, 0, 0, 1);
    } else {
        s->player->pos = fn_8016ABE8(rail, s->railT);
    }
}
