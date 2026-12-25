#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
extern "C" {
extern TypeId kClass_Avatar[];
extern char gEvents[];
extern F32 lbl_80406F88;               // degrees -> radians
extern F32 lbl_80406F68;               // pi
float atan2f(float, float);       // atan2
struct Seek;
void CEventDispatcher_Send(char*, int, Seek*, char*, int);   // in a3=12f
}
static inline float Atan2(float y, float x)
{
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float HalfAngle(float deg) { return lbl_80406F88 * deg * 0.5f; }
static inline float Yaw(char* o) { const Vec3f* v = &F(Vec3f, o, 0x64); return Atan2(v->x, v->z); }
static inline float Pitch(char* o) { const Vec3f* v = &F(Vec3f, o, 0x64); return Atan2(-v->y, sqrtf(v->x * v->x + v->z * v->z)); }
struct Seek {
    Vec3f pos; F32 yaw; F32 pitch; F32 range; F32 best; F32 hyst; F32 yawCone; F32 pitchCone; S32 cur; S32 sticky;
};
// Bounce pad: send the owning player the launch message 0x2012f with a speed scaled to its
// distance from the pad and the heading/pitch of the pad's velocity (owns its literals).
extern "C" void fn_8007FFC0(char* o)
{
    char* p = F(char*, o, 0x374);
    if ((*(S32*)p & kClass_Avatar[0].mask) != kClass_Avatar[0].val) return;
    Seek m;
    const Vec3f& q = F(Vec3f, o, 0x34);
    float range = (F(Vec3f, p, 0x34) - q).Length() * 0.25f;
    range = range + range;
    m.pos = F(Vec3f, o, 0x34);
    m.cur = 0;
    m.range = range;
    m.best = range * range;
    m.hyst = range * range;
    m.sticky = 0;
    m.yaw = Yaw(o);
    m.pitch = Pitch(o);
    m.yawCone = HalfAngle(90.0f);
    m.pitchCone = HalfAngle(20.0f);
    CEventDispatcher_Send(gEvents, 0x2012f, &m, o, 0);
}
