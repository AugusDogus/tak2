#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Rope;
struct State;
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
extern "C" {
extern Clock gTime;               // game clock
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F70;           // pi / 2
void fn_801550F8(char*, float);
void fn_8015FEE8(State*);
Vec3f fn_8015E00C(State*);               // tongue root
float fn_8000BD2C(const Vec3f& start, Vec3f* cur, Vec3f* target, float speed, float limit);
void fn_8000C024(Rope*, const Vec3f& a, Vec3f* b);
Vec3f fn_8020FFEC(float ang, const Vec3f& v, const Vec3f& axis);
int fn_802A4D94(Rope*);
float sinf(float);                // sinf
float cosf(float);                // cosf
float acosf(float);                // acosf
float atan2f(float, float);         // atan2f
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float LenXZ(const Vec3f& v) { return sqrtf(v.x * v.x + v.z * v.z); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float Max(float a, float b) { if (!(a >= b)) return b; return a; }
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float ACos(float c)
{
    if (!(c >= -1.0f)) c = -1.0f;
    if (!(c <= 1.0f)) c = 1.0f;
    return acosf(c);
}
static inline void Approach(F32& v, float z, float d)
{
    if (v > z) {
        v -= d;
        if (v < z) v = z;
    } else if (v < z) {
        v += d;
        if (v > z) v = z;
    }
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
struct Hook { char p0[0xc]; virtual void S0(); virtual void Say(const char*); };
struct Player { char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char p70[0xa8 - 0x70]; GP(Hook) hook; };
struct Beast {
    char p0[0x27f4];
    S32 xMode;
    F32 xV;
    char p27fc[0x2824 - 0x27fc];
    S32 flapping;
    char p2828[0x1c];
    Vec3f pos;                           // +0x2844
    void SetX(int m, float v) { xMode = m; xV = v; }
};
extern "C" void fn_80136478(Beast*);
extern "C" int CAvatar_StartAnimation(Player*, int, int, int, int, int);   // start a move
struct State {
    GP(Player) player;
    char p4[0xf0 - 4];
    GP(Beast) beast;
    char pf4[0x104 - 0xf4];
    S32 moving;
    F32 speed;
    char p10c[4];
    char bound[0x5c];                    // +0x110
    S32 phase;
    char p170[0x188 - 0x170];
    S32 locked;
    GP(Rope) rope;
    Vec3f tip;                           // +0x190
    Vec3f target;                        // +0x19c
    U32 kind;
    F32 range;                           // squared
    Vec3f dir;                           // +0x1b0
    char p1bc[4];
    F32 length, reach;                   // +0x1c0
    F32 f1c8;
    Vec3f axis;                          // +0x1cc
    F32 angle;
    Vec3f arm;                           // +0x1dc
    F32 swing;
    F32 side;                            // direction of the swing, 1 or -1
    F32 f1f0;
    F32 turn;
    void SetMove(int m, float v) { moving = m; speed = v; }
};
// Tongue whip state (+0x16c): 1 throw (wait for the tip), 3 attach and set the pendulum up, 2 reel in, 4 swing, 5 release;
// every state then updates the tongue (length +0x1c0) and drops it when it has gone slack on release.
extern "C" void fn_8015F2AC(State* s)
{
    fn_80136478(s->beast);
    fn_801550F8(s->bound, 1.0f);
    fn_8015FEE8(s);
    if (s->phase == 0) return;
    float speed, limit;
    switch (s->phase) {
    case 1:
        speed = 30.0f;
        limit = 15.0f;
        if (s->length >= s->reach) {
            if (s->locked) {
                if (s->kind <= 1) {
                    s->phase = 3;
                    s->f1c8 = 0.0f;
                } else {
                    s->phase = 2;
                    CAvatar_StartAnimation(s->player, 0x4304, 1, 1, 0, 1);
                }
                s->player->hook->Say("tongue_impact");
            } else {
                s->phase = 5;
            }
        }
        s->SetMove(1, 0.0f);
        break;
    case 3:
        s->arm = s->player->pos - s->target;
        if (LenSq(s->arm) < s->range) {
            s->phase = 4;
            s->arm = s->player->pos - s->target;
            Vec3f down(0.0f, -1.0f, 0.0f);
            Vec3f u = s->arm;
            NormFast(u);
            s->axis = Cross(u, down);
            s->angle = 0.0f;
            s->side = 1.0f;
            s->swing = ACos(Dot(u, down));
            if (s->kind == 1) {
                Vec3f d = Cross(s->dir, down);
                s->turn = Atan2(d.x, d.z) - Atan2(X(s->axis), Z(s->axis));
            }
        }
    case 2: {
        s->tip = s->target;
        speed = -1e-6f;
        limit = 0.0f;
        s->f1f0 = 7.5f;
        s->SetMove(1, 7.5f);
        s->beast->SetX(0, 7.5f);
        Vec3f d = s->target - s->player->pos;
        if (LenSq(d) < 1.0f) s->phase = 5;
        NormFast(d);
        s->player->vel = d * 7.5f;
        if (Y(d) > 0.0f) s->beast->flapping = 0;
        break;
    }
    case 4: {
        s->tip = s->target;
        speed = -1e-6f;
        limit = 0.0f;
        s->beast->flapping = 0;
        float dt = gTime.dt;
        float w = cosf(s->angle / (s->swing * 2.0f) * lbl_80406F68 - lbl_80406F70);
        w = Max(w, 0.0f);
        float k = dt * 0.5f;
        float h = s->side * 0.5f;
        s->angle += k * lbl_80406F68 * s->side * w + dt * h;
        if (s->angle > s->swing * 2.0f) s->side = -1.0f;
        if (s->angle < 0.0f) s->side = 1.0f;
        if (s->kind == 1 && __builtin_fabsf(s->turn) >= 1e-7f) {
            float old = s->turn;
            Approach(s->turn, 0.0f, dt * w);
            Mtx33 M;
            SetRotY(M, old - s->turn);
            s->axis = s->axis * M;
            s->arm = s->arm * M;
        }
        Vec3f a = fn_8020FFEC(s->angle, s->arm, s->axis);
        Vec3f p = a + s->target;
        s->player->vel = (p - s->player->pos) * (1.2f / dt);
        float v = LenXZ(s->player->vel);
        s->f1f0 = v;
        s->SetMove(1, v);
        s->beast->SetX(0, v);
        s->player->pos = p;
        s->beast->pos = p;
        break;
    }
    case 5:
        speed = -20.0f;
        limit = 0.0f;
        break;
    }
    {
        PORT_TEMP(Vec3f, hand)(fn_8015E00C(s));
        s->length = fn_8000BD2C(hand, &s->tip, &s->target, speed, limit);
    }
    {
        Rope* rope = s->rope;
        PORT_TEMP(Vec3f, hand)(fn_8015E00C(s));
        fn_8000C024(rope, hand, &s->tip);
    }
    if (speed < 0.0f && s->length < 1.0f) {
        if (s->rope) fn_802A4D94(s->rope);
        s->rope = 0;
        s->phase = 0;
        CAvatar_StartAnimation(s->player, 0x100, 1, 1, 0, 1);
    }
}
