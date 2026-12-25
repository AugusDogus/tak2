#include "port/types.h"
#include "math/vec.h"

struct Avatar {
    char p0[0x330];
    GP(void) pad;
    char p334[0x5bc4 - 0x334];
    GP(char) bones;
};
// Free-look camera state: angles are around the rest direction, in radians.
struct Look {
    GP(Avatar) avatar;
    char p4[0x140 - 0x4];
    F32 restPitch, restYaw;
    F32 pitch, yaw;
    char p150[0xc];
    F32 zoom;   // 5..40
};
struct Clock { char p0[0x1c]; F32 dt; };
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees -> radians
extern Clock gTime;
void fn_80119D54(void*, F32*, F32*);
int Avatar__AreInputAxesNearZero(float, float);
float sinf(float);    // sinf
float cosf(float);    // cosf
char* CameraList_Find(void*, int);
int fn_802174F8(void*, Vec3f*);
int fn_80066874(void);
float fn_800679F0(float);
}

// Reject garbage angles, wrap the others to [-pi, pi].
static inline float Norm(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
// Offset of an angle from `rest`, and the reverse.
static inline float Diff(float rest, float a) { return Norm(a - rest); }
static inline float Add(float rest, float d) { return Norm(rest + d); }
// Clamp the offset to +-45 degrees and apply it to `rest`.
static inline float Limit(float rest, float d) {
    float k = Max(d, lbl_80406F88 * -45.0f);
    k = Min(k, lbl_80406F88 * 45.0f);
    return Add(rest, k);
}

// Turns the view with the stick: within +-45 degrees, 5 to 30 degrees per second depending on zoom.
extern "C" void fn_80004C00(Look* p, float dx, float dy) {
    F32 zx, zy;
    fn_80119D54(p->avatar->pad, &zx, &zy);
    zx = 0.0f;
    if (Avatar__AreInputAxesNearZero(dx, dy) && Avatar__AreInputAxesNearZero(zx, zy)) return;

    float lo = lbl_80406F88 * 5.0f;
    float k = (lbl_80406F88 * 30.0f - lo) * (p->zoom - 5.0f) * (1.0f / 35.0f) + lo;
    p->yaw += k * -dx * gTime.dt;
    p->pitch += k * -dy * gTime.dt;

    p->yaw = Limit(p->restYaw, Diff(p->restYaw, p->yaw));
    p->pitch = Limit(p->restPitch, Diff(p->restPitch, p->pitch));

    Vec3f dir;
    dir.Set(sinf(p->yaw), sinf(p->pitch), cosf(p->yaw));
    fn_802174F8(CameraList_Find(p->avatar->bones + 0x70, 4), &dir);

    p->zoom -= zy;
    p->zoom = Max(p->zoom, 5.0f);
    p->zoom = Min(p->zoom, 40.0f);
    fn_80066874();
    fn_800679F0(p->zoom);
}
