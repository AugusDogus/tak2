#include "port/types.h"
#include "math/vec.h"
struct Mat : Mtx33 {
    void SetRight(const Vec3f& v) { m[0] = v.x; m[1] = v.y; m[2] = v.z; }
    void SetFwd(const Vec3f& v) { m[3] = v.x; m[4] = v.y; m[5] = v.z; }
    void SetUp(const Vec3f& v) { m[6] = v.x; m[7] = v.y; m[8] = v.z; }
};
struct Owner { char p0[0x34]; Vec3f pos; Mat rot; char p64[0x36c - 0x64]; F32 yaw; };
struct Point { char p0[0x28]; Vec3f pos; };   // 0x34 bytes
struct Path;
extern "C" {
void fn_802417A4(Path*, int, Vec3f*);     // out a3=3   direction of a point
int fn_80242708(Path*, Vec3f*, Vec3f*, S32*, F32*);   // in a2=3 out a3=3 a5=1   closest point on the path
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}
struct Path {
    char p0[8]; S32 n; GP(Point) pts;
    const Vec3f& Pos(int i) { return pts[i].pos; }
    void Dir(int i, Vec3f& d) { fn_802417A4(this, i, &d); }
};
struct Vehicle { char p0[0x40c]; Path path; };
struct Swing {
    GP(Owner) o; char p4[0x18]; Vec3f grab; char p28[4]; Vec3f feet; char p38[0x2c];
    S16 seg; S32 cur; char p6c[4]; F32 dist; char p74[8]; GP(Vehicle) veh;
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
// Follow-camera orientation along a path: takes the path tangent at the current segment (+0x64),
// finds the closest segment/point (fn_80242708) for the next one (+0x68), then rebuilds the
// camera basis (rows at cam+0x40: side, tangent, up) from the tangent and the camera pitch
// (cam+0x36c) and places the camera (cam+0x34) at the path point minus the offset (+0x1c) carried
// through the new basis.
extern "C" int fn_80144698(Swing* s)
{
    PORT_TEMP0(Vec3f, fwd);
    s->veh->path.Dir(s->seg, fwd);
    Flip(fwd);
    Path* path = &s->veh->path;
    Vec3f at = path->Pos(s->seg - 1) - fwd * s->dist;
    if (s->seg < path->n - 1) {
        PORT_TEMP(Vec3f, p)(at + (s->feet - s->grab) * s->o->rot);
        PORT_TEMP0(Vec3f, near);
        PORT_TEMP0(F32, frac);
        fn_80242708(path, &p, &near, &s->cur, &frac);
        if (s->cur > s->seg) {
            near = at - near;
            if (Normalize(near)) fwd = near;
        } else {
            s->cur = s->seg;
        }
    } else {
        s->cur = s->seg;
    }
    Vec3f v;
    float sn = fn_8018D424(s->o->yaw);
    float cs = fn_8018D25C(s->o->yaw);
    v.x = sn;
    SetY(v, 0.0f);
    v.z = cs;
    if (!(Y(fwd) >= 0.0f)) Flip(v);
    Vec3f up(v.x * Y(fwd), -v.x * fwd.x - v.z * Z(fwd), v.z * Y(fwd));
    NormFast(up);
    if (!(Dot(up, v) >= 0.0f)) Flip(up);
    Owner* o = s->o;
    o->rot.SetRight(Cross(fwd, up));
    s->o->rot.SetFwd(fwd);
    s->o->rot.SetUp(up);
    s->o->pos = at - s->grab * s->o->rot;
}
