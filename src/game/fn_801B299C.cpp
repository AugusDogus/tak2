#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Matrix times column vector
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline Vec3f operator*(float s, const Vec3f& v) { return Vec3f(v.x * s, v.y * s, v.z * s); }
struct SurfacePair { F32 x0; F32 bounce; F32 slide; };
extern "C" {
extern char lbl_803E02F4[];
extern char lbl_803D3C58[];
void fn_802E7828(void*, float, float, const Vec3f*, const Vec3f*, int, int, U8, U8);
SurfacePair* SurfSurf__GetPairCell(void*, int, int);
int MathUtil__SolveSymmetricSystem(F32*, F32*, int, float);
}
// Symmetric 3x3 matrix, upper triangle: xx xy xz yy yz zz
struct Sym33 {
    F32 m[6];
};
// Report an impact: normal speed v, sliding velocity t
static inline void Impact(float v, const Vec3f& t, const Vec3f* p, const Vec3f* n, int surface, int k, U8 mat, U8 other)
{
    fn_802E7828(lbl_803E02F4, v, t.Length(), p, n, surface, k, mat, other);
}
struct Body {
    VS5(a)
    virtual int Surface();                                    // V5
    VS2(b)
    virtual Vec3f VelocityAt(const Vec3f& p);                 // V8
    VS2(c)
    virtual int MaterialAt(const Vec3f& p, const Vec3f& n, int k);  // V11
    VS8(d)
    virtual void GetState(F32* mass, Mtx33* inertia, Vec3f* center, Mtx33* orient, Vec3f* vel, Vec3f* angVel);  // V20
    virtual void SetVelocity(const Vec3f& vel, const Vec3f& angVel);  // V21
};
// Contact response at point p with normal n against a surface moving with velocity sv and material other.
extern "C" void fn_801B299C(Body* o, const Vec3f& p, const Vec3f& sv, const Vec3f& n, int other)
{
    Vec3f center;
    Vec3f vel;
    Vec3f angVel;
    Vec3f rel;
    Vec3f pv;
    Vec3f r;
    Mtx33 orient;
    Mtx33 inertia;
    Sym33 s;
    float mass;
    o->GetState(&mass, &inertia, &center, &orient, &vel, &angVel);
    pv = o->VelocityAt(p);
    r = MulCol(orient, center - p);
    rel = pv - sv;
    float vn = Dot(n, rel);
    if (!(vn >= 0.0f)) {
        int mat = o->MaterialAt(p, n, -1);
        Vec3f t = rel - n * vn;
        Impact(-vn, t, &p, &n, o->Surface(), 0, mat, other);
        SurfacePair* sp = SurfSurf__GetPairCell(lbl_803D3C58, mat, other);
        pv = rel * sp->slide + n * ((sp->bounce - sp->slide) * vn) + sv;
        angVel = angVel * inertia + mass * Cross(r, MulCol(orient, vel - pv));
        s.m[0] = inertia.m[0] + mass * (r.y * r.y + r.z * r.z);
        s.m[1] = inertia.m[1] - mass * r.x * r.y;
        s.m[2] = inertia.m[2] - mass * r.x * r.z;
        s.m[3] = inertia.m[4] + mass * (r.x * r.x + r.z * r.z);
        s.m[4] = inertia.m[5] - mass * r.y * r.z;
        s.m[5] = inertia.m[8] + mass * (r.x * r.x + r.y * r.y);
        F32 x[3];
        x[0] = angVel.x;
        x[1] = angVel.y;
        x[2] = angVel.z;
        MathUtil__SolveSymmetricSystem(s.m, x, 3, 0.0001f);
        angVel.x = x[0];
        angVel.y = x[1];
        angVel.z = x[2];
        o->SetVelocity(pv - Cross(r, angVel) * orient, angVel);
    }
}
