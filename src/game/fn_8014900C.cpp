#include "port/types.h"
#include "math/vec.h"
struct Clock { char p0[0x1c]; F32 dt; };
struct Anim { S32 v; };
struct Player;
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern Clock gTime;               // game clock
extern Anim kLayerNone;                // animation ids
extern Anim kLayerAll;
int fn_801150AC(Player*, int);           // current step of the state script
void fn_8011507C(Player*, int, int);     // store the step
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// The heading cur turned towards the heading to, by at most pi per second.
static inline float Turn(float cur, float to)
{
    WrapPi(to);
    WrapPi(cur);
    float d = WrapPi(to - cur);
    float a = __builtin_fabsf(d);
    float step = lbl_80406F68 * gTime.dt;
    if (step > a) step = a;
    float m = step;
    if (!(d >= 0.0f)) m = -m;
    cur += m;
    return cur;
}
struct Vel : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Player {
    char p0[0x14];
    S32 mode;
    char p18[0x1c];
    Vec3f pos;                           // +0x34
    char p40[0x24];
    Vel vel;                             // +0x64
    char p70[0x2fc];
    F32 yaw;                             // +0x36c
    char p370[0x34];
    Vel push;                            // +0x3a4
    Vec3f To(const Vec3f& o) const { return o - pos; }
};
struct Target {
    char p0[0x268];
    Vec3f pos;
    F32 yaw;
    F32 timer;
    void Ease(float goal, float k)
    {
        if (timer > goal) {
            timer -= k;
            if (timer < goal) timer = goal;
        } else if (timer < goal) {
            timer += k;
            if (timer > goal) timer = goal;
        }
    }
};
struct State { GP(Player) pl; char p4[0xf4]; S32 state; char pfc[0x20]; GP(Target) target; };
// Player state: line up with a target (s+0x11c: position +0x268, yaw +0x274, timer +0x278) for 2.3 seconds, turning
// at pi per second and closing the distance, then snap onto it and start the action animation.
extern "C" void GremlinAttack_8014900C(State* s, int arg)
{
    float yaw = s->pl->yaw;
    float want = s->target->yaw;
    int step = fn_801150AC(s->pl, arg);
    switch (step) {
    case 0:
        s->pl->mode = kLayerNone.v;
        s->target->timer = 2.3f;
        s->pl->vel.Zero();
        step = 1;
        break;
    case 1: {
        yaw = Turn(yaw, want);
        s->pl->yaw = yaw;
        Vec3f d;
        d = s->pl->To(s->target->pos);
        s->pl->pos += d * (gTime.dt * 2.0f);
        s->target->Ease(0.0f, gTime.dt);
        if (s->target->timer == 0.0f) {
            step++;
            s->pl->pos = s->target->pos;
        }
        break;
    }
    case 2:
        s->pl->mode = kLayerAll.v;
        s->state = 0;
        s->pl->push.Zero();
        step = 3;
        CAvatar_StartAnimation(s->pl, 0x100, 1, 1, arg, 1);
        break;
    }
    fn_8011507C(s->pl, step, arg);
}
