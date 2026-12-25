#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88;   // pi, 2 pi, pi / 180
extern struct Clock { F32 dt; char p4[28]; } lbl_803D5278;   // frame time
extern char gEvents[];              // message hub
void CEventDispatcher_Send(char*, int, void*, void*, void*);
unsigned fn_802B0008(char*);             // current animation frame
unsigned Animation__GetLength(int);               // frame count
int ts_GetCurrentScript(char*, int);             // current animation id
float atan2f(float, float);         // atan2f
void fn_8003BA4C(char*);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float Min(float a, float b) { if (a > b) a = b; return a; }
static inline float Fabs(float x) { return __builtin_fabsf(x); }
struct Model { char p0[0x104]; U32 events; char p108[0xc]; S32 anim; };
struct Camera { char p0[0x40]; Vec3f pos; };
struct Target { char p0[0x280]; S32 kind; };
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x40];
    GP(Model) model;
    char p84[0x36c - 0x84];
    F32 yaw;
    char p370[0x5bc4 - 0x370];
    GP(Camera) cam;
    char p5bc8[0x64dc - 0x5bc8];
    GP(char) held;
    char* Held() { return held ? held + 0x194 : 0; }
};
struct State {
    GP(Player) o;
    char p4[0xe4];
    S16 anim;
    char pea[0xa];
    S32 state, on;
    char pfc[0x20];
    GP(Target) target;
    char p120[0xe8];
    S32 sent;
    F32 timer;
};
struct Session { char p0[0x54a0]; GP(char) hud; };
struct Menu { char p0[0x14c]; S32 open; int IsOpen() { return open != 0; } };
extern "C" GP(Session) gGame;
extern "C" GP(Menu) gSound;
// Scripted player state: per-frame part (enter function: fn_80146D88). Sub-state 18 (costume change) turns the player
// to 20 degrees off the camera and reports the animation event; 7 reports the animation progress as an angle; 22
// waits out a timer. When the animation started on entry has ended, the state is released.
extern "C" void fn_80147944(State* s)
{
    switch (s->state) {
    case 18:
        if (!s->sent) {
            float want = Yaw(s->o->cam->pos - s->o->pos) - lbl_80406F88 * 20.0f;
            float d = Fabs(WrapPi(s->o->yaw - want));
            if (d > 0.01f) s->o->yaw += Min(lbl_80406F6C * lbl_803D5278.dt, d);
        }
        if (s->o->model->events & 0x2000) {
            CEventDispatcher_Send(gEvents, 0x8011a, 0, 0, 0);
            s->o->model->events &= ~0x2000;
            s->sent = 1;
        }
        break;
    case 7: {
        unsigned cur = fn_802B0008((char*)(Model*)s->o->model + 0x108);
        float a = WrapPi((float)cur / (float)Animation__GetLength(s->o->model->anim) * lbl_80406F6C);
        PORT_TEMP0(S32, ang);
        ang = (int)(a * 1000.0f);
        CEventDispatcher_Send(gEvents, 0x20011, &ang, s, s->o->Held());
        break;
    }
    case 22:
        s->timer -= lbl_803D5278.dt;
        if (s->timer <= 0.0f) {
            s->timer = 0.0f;
            if (!gSound->IsOpen()) {
                s->on = 0;
                CEventDispatcher_Send(gEvents, 0x8015b, 0, 0, 0);
                fn_8003BA4C(gGame->hud);
            }
        }
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9: case 10: case 11: case 12: case 13:
    case 15: case 16: case 17: case 19: case 20: case 21:
        break;
    }
    if (s->anim && (S16)ts_GetCurrentScript((char*)(Model*)s->o->model, 0) != s->anim) {
        switch (s->state) {
        case 1: case 2:
            if (s->target->kind == 2) CEventDispatcher_Send(gEvents, 0x800eb, 0, 0, 0);
            else if (s->target->kind == 14) CEventDispatcher_Send(gEvents, 0x800ec, 0, 0, 0);
            break;
        case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
            break;
        }
        s->on = 0;
    }
}
