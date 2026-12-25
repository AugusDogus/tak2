#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct CamMode { char pad[0xc]; VS4(a) virtual int Kind(); };
struct Camera {
    char p0[0x64];
    Vec3f fwd;                           // +0x64
    char p70[0x10];
    GP(CamMode) mode;                    // +0x80
    int Kind() { int k; if (!mode) k = 0; else k = mode->Kind(); return k; }
};
struct Player { char p0[0x5bc4]; GP(Camera) cam; };
struct Tuning { F32 dead, top; };
struct Rates { F32 turn; };
struct Steer {
    char p0[0xc];
    GP(Rates) rates;                     // +0xc
    char p10[0x554];
    F32 value;                           // +0x564
    S32 mode;                            // +0x568
    char p56c[4];
    Vec3f want;                          // +0x570
    void SetHeading(float h) { value = h; mode = 1; }
    void SetTurn(float t) { mode = 0; value = t; }
    void Turn(float x) { SetTurn(-x * rates->turn); }
    void Stop() { value = 0.0f; mode = 0; }
};
struct Meter {
    GP(Player) pl;
    char p4[0xec];
    GP(Steer) steer;                     // +0xf0
    char pf4[0x10];
    S32 locked;                          // +0x104
    char p108[0x84];
    GP(Tuning) tune;                     // +0x18c
    char p190[0x9c];
    F32 speed;                           // +0x22c
    char p230[0xc];
    S32 mode;                            // +0x23c
    F32 cur, target, rate, lo, hi;
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
int Avatar__AreInputAxesNearZero(float, float);           // stick centred
float Avatar__GetInputAngleRadians(float, float);         // stick angle
float fn_80119E68(float, float);         // stick magnitude
float fn_800FA5F0(CamMode*);             // camera mode's own heading
void fn_8014BCF0(Meter*);
float atan2f(float, float);         // atan2f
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
// Player state stick handling (sx, sy): by the camera mode (kind of pl+0x5bc4's mode object), the stick becomes
// either a world heading (state machine +0x568 = 1, +0x564 = heading: camera-relative for kinds 1 / 6 / 9 / 20, the
// mode's own heading for kind 10) or a turn rate (+0x568 = 0, +0x564 = -sx * rate; kind 13 and all others, the latter
// with full forward drive sy). Drive = stick magnitude past the dead zone (s+0x18c), scaled into the wanted velocity
// (+0x570, z only) and s+0x240; fn_8014BCF0 when the drive leaves the current gait's band (s+0x24c..+0x250).
extern "C" void fn_8014B714(Meter* s, float sx, float sy)
{
    Camera* cam = s->pl->cam;
    int kind = 0;
    if (!Avatar__AreInputAxesNearZero(sx, sy) && cam) kind = cam->Kind();
    float drive;
    if (s->locked) {
        s->steer->Stop();
        drive = 0.0f;
    } else if (kind == 1 || kind == 6 || kind == 9 || kind == 10 || kind == 0x14 || kind == 13) {
        if (kind != 10 && kind != 13) {
            float h = Atan2(-cam->fwd.x, -cam->fwd.z);
            s->steer->SetHeading(WrapPi(h + Avatar__GetInputAngleRadians(sx, sy)));
        } else if (kind == 13) {
            if (__builtin_fabsf(sx) < 0.0001f) sx = 0.0f;
            s->steer->Turn(sx);
        } else {
            float h = fn_800FA5F0(cam->mode);
            s->steer->SetHeading(WrapPi(h + Avatar__GetInputAngleRadians(sx, sy)));
        }
        float mag = fn_80119E68(sx, sy);
        if (mag < s->tune->dead) drive = 0.0f;
        else drive = (mag - s->tune->dead) / (1.0f - s->tune->dead);
    } else {
        if (__builtin_fabsf(sx) < 0.0001f) sx = 0.0f;
        s->steer->Turn(sx);
        drive = sy;
    }
    s->steer->want.Set(0.0f, 0.0f, drive * s->speed);
    s->cur = drive * s->tune->top;
    if (s->mode != 1 && (s->rate <= 0.0f || s->cur < s->lo || s->cur > s->hi)) fn_8014BCF0(s);
}
