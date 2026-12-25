#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405BBC;
struct Mode { S32 v; };
extern Mode lbl_80405BEC;
extern F32 lbl_803D5278[];
extern F32 lbl_80406F68;       // pi
extern F32 lbl_80406F6C;       // 2 pi
void fn_801B77D8(const char*, ...);
float fn_8018C24C(float, float);
struct Pl;
int fn_801187FC(Pl*, int, int, int, int, int);
}
static inline float Yaw(const Vec3f& v) {
    float x = v.x, z = v.z;
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float WrapPi(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// The heading cur turned towards the heading to, by at most pi per second.
static inline float Turn(float cur, float to, float dt) {
    WrapPi(to);
    WrapPi(cur);
    float d = WrapPi(to - cur);
    float a = __builtin_fabsf(d);
    float step = lbl_80406F68 * dt;
    if (step > a) step = a;
    float m = step;
    if (!(d >= 0.0f)) m = -m;
    cur += m;
    return cur;
}
struct Vel : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Pl {
    char p0[0x14]; S32 mode; char p18[0x1c]; Vec3f pos; char p40[0x24]; Vel vel; char p70[0x2fc]; F32 yaw; char p370[0x34]; Vel push;
    Vec3f To(const Vec3f& o) const { return o - pos; }
    void SetYaw(float a) { yaw = a; }
};
struct Target { char p0[0x24c]; Vec3f pos; F32 speed;
    void Ease(float goal, float k) {
        if (speed > goal) {
            speed -= k;
            if (speed < goal) speed = goal;
        } else if (speed < goal) {
            speed += k;
            if (speed > goal) speed = goal;
        }
    }
};
struct S { GP(Pl) pl; char p4[0xf4]; S32 state; char pfc[0x20]; GP(Target) target; };

// Move an object (+0) toward its target's position (+0x11c object, +0x24c): ease the target's
// speed (+0x258) toward 2, step the velocity (+0x64) and either snap onto the target (when the step
// would overshoot) and fire fn_801187FC, or advance and turn the heading (+0x36c) toward travel.
extern "C" void fn_80149434(S* p, int arg) {
    float dt = lbl_803D5278[0];
    p->pl->mode = lbl_80405BBC;
    Vec3f d = p->pl->To(p->target->pos);
    Vec3f dn = d;
    dn.Normalize();
    Vec3f step = dn * p->target->speed * dt;
    if (step.y < 0.0f) fn_801B77D8("speed.y %f \n", step.y);
    float k = dt * 3.0f;
    p->target->Ease(2.0f, k);
    *(Vec3f*)&p->pl->vel = step;
    if (LenSq(p->pl->vel) > LenSq(d)) {
        p->pl->pos = p->target->pos;
        p->pl->mode = lbl_80405BEC.v;
        p->state = 0;
        p->pl->vel.Zero();
        p->pl->push.Zero();
        fn_801187FC(p->pl, 0x100, 1, 1, arg, 1);
    } else {
        p->pl->pos += p->pl->vel;
        float to = Yaw(dn) + lbl_80406F68;
        p->pl->yaw = Turn(p->pl->yaw, to, dt);
    }
}
