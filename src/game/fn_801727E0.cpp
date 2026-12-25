#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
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
struct Rail {
    char pad[0x14];
    VS3(a)
    virtual float Nearest(Vec3f p);     // slot 3
};
struct Mtx44 {
    F32 m[4][4];
    Vec3f Up() const { return Vec3f(m[1][0], m[1][1], m[1][2]); }
};
struct Tracker {
    S32 state;
    GP(Rail) rail;
    S32 f8;
    F32 yaw;            // +0xc (ride +0xa68)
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
    S32 sound;          // +0x988
    char pad98c[0x9ec - 0x98c];
    F32 railTime;       // +0x9ec
    F32 railT;          // +0x9f0
    char pad9f4[0xa5c - 0x9f4];
    Tracker tracker;    // +0xa5c
};
extern "C" {
extern const F32 lbl_80406F6C;          // 2 pi
extern F32 lbl_80406F68;                // pi
extern F32 lbl_80406F88;                // pi / 180
extern F32 lbl_80406F8C;                // 180 / pi
Vec3f fn_80171310(Ride* s, int plain);
Vec3f fn_8016AD48(Rail* rail, float t);
Vec3f fn_8016ABE8(Rail* rail, float t);
int fn_8016AE94(Rail* rail, float t, Vec3f* v);
float fn_8016AFE0(Vec3f* vel, Vec3f* dir, Vec3f* pos);
void fn_80170A74(Ride*, Mtx44*);
void fn_80173DE4(Ride* s, Vec3f dir, Vec3f up);
void fn_80177E74(Tracker*, int, float);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
int fn_801C0D14(int);
int Sfx_Play3D(const char*, Player*, float, float, S32*);
float acosf(float);               // acosf
float cosf(float);               // cosf
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    Self(r).Set(a.y * b.z - b.y * a.z, -(a.x * b.z - b.x * a.z), a.x * b.y - b.x * a.y);
    return r;
}
static inline float ToRad(float d) { return lbl_80406F88 * d; }
static inline float Clamp(float v, float lo, float hi)
{
    if (!(v >= lo)) v = lo;
    if (!(v <= hi)) v = hi;
    return v;
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Rider approaching a rail (pending grind at +0xa5c/+0xa60): drop it when the board is tilted over 90 degrees from
// the rail or the rail rejects the velocity; glide onto the nearest rail point over the remaining time; on arrival
// start the grind (state 2, sound, facing and mount animation chosen from the heading relative to the rail).
extern "C" void fn_801727E0(Ride* s, float dt)
{
    Rail* rail = s->tracker.GetRail();
    Vec3f at, d, vel;
    float t = rail->Nearest(s->player->pos);
    at = fn_8016ABE8(rail, t);
    d = at - s->player->pos;
    vel = fn_80171310(s, 0);
    Vec3f head, tan, up, side;
    Mtx44 m;
    fn_80170A74(s, &m);
    head = m.Up();
    tan = fn_8016AD48(rail, t);
    up.Set(0.0f, 1.0f, 0.0f);
    side = Cross(tan, up);
    up = Cross(side, tan);
    if (!(Dot(head, up) >= cosf(ToRad(90.0f)))) {
        s->tracker.state = 0;
        s->tracker.SetRail(0);
    }
    if (fn_8016AE94(rail, t, &vel)) {
        s->tracker.state = 0;
        s->tracker.SetRail(0);
        return;
    }
    Vec3f dir, top, pos;
    top.Set(0.0f, 1.0f, 0.0f);
    dir = fn_8016AD48(rail, t);
    pos = fn_8016ABE8(rail, t);
    if (!(fn_8016AFE0(&vel, &dir, &pos) >= 0.0f)) dir = Neg(dir);
    NormFast(dir);
    if (s->railTime < 0.0f || !(LenSq(d) >= 0.05f * 0.05f)) {
        Vec3f fwd, flat, go;
        go = fn_80171310(s, 0);
        Self(go).y = 0.0f;
        if (LenSq(go) == 0.0f) go = fn_80171310(s, 0);
        NormFast(go);
        s->tracker.state = 2;
        s->tracker.SetRail(rail);
        if (!fn_801C0D14(s->sound)) Sfx_Play3D("wood_grind", s->player, 1.0f, 0.0f, &s->sound);
        s->railT = t;
        fwd = s->player->rot.Row(0);
        if (!(Dot(go, dir) >= 0.0f)) fwd = Neg(fwd);
        Self(fwd).y = 0.0f;
        NormFast(fwd);
        flat = dir;
        Self(flat).y = 0.0f;
        NormFast(flat);
        float a = acosf(Clamp(Dot(flat, fwd), -1.0f, 1.0f));
        a = WrapPi(-(a * lbl_80406F8C + s->tracker.yaw) * lbl_80406F88) * lbl_80406F8C;
        int anim;
        float turn;
        if (!(a <= -45.0f) && !(a >= 45.0f)) {
            anim = 0x1b09;
            turn = 0.0f;
        } else if (!(a > -45.0f) && !(a <= -135.0f)) {
            anim = 0x1c09;
            turn = 85.0f;
        } else if (!(a < 45.0f) && !(a >= 135.0f)) {
            anim = 0x1d09;
            turn = -85.0f;
        } else {
            anim = 0x1e09;
            turn = 180.0f;
        }
        fn_80173DE4(s, dir, top);
        fn_80177E74(&s->tracker, 0, 0.0f);
        fn_80177E74(&s->tracker, 2, 0.0f);
        fn_80177E74(&s->tracker, 1, turn);
        CAvatar_StartAnimation(s->player, anim, 0, 0, 0, 1);
    } else {
        if (!(dt <= s->railTime)) {
            s->player->pos += d;
        } else {
            d *= 1.0f / s->railTime;
            s->player->pos += d * dt;
        }
        s->player->pos += dir * vel.Length() * dt;
        s->railTime -= dt;
    }
}
