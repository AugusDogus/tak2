#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037A230[];       // 1.0
extern const F32 lbl_8037A234[];       // 0.5
extern const F32 lbl_8037A238[];       // 0.0
float fn_8018CF54(float);                // sqrtf
void fn_801BF34C(void*, S32*);           // colour conversion
void fn_802B5854(void*, void*, S32*);    // line; in a1=3 a2=3
int fn_8020CBE0(Mtx33*, Mtx33*);         // 3x3 inverse; out a2=9
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    return Vec3f(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
// Vertex v moved inwards: solve off = x * M with M's columns (edge sum, n x edge, n).
static inline Vec3f Inset(const Vec3f& v, const Vec3f& sum, const Vec3f& w, const Vec3f& n, const Vec3f& off)
{
    PORT_TEMP0(Mtx33, M);    // both go to fn_8020CBE0: guest memory on the host
    PORT_TEMP0(Mtx33, Mi);
    M.m[0] = sum.x; M.m[1] = w.x; M.m[2] = n.x;
    M.m[3] = sum.y; M.m[4] = w.y; M.m[5] = n.y;
    M.m[6] = sum.z; M.m[7] = w.z; M.m[8] = n.z;
    if (fn_8020CBE0(&M, &Mi)) return v + off * Mi;
    return v;
}

// Debug triangle a-b-c: with a degenerate edge just the outline; otherwise lines from each corner
// to the corner of an inner triangle inset by min(inset, inradius * clamp(frac, 0, 1)), and the
// inner triangle.
extern "C" void fn_801BE82C(Vec3f* a, Vec3f* b, Vec3f* c, void* col, float inset, float frac)
{
    S32 cb[2];
    fn_801BF34C(col, cb);
    Vec3f e0 = *b - *a;
    Vec3f e1 = *c - *b;
    Vec3f e2 = *a - *c;
    float la = fn_8018CF54(e0.x * e0.x + e0.y * e0.y + e0.z * e0.z);
    float lb = fn_8018CF54(e1.x * e1.x + e1.y * e1.y + e1.z * e1.z);
    float lc = fn_8018CF54(e2.x * e2.x + e2.y * e2.y + e2.z * e2.z);
    float one = lbl_8037A230[0];
    if (IsZero(la, one) || IsZero(lb, one) || IsZero(lc, one)) {
        fn_802B5854(a, b, cb);
        fn_802B5854(b, c, cb);
        fn_802B5854(c, a, cb);
        return;
    }
    float s = la + lb;
    float q = (lb + lc - la) * (lc + la - lb) * (s - lc) / (s + lc);
    e0 = e0 * (one / la);
    e1 = e1 * (one / lb);
    e2 = e2 * (one / lc);
    float r = fn_8018CF54(q) * lbl_8037A234[0];
    if (!(frac > lbl_8037A238[0])) r = lbl_8037A238[0];
    else if (!(frac >= one)) r = r * frac;
    Vec3f off;
    off.y = inset >= r ? r : inset;
    off.z = lbl_8037A238[0];
    off.x = lbl_8037A238[0];
    Vec3f n;
    if (!(la >= lb)) {
        if (!(la >= lc)) n = Cross(e2, Vec3f(-e1.x, -e1.y, -e1.z));
        else n = Cross(e1, Vec3f(-e0.x, -e0.y, -e0.z));
    } else {
        if (!(lb >= lc)) n = Cross(e0, Vec3f(-e2.x, -e2.y, -e2.z));
        else n = Cross(e1, Vec3f(-e0.x, -e0.y, -e0.z));
    }
    float nl = fn_8018CF54(n.x * n.x + n.y * n.y + n.z * n.z);
    n = n * (one / nl);
    Vec3f ai = Inset(*a, e0 + e2, Cross(n, e0), n, off);
    Vec3f bi = Inset(*b, e1 + e0, Cross(n, e1), n, off);
    Vec3f ci = Inset(*c, e2 + e1, Cross(n, e2), n, off);
    fn_802B5854(a, &ai, cb);
    fn_802B5854(b, &bi, cb);
    fn_802B5854(c, &ci, cb);
    fn_802B5854(&ai, &bi, cb);
    fn_802B5854(&bi, &ci, cb);
    fn_802B5854(&ci, &ai, cb);
}
