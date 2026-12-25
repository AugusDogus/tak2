#include "port/types.h"
#include "math/vec.h"
struct Rgba { U8 r, g, b, a; };
extern "C" {
void fn_801BF34C(int, Rgba*);                          // debug colour index -> RGBA
void DebugDraw__QueueLine(const Vec3f*, const Vec3f*, Rgba*);   // line; in a1=3 a2=3
int fn_8020CBE0(Mtx33*, Mtx33*);                       // 3x3 inverse; out a2=9
}
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline const Vec3f& Self(const Vec3f& v) { return v; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    Self(r).Set(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
    return r;
}
static inline void SetCol(Mtx33& M, int i, const Vec3f& v) { M.m[i] = v.x; M.m[3 + i] = v.y; M.m[6 + i] = v.z; }

// Debug triangle a-b-c: with a degenerate edge just the outline; otherwise lines from each corner
// to the corner of an inner triangle inset by min(inset, inradius * clamp(frac, 0, 1)), and the
// inner triangle.
extern "C" void fn_801BE82C(const Vec3f* a, const Vec3f* b, const Vec3f* c, int col, float inset, float frac)
{
    Rgba cb;
    fn_801BF34C(col, &cb);
    Vec3f e0 = *b - *a;
    Vec3f e1 = *c - *b;
    Vec3f e2 = *a - *c;
    float la = e0.Length();
    float lb = e1.Length();
    float lc = e2.Length();
    if (IsZero(la, 1.0f) || IsZero(lb, 1.0f) || IsZero(lc, 1.0f)) {
        DebugDraw__QueueLine(a, b, &cb);
        DebugDraw__QueueLine(b, c, &cb);
        DebugDraw__QueueLine(c, a, &cb);
        return;
    }
    e0 *= 1.0f / la;
    e1 *= 1.0f / lb;
    e2 *= 1.0f / lc;
    float r = sqrtf((lb + lc - la) * (lc + la - lb) * (la + lb - lc) / (la + lb + lc)) * 0.5f;
    if (frac <= 0.0f) r = 0.0f;
    else if (!(frac >= 1.0f)) r *= frac;
    Vec3f off;
    if (!(inset >= r)) off.Set(0.0f, inset, 0.0f);
    else off.Set(0.0f, r, 0.0f);
    Vec3f n;
    if (!(la >= lb)) {
        if (!(la >= lc)) n = Cross(e2, Neg(e1));
        else n = Cross(e1, Neg(e0));
    } else {
        if (!(lb >= lc)) n = Cross(e0, Neg(e2));
        else n = Cross(e1, Neg(e0));
    }
    float nl = n.Length();
    n *= 1.0f / nl;
    PORT_TEMP0(Mtx33, M);    // both go to fn_8020CBE0: guest memory on the host
    PORT_TEMP0(Mtx33, Mi);
    Vec3f ai;
    SetCol(M, 2, n);
    SetCol(M, 0, e0 + e2);
    SetCol(M, 1, Cross(n, e0));
    if (fn_8020CBE0(&M, &Mi)) ai = *a + off * Mi;
    else ai = *a;
    Vec3f bi;
    SetCol(M, 0, e1 + e0);
    SetCol(M, 1, Cross(n, e1));
    if (fn_8020CBE0(&M, &Mi)) bi = *b + off * Mi;
    else bi = *b;
    Vec3f ci;
    SetCol(M, 0, e2 + e1);
    SetCol(M, 1, Cross(n, e2));
    if (fn_8020CBE0(&M, &Mi)) ci = *c + off * Mi;
    else ci = *c;
    DebugDraw__QueueLine(a, &ai, &cb);
    DebugDraw__QueueLine(b, &bi, &cb);
    DebugDraw__QueueLine(c, &ci, &cb);
    DebugDraw__QueueLine(&ai, &bi, &cb);
    DebugDraw__QueueLine(&bi, &ci, &cb);
    DebugDraw__QueueLine(&ci, &ai, &cb);
}
