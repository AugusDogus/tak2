#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff_c: frange=3
#include "math/vec.h"
struct Owner { char p0[0x36c]; F32 yaw; };
struct Point { char p0[0x28]; Vec3f pos; };                                  // 0x34 bytes
struct Seg { char p0[0x18]; Vec3f start; Vec3f vel; char p30[0x18]; Vec3f force; char p54[0x18]; void SetForce(const Vec3f& v) { force = v; } };   // 0x6c bytes
struct Path {
    char p0[8]; S32 n; GP(Point) pts; char p10[0x2c]; GP(Seg) segs; char p40[0x2c]; F32 step;
    const Vec3f& Force(int i) { return segs[i].force; }
    const Vec3f& Pos(int i) { return pts[i].pos; }
    // Velocity along segment i: the stored one when the time step is unusable.
    Vec3f Vel(int i)
    {
        if (IsZero(step, 1.0f)) return segs[i].vel;
        float inv = 1.0f / step;
        return (pts[i].pos - segs[i].start).Ref() * inv;
    }
};
struct Vehicle {
    char p0[0x40c]; Path path; char p47c[0x198]; S32 fixedYaw; F32 yaw;      // +0x614
    Vec3f Vel(int i) { return path.Vel(i); }
};
struct Swing { char p0[0x5c]; F32 yawRange; char p60[4]; S16 seg; char p66[0x16]; GP(Vehicle) veh; };
struct State { GP(Owner) o; S32 f4, on; GP(Swing) swing; };
struct Level { S32 f0, type; };
struct Game { char p0[0x3a0]; GP(Level) level; };
extern "C" {
extern const F32 lbl_80406F68, lbl_80406F6C, lbl_80406F70;   // pi, 2 pi, pi / 2
extern F32 lbl_80406F88;                 // degrees -> radians
extern GP(Game) lbl_80404F64;
extern Mtx33 lbl_803D60B8;
float fn_8018C24C(float, float);         // atan2f
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
void fn_8010F210(Owner*, F32*, F32*);     // out a2=1 a3=1   stick
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float DotXZ(const Vec3f& a, const Vec3f& b) { return a.x * b.x + a.z * b.z; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float LenXZ(const Vec3f& v) { return fn_8018CF54(v.x * v.x + Z(v) * Z(v)); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Bend the path point of the camera rail: swing the segment at the current index towards the pull
// direction (angle from the first point), scaled by how far inside the 25 degree cone it is.
extern "C" void fn_80145E04(State* s)
{
    if (!s->on) return;
    Vec3f d = s->swing->veh->path.Pos(0) - s->swing->veh->path.Pos(s->swing->seg);
    float ang = Atan2(LenXZ(d), Y(d));
    float limit = lbl_80406F88 * 25.0f;
    if (!(ang >= limit)) {
        float power = (1.0f - ang / limit) * 160.0f;
        Vec3f vel = s->swing->veh->Vel(s->swing->seg);
        float yaw;
        if (s->swing->veh->fixedYaw) {
            yaw = __builtin_fabsf(s->o->yaw - s->swing->veh->yaw);
            if (yaw > lbl_80406F70 * 3.0f) yaw = lbl_80406F6C - yaw;
            else if (yaw > lbl_80406F68) yaw = yaw - lbl_80406F68;
            else if (yaw > lbl_80406F70) yaw = lbl_80406F68 - yaw;
            if (!(yaw < s->swing->yawRange)) yaw = s->o->yaw;
            else yaw = s->swing->veh->yaw;
        } else {
            PORT_TEMP0(F32, side);
            PORT_TEMP0(F32, other);
            fn_8010F210(s->o, &side, &other);
            if (lbl_80404F64->level->type == 0x1c) yaw = side * lbl_80406F70;
            else yaw = s->o->yaw;
        }
        float sn = fn_8018D424(yaw);
        float cs = fn_8018D25C(yaw);
        Vec3f dir;
        dir.x = sn;
        SetY(dir, 0.0f);
        dir.z = cs;
        Vec3f push = dir * power;
        if (!(Dot(push, vel) >= 0.0f)) push *= -1.0f;
        Vec3f g = dir * lbl_803D60B8;
        g *= DotXZ(g, vel) * 0.8f;
        push -= g;
        push += s->swing->veh->path.Force(s->swing->seg);
        s->swing->veh->path.segs[s->swing->seg].SetForce(push);
    }
}
