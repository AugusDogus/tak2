// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Path {
    char pad[0x14];
    virtual void v0();
    virtual Vec3f At(float t);
    virtual Vec3f Dir(float t);
    virtual float Nearest(Vec3f* p);
    virtual void v4();
    virtual float Distance(Vec3f p);
};
struct Follow { S32 f0; GP(Path) path; char p8[0x14]; F32 t; };
struct Mover {
    char p0[0x34];
    Vec3f pos;
    char p40[0x2a0 - 0x40];
    Vec3f ang;
    char p2ac[0x40c - 0x2ac];
    Follow follow;
    char p42c[0x4b0 - 0x42c];
    S32 f4b0;
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F70;   // pi/2
float fn_8018C24C(float, float);   // atan2f
void fn_80205D20(Mover*, float, float, float, float);
void fn_801E8AE8(Mover*, float);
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
    return fn_8018C24C(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float Max(float a, float b) { if (a >= b) return a; return b; }
// Steers the mover back to its path: heads for the point on the path whose distance ahead (or behind) shrinks with the
// distance to the path. *back tells that it goes backwards, *done that it is within 1 of the path.
extern "C" void fn_801F820C(Mover* o, float speed, int mode, S32* back, S32* done)
{
    Path* path = o->follow.path;
    *back = 0;
    *done = 1;
    if (!path || o->f4b0) return;
    Vec3f target;
    Vec3f pos = o->pos;
    Vec3f v = pos;
    float t = path->Nearest(&v);
    float ahead = 3.0f - path->Distance(pos);
    if (!(ahead >= 0.0f)) ahead = 0.0f;
    v = path->Dir(t);
    float yaw = Yaw(v);
    if (mode == 2 || (__builtin_fabsf(WrapPi(yaw - o->ang.y)) > lbl_80406F70 && mode != 1)) {
        target = path->At(t - ahead);
        *back = 1;
    } else {
        target = path->At(t + ahead);
        *back = 0;
    }
    if (path->Distance(pos) < 1.0f) {
        o->follow.t = t;
        *done = 1;
    } else {
        fn_80205D20(o, Atan2(target.x - pos.x, target.Ref().z - pos.z), 2.0f, 0.0f, 0.0f);
        fn_801E8AE8(o, speed);
        *done = 0;
    }
}
