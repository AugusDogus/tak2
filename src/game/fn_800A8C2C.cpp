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
struct Cfg {
    F32 f0, f4, rest, fc, omega, f14, damp2, f1c, damp0;
};
struct Sprung {                          // spring-mounted platform
    char p0[0x34];
    Vec3f pos;
    M33 rot;
    Vec3f vel, spin;
    char p7c[0x134 - 0x7c];
    S32 flags;
    char p138[0x27c - 0x138];
    Vec3f center, centerOff;
    char p294[0x40c - 0x294];
    GP(Cfg) cfg;
    char p410[0x418 - 0x410];
    Vec3f axis, anchor;
    M33 frame;
    S32 empty;
    F32 mass, f45c;
    F32 ext, extVel, extAcc;             // spring extension along the axis
    Vec3f worldAnchor;
    M33 worldFrame;
    Vec3f worldVel;
    S32 mode;
    F32 reach2, v0, t0, a0, b0;
    Riders was, riders;
    S32 changed;
    F32 lastX, lastV;
};
extern "C" {
float expf(float);                // exp
float cosf(float);                // cos
float sinf(float);                // sin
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
// Spring-mounted platform, one step of dt: closed-form step of the oscillator along the axis, in three modes
// (0 driven with decay and an energy cap, 1 free, other damped with an energy floor). A positive offset is the stop:
// the offset snaps to 0 and the impact speed is kept in extAcc. Then the world attachment point, frame, velocity and
// centre are derived.
extern "C" void fn_800A8C2C(Sprung* o, float dt)
{
    if (o->changed) {
        o->changed = 0;
        o->riders = o->was;
    }
    if (o->empty) {
        o->ext = 0.0f;
        o->extVel = 0.0f;
    } else {
        float th = o->cfg->omega * dt;
        float s = sinf(th);
        float c = cosf(th);
        switch (o->mode) {
        case 0: {
            float e = expf(-o->cfg->damp0 * dt);
            float te = o->t0 * e;
            o->ext = (te + o->v0 / o->cfg->omega) * (o->a0 * c - o->b0 * s) + o->cfg->rest;
            o->extVel = (-o->v0 * o->b0 - (o->cfg->damp0 * o->a0 + o->cfg->omega * o->b0) * te) * c
                      - (o->v0 * o->a0 - (o->cfg->damp0 * o->b0 - o->cfg->omega * o->a0) * te) * s;
            float dx = o->ext - o->cfg->rest;
            float k = o->cfg->omega * dx;
            k = k * k;
            if (!(o->extVel * o->extVel + k <= o->reach2)) {
                if (!(k > o->reach2)) {
                    if (!(o->extVel < 0.0f)) o->extVel = sqrtf(o->reach2 - k);
                    else o->extVel = -sqrtf(o->reach2 - k);
                } else {
                    o->extVel = 0.0f;
                    o->ext = sqrtf(o->reach2) / o->cfg->omega;
                    if (!(dx < 0.0f)) o->ext = o->ext + o->cfg->rest;
                    else o->ext = o->cfg->rest - o->ext;
                }
            }
            break;
        }
        case 1: {
            float dx = o->lastX - o->cfg->rest;
            o->ext = dx * c + o->lastV * s / o->cfg->omega + o->cfg->rest;
            o->extVel = o->lastV * c - o->cfg->omega * dx * s;
            break;
        }
        case 2:
        default: {
            float dx0 = o->lastX - o->cfg->rest;
            float e = expf(-o->cfg->damp2 * dt);
            o->ext = e * (dx0 * c + (o->cfg->damp2 * dx0 + o->lastV) * s / o->cfg->omega) + o->cfg->rest;
            o->extVel = e * (o->lastV * c - (o->cfg->damp2 * o->lastV + (o->cfg->omega * o->cfg->omega + o->cfg->damp2 * o->cfg->damp2) * dx0) * s / o->cfg->omega);
            float dx = o->ext - o->cfg->rest;
            float k = o->cfg->omega * dx;
            k = k * k;
            if (!(o->extVel * o->extVel + k >= o->reach2)) {
                if (!(o->extVel < 0.0f)) o->extVel = sqrtf(o->reach2 - k);
                else o->extVel = -sqrtf(o->reach2 - k);
            }
            break;
        }
        }
    }
    if (!(o->ext <= 0.0f)) {
        o->extAcc = sqrtf(o->extVel * o->extVel + o->cfg->omega * o->cfg->omega * o->ext * (o->ext - 2.0f * o->cfg->rest));
        o->extVel = 0.0f;
        o->ext = 0.0f;
    } else {
        o->extAcc = o->extVel;
    }
    Vec3f p = o->anchor + o->axis * o->ext;
    o->worldAnchor = p * o->rot + o->pos;
    o->worldFrame = o->frame * o->rot;
    o->worldVel = (Cross(o->spin, p) + o->axis * o->extVel) * o->rot + o->vel;
    o->center = o->centerOff * o->worldFrame + o->worldAnchor;
}
