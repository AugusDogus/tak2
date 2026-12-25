#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
// Nine elements by rows; the last one by reference: retail loads it after the other stores.
static inline void Set(Mtx33& r, float a, float b, float c, float d, float e, float f, float g, float h, const F32& i)
{
    r.m[0] = a; r.m[1] = b; r.m[2] = c;
    r.m[3] = d; r.m[4] = e; r.m[5] = f;
    r.m[6] = g; r.m[7] = h; r.m[8] = i;
}
struct Target { char p0[8]; F32 height; char pc[0x18]; GP(Vec3f) pos; };
struct Viewer { S32 f0; GP(Target) target; char p8[0x28]; Mtx33 rot; Vec3f pos; };
// Places a viewer frame (matrix c+0x30, position c+0x54) looking at the target (c+4: point pointer at +0x24 raised
// by +8) from the side of `from`: the horizontal direction target -> from (or +z) tilted up 35 degrees is the frame's
// third row, the first row is horizontal and perpendicular, the second their cross product; the position is 5 units
// from the target along the second row.
extern "C" void fn_8013D8B4(Viewer* c, Vec3f* from)
{
    Vec3f at = *c->target->pos;
    AddY(at, c->target->height);
    Vec3f d = *from - at;
    SetY(d, 0.0f);
    if (!Normalize(d)) d.Set(0.0f, 0.0f, 1.0f);
    d *= 0.819152f;
    SetY(d, 0.573576f);
    Vec3f side(d.z, 0.0f, -d.x);
    Vec3f up = Cross(d, side);
    c->pos = at + up * 5.0f;
    Set(c->rot, side.x, side.y, side.z, up.x, up.y, up.z, d.x, d.y, d.z);
}
