#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Player;
struct Mount;
struct Handle;
struct Ride;
struct CamMode;
extern "C" {
extern F32 lbl_80406F68;           // pi
extern F32 lbl_80406F6C;           // 2 pi
Mount* CAvatar_GetMount(Handle*);             // current mount
void fn_80121BC0(Ride*, float, float);
int ts_GetCurrentScript(char*, int);             // current animation id
int Avatar__AreInputAxesNearZero(float, float);           // stick centred
float Avatar__GetInputAngleRadians(float, float);         // stick angle
float fn_80119E68(float, float);         // stick magnitude
float fn_800FA5F0(CamMode*);             // camera mode's own heading
void CMover_MoveForward(Mount*, float);         // mount speed
void fn_80121EBC(Ride*);
void fn_802062BC(Mount*, float, float, float);
void fn_802B01AC(char* p, float f);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Y(const Vec3f& v) { return v.y; }
struct CamMode { char pad[0xc]; VS4(a) virtual int Id(); };
struct Camera {
    char p0[0x80];
    GP(CamMode) mode;
    int Mode() { int id; if (!mode) id = 0; else id = mode->Id(); return id; }
};
struct Mount { char p0[0x1fc]; S32 kind; char p200[0xa0]; Vec3f ang; };
static inline bool IsKind(Mount* m, int k) { return m && m->kind == k; }
struct Player { char p0[0x80]; GP(char) model; char p84[0x5bc4 - 0x84]; GP(Camera) cam; };
struct Handle { GP(Player) pl; };
struct Ride {
    GP(Player) pl;
    char p4[0xec];
    GP(Handle) handle;
    char pf4[0x80];
    F32 speed, turn;
    char p17c[0x10];
    F32 blend;
    S32 f190;
};
// Player state: steering a mount with the stick (sx, sy). Mount kind 0x1a has its own handler; animation group 0x2a
// maps sx to s+0x18c. For mount kinds 0x26 / 0xf (and s+0x190 clear), in camera mode kind 10 during animation group
// 0x29: heading error s+0x178 = stick heading (mode heading + stick angle) - mount yaw (+0x2a4), drive s+0x174 from
// the stick magnitude past 0.3, fn_80121EBC, turn request to the mount and its speed. A drive above 0.01 also sets the
// model's animation rate (0.6 * drive).
extern "C" void fn_80121818(Ride* s, float sx, float sy)
{
    Mount* m = CAvatar_GetMount(s->handle);
    if (m && m->kind == 0x1a) fn_80121BC0(s, sx, sy);
    if ((ts_GetCurrentScript(s->pl->model, 0) & 0xff00) == 0x2a00) {
        s->blend = sx * 0.5f + 0.5f;
        if (s->blend == 0.5f) s->blend = 0.3f;
    }
    if (m && (m->kind == 0x26 || m->kind == 0xf) && !s->f190) {
        Camera* cam = s->handle->pl->cam;
        int mode = 0;
        if (!Avatar__AreInputAxesNearZero(sx, sy) && cam) {
            mode = cam->Mode();
        } else if (m && m->kind == 0x1a) {
            s->speed = 0.0f;
            CMover_MoveForward(m, 0.0f);
        }
        float dead = 0.3f;
        float mag = fn_80119E68(sx, sy);
        if (mode == 0xa && (ts_GetCurrentScript(s->pl->model, 0) & 0xff00) == 0x2900) {
            float yaw = fn_800FA5F0(cam->mode);
            yaw = WrapPi(yaw + Avatar__GetInputAngleRadians(sx, sy));
            s->turn = WrapPi(yaw - Y(m->ang));
            if (m && m->kind == 0x1a) {
                s->speed = (mag - dead) * 5.0f / (1.0f - dead);
                if (s->speed == 0.0f) CMover_MoveForward(m, 0.0f);
            } else {
                s->speed = (mag - dead) * 2.0f / (1.0f - dead);
            }
            fn_80121EBC(s);
            fn_802062BC(m, s->turn, 1.0f, 0.0f);
            if (!(s->speed < 0.0f)) CMover_MoveForward(m, s->speed);
            else s->speed = 0.0f;
        }
        if (s->speed > 0.01f) fn_802B01AC(s->handle->pl->model + 0x108, s->speed * 0.6f);
    }
}
