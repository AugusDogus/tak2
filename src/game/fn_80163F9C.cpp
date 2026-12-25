#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
extern const F32 lbl_80406F88;           // degrees to radians
float sinf(float);                // sinf
float cosf(float);                // cosf
}
struct Clock {
    char p0[0x1c];
    F32 step, now;
};
struct M33 : Mtx33 {
    void SetRotY(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
struct Camera;
struct CameraSet {
    char p0[0x70];
    S32 list;
};
struct Player {
    char p0[0x34];
    Vec3f pos;
    M33 rot;
    char p64[0x36c - 0x64];
    F32 yaw;
    char p370[0x5bc4 - 0x370];
    GP(CameraSet) cameras;
};
struct Body {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
};
struct Mover {
    char p0[0x27e4];
    S32 mode;
};
struct Angles { F32 pitch, yaw; };
struct Flick { F32 value, rate; };
struct Flea {
    GP(Player) own;
    char p4[0xf0 - 4];
    GP(Mover) mover;
    char pf4[0x150 - 0xf4];
    S32 state;
    GP(Body) body;
    Vec3f dir;
    char p164[0x17c - 0x164];
    F32 lean;
    char p180[0x1c8 - 0x180];
    Angles aim, shown;
    char p1d8[4];
    F32 turn;
    char p1e0[0x1f4 - 0x1e0];
    F32 stamp[64];
    F32 histX[64];
    F32 histY[64];
    S32 cursor;
    Flick flickX, flickY;
};
extern "C" {
extern Clock gTime;               // frame timing
extern Vec3f lbl_803C63DC;               // camera offset
void fn_8023BDC4(Body*, int, float);
void fn_80165040(Flea*, F32*, F32*, F32*, F32*);
int Avatar__AreInputAxesNearZero(float, float);
Camera* CameraList_Find(S32*, int);
int fn_802174F8(Camera*, Vec3f*);
void fn_80217548(Camera*, Vec3f*);
void fn_802062E4(Body*, Vec3f*, float, float);
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Rad(float deg) { return lbl_80406F88 * deg; }
// moves the angle a (d: scratch, shared by both uses) away from the target by step; it may lag behind it by 5 degrees at most
#define APPROACH(d, a, to, step)                                        \
    {                                                                   \
        d = WrapPi(a - to);                                             \
        if (d > 0.0f) {                                                 \
            a = WrapPi(a + step);                                       \
            d = WrapPi(a - to);                                         \
            if (d < 0.0f) a = to;                                       \
            else if (d > Rad(5.0f)) a = WrapPi(to + Rad(5.0f));         \
        } else if (d < 0.0f) {                                          \
            a = WrapPi(a - step);                                       \
            d = WrapPi(a - to);                                         \
            if (d > 0.0f) a = to;                                       \
            else if (d < -Rad(5.0f)) a = WrapPi(to - Rad(5.0f));        \
        }                                                               \
    }
// Aim input (stick x, y): in the mounted-weapon state (5) the input is logged, the barrel pitch eased and the sticks
// filtered; yaw/pitch targets integrate (clamped to +-60 degrees), the displayed angles follow them, the camera gets the aim
// direction, and on foot (0) the body turns with it while the weapon state throws the projectile body along the aim.
extern "C" void fn_80163F9C(Flea* s, float x, float y)
{
    s->turn = 0.0f;
    if (s->state == 5) {
        s->turn = -x * Rad(10.0f);
        s->stamp[s->cursor] = gTime.now;
        s->histX[s->cursor] = x;
        s->histY[s->cursor] = y;
        s->cursor++;
        if (s->cursor > 63) s->cursor = 0;
        float lean = (x + 1.0f) * 0.5f;
        float step = gTime.step * 4.0f;
        if (lean < s->lean) {
            s->lean -= step;
            s->lean = Max(s->lean, lean);
        } else if (lean > s->lean) {
            s->lean += step;
            s->lean = Min(s->lean, lean);
        }
        fn_8023BDC4(s->body, 1, s->lean);
        fn_80165040(s, &x, &s->flickX.value, &s->flickX.rate, s->histX);
        fn_80165040(s, &y, &s->flickY.value, &s->flickY.rate, s->histY);
    }
    if (Avatar__AreInputAxesNearZero(x, y)) return;
    if (s->state != 0 && s->state != 5) return;
    float speed;
    if (s->state == 5) speed = Rad(10.0f);
    else speed = Rad(120.0f);
    s->aim.yaw += speed * -x * gTime.step;
    s->aim.pitch += speed * -y * gTime.step;
    s->aim.pitch = Max(s->aim.pitch, Rad(-60.0f));
    s->aim.pitch = Min(s->aim.pitch, Rad(60.0f));
    Vec3f dir;
    if (s->state != 5) {
        s->shown.yaw = s->aim.yaw;
        s->shown.pitch = s->aim.pitch;
    } else {
        float step = lbl_80406F88 * 2.0f * gTime.step;
        float d;
        APPROACH(d, s->shown.yaw, s->aim.yaw, step);
        APPROACH(d, s->shown.pitch, s->aim.pitch, step);
    }
    dir.Set(sinf(s->shown.yaw), sinf(s->shown.pitch), cosf(s->shown.yaw));
    Camera* cam = CameraList_Find(&s->own->cameras->list, 4);
    fn_802174F8(cam, &dir);
    if (s->state == 0) {
        s->mover->mode = 4;
        s->own->yaw = s->aim.yaw;
        s->own->rot.SetRotY(s->own->yaw);
        M33 r;
        r.SetRotY(s->aim.yaw);
        Vec3f p = s->own->pos + lbl_803C63DC * r;
        Vec3f eye = p - dir * 0.625f;
        fn_80217548(cam, &eye);
    }
    if (s->state == 5) {
        dir.Set(sinf(s->aim.yaw), sinf(s->aim.pitch), cosf(s->aim.yaw));
        dir.Normalize();
        s->dir = dir;
        dir *= 5.0f;
        s->body->vel = dir;
        Vec3f to = s->body->pos + s->dir;
        fn_802062E4(s->body, &to, 0.1f, 0.0f);
    }
}
