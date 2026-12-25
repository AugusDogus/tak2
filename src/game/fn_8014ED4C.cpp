#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F70;                 // pi / 2
float sinf(float);                // sinf
float cosf(float);                // cosf
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33& Ref() { return *this; }
    void SetRotX(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    // *this = *this * r
    void Mul(const M33& r) {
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
        *this = t;
    }
};
// m = m * rotation about Y
static inline void RotateY(M33& m, float a)
{
    M33 t;
    t.Ref().SetRotY(a);
    m.Mul(t);
}
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Probe { S32 p0; VS1(a) virtual void Get(Vec3f* out); };
struct Tuning { char p0[0x24]; F32 pull; };
struct TurnLimits { F32 yaw, pitch; };       // per second
struct Avatar {
    char p0[0x34];
    Vec3f pos;
    M33 rot;             // 0x40
    Vec3f vel;           // 0x64
    Vec3f angVel;        // 0x70
    char p7c[0x2d0];
    Vec3f feet;          // 0x34c
    Vec3f feetOffset;    // 0x358
    char p364[8];
    F32 yaw;             // 0x36c
    F32 oldYaw;          // 0x370
    char p374[0x30];
    Vec3f oldVel;        // 0x3a4
    char p3b0[0x54];
    GP(Probe) anchor;    // 0x404
    void SetPos(const Vec3f& p) { pos = p; }
    void GetAnchor(Vec3f& p) const { anchor->Get(&p); }
};
struct Config {
    GP(Tuning) tuning;
    GP(TurnLimits) limits;
    float Yaw() const { return limits->yaw; }
    float Pitch() const { return limits->pitch; }
};
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline float Y(const Vec3f& v) { return v.y; }
struct Swim {
    GP(Avatar) avatar;
    S32 vt;
    Config cfg;          // 0x8
    char p10[0x554];
    F32 yawInput;        // 0x564: heading or turn rate
    S32 yawIsTarget;     // 0x568
    F32 wantPitch;       // 0x56c
    char p570[0x10];
    Vec3f accel;         // 0x580
    F32 pitch;           // 0x58c
    F32 oldPitch;        // 0x590
    Vec3f oldFeet;       // 0x594
    char p5a0[0x14];
    S32 dragged;         // 0x5b4
    S32 forceDrag;       // 0x5b8
    S32 p5bc;
    F32 rise;            // 0x5c0
};
extern "C" int fn_80150430(Swim*, Vec3f* v, float dt, Vec3f* step, Vec3f* vel, int force);
// Swim step over dt: the heading turns toward the target or follows the turn rate, the pitch goes toward the wanted one
// (kept within +-pi/2), both limited per second, and the rotation is rebuilt from them. A sinking swimmer may get a
// drag-limited step, otherwise half the acceleration is applied before and after the move. The anchor then pulls the
// velocity toward its own, and the feet and the position follow.
extern "C" void fn_8014ED4C(Swim* s, float dt)
{
    if (s->yawIsTarget) {
        float d = s->yawInput - s->avatar->oldYaw;
        if (d < -lbl_80406F68) d += lbl_80406F6C;
        else if (d > lbl_80406F68) d -= lbl_80406F6C;
        float lim = s->cfg.Yaw() * dt;
        if (d > lim) d = lim;
        else if (d < -lim) d = -lim;
        float a = s->avatar->oldYaw + d;
        if (a > 1000.0f || a < -1000.0f) a = 0.0f;
        while (a < -lbl_80406F68) a += lbl_80406F6C;
        while (a > lbl_80406F68) a -= lbl_80406F6C;
        s->avatar->yaw = a;
        if (!IsZero(dt, d)) s->avatar->angVel.y = d / dt;
    } else {
        float a = s->yawInput * dt + s->avatar->oldYaw;
        if (a > 1000.0f || a < -1000.0f) a = 0.0f;
        while (a < -lbl_80406F68) a += lbl_80406F6C;
        while (a > lbl_80406F68) a -= lbl_80406F6C;
        s->avatar->yaw = a;
        s->avatar->angVel.y = s->yawInput;
    }
    float t;
    if (s->wantPitch < -lbl_80406F70) t = -lbl_80406F70 - s->oldPitch;
    else if (s->wantPitch > lbl_80406F70) t = lbl_80406F70 - s->oldPitch;
    else t = s->wantPitch - s->oldPitch;
    float lim = s->cfg.Pitch() * dt;
    if (t > lim) t = lim;
    else if (t < -lim) t = -lim;
    s->pitch = s->oldPitch + t;
    if (!IsZero(dt, t)) s->avatar->angVel.x = t / dt;
    s->avatar->rot.SetRotX(s->pitch);
    RotateY(s->avatar->rot, s->avatar->yaw);
    Vec3f step;
    s->dragged = Y(s->avatar->oldVel) < 0.0f && fn_80150430(s, &s->avatar->oldVel, dt, &step, &s->avatar->vel, s->forceDrag);
    if (!s->dragged) {
        Vec3f a = s->accel * (dt * 0.5f);
        Vec3f v = a + s->avatar->oldVel;
        s->avatar->vel = a + v;
        step = v * dt;
    }
    if (!IsZero(dt, 1.0f)) {
        Vec3f p;
        s->avatar->GetAnchor(p);
        Vec3f d = p - s->avatar->oldVel;
        Vec3f a = d * (1.0f / dt) * s->cfg.tuning->pull;
        s->avatar->vel += a * dt;
        step = s->avatar->vel * dt;
    }
    s->avatar->feet = s->oldFeet + step;
    AddY(s->avatar->feet, s->rise);
    s->avatar->SetPos(s->avatar->feet - s->avatar->feetOffset * s->avatar->rot);
}
