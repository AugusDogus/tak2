// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F70;                 // pi / 2
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
}
struct M33 : Mtx33 {
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    M33 operator*(const M33& r) const
    {
        PORT_TEMP0(M33, t);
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
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    M33 rot;                             // +0x40
    Vec3f vel;                           // +0x64
    Vec3f spin;                          // +0x70
    char p7c[0x2f0];
    F32 yaw;                             // +0x36c
    F32 oldYaw;                          // +0x370
    char p374[0x30];
    Vec3f oldVel;                        // +0x3a4
};
// an axis that is driven to an angle or at a rate
struct Drive { S32 byAngle; F32 want, k; };
struct Flight {
    GP(Actor) pl;
    char p4[0x680];
    F32 yawRate;                         // +0x684
    F32 pitch, pitchRate;                // +0x688
    F32 bank, bankRate;                  // +0x690
    F32 oldYawRate;                      // +0x698
    F32 oldPitch, oldPitchRate;          // +0x69c
    F32 oldBank, oldBankRate;            // +0x6a4
    Drive yawTo;                         // +0x6ac
    Drive pitchTo;                       // +0x6b8
    F32 speed, speedK;                   // +0x6c4
    F32 climb, climbK;                   // +0x6cc
    Drive bankTo;                        // +0x6d4
    S32 fixedVel;                        // +0x6e0
    Vec3f vel;                           // +0x6e4
};
extern "C" float fn_80152A04(Flight*, float cur, float target, float rate, float dt);   // approach
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// world to local: the rows of the rotation are the axes
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& d)
{
    return Vec3f(d.x * M.m[0] + d.y * M.m[1] + d.z * M.m[2],
                 d.x * M.m[3] + d.y * M.m[4] + d.z * M.m[5],
                 d.x * M.m[6] + d.y * M.m[7] + d.z * M.m[8]);
}
// Flight model step (glider / flying mount): heading, pitch and bank each approach their targets, the body matrix is
// rebuilt as Rz(bank - turn rate) * Rx(pitch) * Ry(heading), the angular velocity is set from the pitch rate and the
// turn rate, and the velocity approaches forward * speed before the position is advanced.
extern "C" void fn_80151F44(Flight* s, float dt)
{
    float step;
    if (s->yawTo.byAngle) {
        step = fn_80152A04(s, 0.0f, WrapPi(s->yawTo.want - s->pl->oldYaw), s->yawTo.k, dt);
        if (!IsZero(dt, step)) s->yawRate = step / dt;
        else s->yawRate = 0.0f;
    } else {
        s->yawRate = fn_80152A04(s, s->oldYawRate, s->yawTo.want, s->yawTo.k, dt);
        step = s->yawRate * dt;
    }
    s->pl->yaw = WrapPi(s->pl->oldYaw + step);
    if (s->pitchTo.byAngle) {
        s->pitch = fn_80152A04(s, s->oldPitch, s->pitchTo.want, s->pitchTo.k, dt);
        step = s->pitch - s->oldPitch;
        if (!IsZero(dt, step)) s->pitchRate = step / dt;
        else s->pitchRate = 0.0f;
    } else {
        s->pitchRate = fn_80152A04(s, s->oldPitchRate, s->pitchTo.want, s->pitchTo.k, dt);
        s->pitch = s->oldPitch + s->pitchRate * dt;
        if (s->pitch < -lbl_80406F70) {
            s->pitch = -lbl_80406F70;
            s->pitchRate = 0.0f;
        } else if (s->pitch > lbl_80406F70) {
            s->pitch = lbl_80406F70;
            s->pitchRate = 0.0f;
        }
    }
    if (s->bankTo.byAngle) {
        s->bank = fn_80152A04(s, s->oldBank, s->bankTo.want, s->bankTo.k, dt);
        step = s->bank - s->oldBank;
        if (!IsZero(dt, step)) s->bankRate = step / dt;
        else s->bankRate = 0.0f;
    } else {
        s->bankRate = fn_80152A04(s, s->oldBankRate, s->bankTo.want, s->bankTo.k, dt);
        s->bank = s->oldBank + s->bankRate * dt;
        if (s->bank < -lbl_80406F70) {
            s->bank = -lbl_80406F70;
            s->bankRate = 0.0f;
        } else if (s->bank > lbl_80406F70) {
            s->bank = lbl_80406F70;
            s->bankRate = 0.0f;
        }
    }
    M33 y, x, z;
    z.SetRotZ(s->bank - s->yawRate);
    y.SetRotY(s->pl->yaw);
    x.SetRotX(s->pitch);
    s->pl->rot = z * x * y;
    s->pl->spin = y.Right();
    s->pl->spin *= s->pitchRate;
    Vec3f turn(0.0f, s->yawRate, 0.0f);
    s->pl->spin += MulCol(s->pl->rot, turn);
    if (s->fixedVel) {
        Vec3f v = y.Fwd();
        v *= s->speed;
        s->pl->vel = s->vel;
        s->pl->vel.y = fn_80152A04(s, s->pl->oldVel.y, s->climb, s->climbK, dt);
    } else {
        Vec3f v = y.Fwd();
        v *= s->speed;
        s->pl->vel.x = fn_80152A04(s, s->pl->oldVel.x, v.x, s->speedK, dt);
        s->pl->vel.y = fn_80152A04(s, s->pl->oldVel.y, s->climb, s->climbK, dt);
        s->pl->vel.z = fn_80152A04(s, s->pl->oldVel.z, v.z, s->speedK, dt);
    }
    s->pl->pos += s->pl->vel * dt;
}
