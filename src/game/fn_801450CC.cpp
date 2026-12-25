#include "port/types.h"
#include "math/vec.h"
struct Owner { char p0[0x34]; Vec3f pos; Mtx33 rot; char p64[0x36c - 0x64]; F32 yaw; };
struct Point { char p0[0x28]; Vec3f pos; };                                  // 0x34 bytes
struct Seg { char p0[0x18]; Vec3f start; Vec3f vel; char p30[0x3c]; };       // 0x6c bytes
struct Path {
    char p0[8]; S32 n; GP(Point) pts; char p10[0x2c]; GP(Seg) segs; char p40[0x2c]; F32 step;
    const Vec3f& Pos(int i) { return pts[i].pos; }
    // Velocity along segment i: the stored one when the time step is unusable.
    Vec3f Vel(int i)
    {
        if (IsZero(step, 1.0f)) return segs[i].vel;
        float inv = 1.0f / step;
        return (pts[i].pos - segs[i].start).Ref() * inv;
    }
};
struct Vehicle { char p0[0x40c]; Path path; Vec3f Vel(int i) { return path.Vel(i); } };
struct Swing {
    GP(Owner) o; char p4[0x60]; S16 seg; char p66[0x16]; GP(Vehicle) veh;
    char p80[0x6c]; S32 active;
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F8C;                 // 180 / pi
int AvatarGetScriptVarInt(Owner*, const char*, int);
float atan2f(float, float);         // atan2f
float sinf(float);                // sinf
float cosf(float);                // cosf
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float LenXZ(const Vec3f& v) { return sqrtf(v.x * v.x + v.z * v.z); }
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
// path follower: classify the position on the spline (0..6) from the end distances, slope and facing
extern "C" int fn_801450CC(Swing* s)
{
    if (!s->active) return 6;
    int state = AvatarGetScriptVarInt(s->o, "curSwingState", 0);
    Vec3f face, vel, d, whole;
    d = s->veh->path.Pos(0) - s->veh->path.Pos(s->seg);
    float slope = Atan2(LenXZ(d), d.y) * lbl_80406F8C;
    Path* path = &s->veh->path;
    whole = path->Pos(0) - path->Pos(path->n - 1);
    float dist = LenSq(d);
    float len = LenSq(whole);
    float sn = sinf(s->o->yaw);
    float cs = cosf(s->o->yaw);
    face.Set(sn, 0.0f, cs);
    vel = s->veh->Vel(s->seg);
    float dot = Dot(face, vel);
    float flat = LenXZ(vel);
    int r;
    if (!(dist >= len * 0.6f) && state != 1 && state != 3) r = dot <= 0.0f ? 4 : 0;
    else if (!(slope <= 30.0f) && !(flat >= 1.0f)) r = state == 1 ? 2 : 5;
    else if (state != 0 && state != 4) { r = 3; if (!(dot <= 0.0f)) r = 1; }
    else r = dot <= 0.0f ? 4 : 0;
    return r;
}
