#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
struct Handle;
struct Mount;
struct CamMode;
extern "C" {
extern Clock gTime;               // game clock
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88;   // pi, 2 pi, pi / 180
void fn_800FC4C8(CamMode* p, int b);
Mount* CAvatar_GetMount(Handle*);             // the mount
float atan2f(float, float);         // atan2
void fn_80205B5C(Mount*, float, float, float);
CamMode* CameraList_Find(char*, int);        // camera mode object by id
void ts_SetVarFloat(char*, int, const char*, float);
float ScriptGetVariableFloat(char* blk, int w, const char* name);
int ts_GetCurrentScript(char*, int);             // current animation id of a channel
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
static inline float ToRad(float d) { return lbl_80406F88 * d; }
static inline float Y(const Vec3f& v) { return v.y; }
struct CamMode { char pad[0xc]; VS4(a) virtual int Id(); };
struct Camera {
    char p0[0x64];
    Vec3f dir;
    char modes[0x10];
    GP(CamMode) mode;
    int Mode() { int id; if (!mode) id = 0; else id = mode->Id(); return id; }
};
extern "C" GP(Camera) gCameraMgr;      // camera manager
struct Mount { char p0[0x80]; GP(char) model; char p84[0x2a0 - 0x84]; Vec3f ang; char p2ac[0x4dc - 0x2ac]; F32 speed; };
struct Player { char p0[0x5bc4]; GP(Camera) cam; };
struct Ride {
    GP(Player) pl;
    char p4[0xec];
    GP(Handle) handle;
    char pf4[0x80];
    F32 speed, turn;
    char p17c[0x1c];
    S32 swing;
};
// Turn update of a ride/steer component (s): the mount is yawed by -turn * 90 deg/s unless its
// animation is of class 0x14; with the mount at rest in camera mode 10 the camera is asked to
// swing behind (fn_800FC4C8(.., 0x5000000)) once the mount's heading is more than 45 degrees off the direction
// of the player's camera (or already swinging). A lean below -0.5 decays two animation
// parameters by twice the frame time.
extern "C" void fn_80121BC0(Ride* s, float turn, float lean)
{
    Mount* m = CAvatar_GetMount(s->handle);
    if ((ts_GetCurrentScript(m->model, 0) & 0xff00) == 0x1400) return;
    s->turn = -turn * ToRad(90.0f) * gTime.dt;
    fn_80205B5C(m, Y(m->ang) + s->turn, 0.0f, 0.0f);
    s->speed = CAvatar_GetMount(s->handle)->speed;
    if (s->speed != 0.0f || __builtin_fabsf(turn) < 1e-7f) s->swing = 0;
    if (s->speed == 0.0f && gCameraMgr->Mode() == 0xa) {
        Camera* cam = s->pl->cam;
        float yaw = Atan2(-cam->dir.x, -cam->dir.z);
        float a = WrapPi(Y(m->ang) - yaw);
        if (s->swing || __builtin_fabsf(a) > ToRad(45.0f)) {
            fn_800FC4C8(CameraList_Find(gCameraMgr->modes, 0xa), 0x5000000);
            s->swing = 1;
        }
    }
    if (lean < -0.5) {
        float t = ScriptGetVariableFloat(m->model, 3, "fRidingStopTime");
        ts_SetVarFloat(m->model, 3, "fRidingStopTime", t - gTime.dt * 2.0f);
        t = ScriptGetVariableFloat(m->model, 3, "fRidingSlowDownTime");
        ts_SetVarFloat(m->model, 3, "fRidingSlowDownTime", t - gTime.dt * 2.0f);
    }
}
