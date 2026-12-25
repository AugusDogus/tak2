// ppcdiff-run: PPC_VSTKFEQ=1 PPC_ARGS=a1=0x92000190,a2=0x92100190 PPC_POKE=0x92000190=0x8036A378,0x92100190=0x8036A378
// ppcdiff-run: PPC_VSTKFEQ=1 PPC_ARGS=a1=0x92000190,a2=0x92100190 PPC_POKE=0x92000190=0x8036A378,0x92100190=0x8036A378 PPC_SEEDSTUB=1
// ppcdiff-plain: off raw-bit inputs give |values| ~1e30 where the 6x6 solve's fused/unfused multiply-adds differ; --sane runs are exact to 1e-5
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
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f operator*(float s, const Vec3f& v) { return Vec3f(v.x * s, v.y * s, v.z * s); }
static inline Vec3f operator/(const Vec3f& v, float s) { return v * (1.0f / s); }
static inline Vec3f operator/=(Vec3f& v, float s) { v = v / s; return v; }
// Matrix times column vector
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct M33 : public Mtx33 {
    M33() {}
    M33(const Mtx33& b) : Mtx33(b) {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33 operator*(const M33& b) const
    {
        M33 r;
        r.m[0] = m[0] * b.m[0] + m[1] * b.m[3] + m[2] * b.m[6];
        r.m[1] = m[0] * b.m[1] + m[1] * b.m[4] + m[2] * b.m[7];
        r.m[2] = m[0] * b.m[2] + m[1] * b.m[5] + m[2] * b.m[8];
        r.m[3] = m[3] * b.m[0] + m[4] * b.m[3] + m[5] * b.m[6];
        r.m[4] = m[3] * b.m[1] + m[4] * b.m[4] + m[5] * b.m[7];
        r.m[5] = m[3] * b.m[2] + m[4] * b.m[5] + m[5] * b.m[8];
        r.m[6] = m[6] * b.m[0] + m[7] * b.m[3] + m[8] * b.m[6];
        r.m[7] = m[6] * b.m[1] + m[7] * b.m[4] + m[8] * b.m[7];
        r.m[8] = m[6] * b.m[2] + m[7] * b.m[5] + m[8] * b.m[8];
        return r;
    }
};
struct SurfacePair { F32 x0; F32 bounce; F32 slide; };
extern "C" {
extern char lbl_803E02F4[];
extern char lbl_803D3C58[];
void fn_802E7828(void*, float, float, const Vec3f*, const Vec3f*, int, int, U8, U8);
SurfacePair* fn_801B49FC(void*, int, int);
int fn_8020CD84(const Mtx33*, Mtx33*);   // transpose
int fn_801B6F38(F32*, F32*, int, float);   // solves a packed symmetric system in place
}
// Symmetric 6x6 matrix, upper triangle by rows
struct Sym66 {
    F32 m[21];
};
static inline bool Separating(float vn) { return vn >= 0.0f; }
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
// Contact response between two bodies at point p with normal n: solves a 6x6 system for the new angular
// momenta (w[0], w[1]) and derives the common impulse, then sets the velocities of both bodies.
extern "C" void fn_801B3174(Body* a, Body* b, const Vec3f& p, const Vec3f& n)
{
    Vec3f pva = a->VelocityAt(p);
    Vec3f pvb = b->VelocityAt(p);
    Vec3f rel = pva - pvb;
    float vn = Dot(n, rel);
    if (!Separating(vn)) {
        int matA = a->MaterialAt(p, n, -1);
        int matB = b->MaterialAt(p, Neg(n), -1);
        Vec3f t = rel - n * vn;
        Impact(-vn, t, &p, &n, a->Surface(), b->Surface(), matA, matB);
        SurfacePair* sp = fn_801B49FC(lbl_803D3C58, matA, matB);
        rel = rel * sp->slide + n * ((sp->bounce - sp->slide) * vn);
        Vec3f ca, va, wa, la;
        Vec3f cb, vb, wb, lb;
        Mtx33 ra, rb, rt;
        M33 in, ia, ib;
        float ma, mb;
        a->GetState(&ma, &in, &ca, &ra, &va, &wa);
        fn_8020CD84(&ra, &rt);
        ia = M33(rt) * in * M33(ra);
        la = wa * ra;
        b->GetState(&mb, &in, &cb, &rb, &vb, &wb);
        fn_8020CD84(&rb, &rt);
        ib = M33(rt) * in * M33(rb);
        lb = wb * rb;
        Vec3f da = ca - p;
        Vec3f db = cb - p;
        Vec3f mom = va * ma + vb * mb;
        Vec3f ha = la * ia + ma * Cross(da, va);
        Vec3f hb = lb * ib + mb * Cross(db, vb);
        Vec3f w[2];
        float mu = (ma + mb) / (ma * mb);
        w[0] = ha * mu - Cross(da, mom / mb + rel);
        w[1] = hb * mu - Cross(db, mom / ma - rel);
        Sym66 s;
        s.m[0] = mu * ia.m[0] + da.y * da.y + da.z * da.z;
        s.m[1] = mu * ia.m[1] - da.x * da.y;
        s.m[2] = mu * ia.m[2] - da.x * da.z;
        s.m[3] = -da.y * db.y - da.z * db.z;
        s.m[4] = da.y * db.x;
        s.m[5] = da.z * db.x;
        s.m[6] = mu * ia.m[4] + da.x * da.x + da.z * da.z;
        s.m[7] = mu * ia.m[5] - da.y * da.z;
        s.m[8] = da.x * db.y;
        s.m[9] = -da.x * db.x - da.z * db.z;
        s.m[10] = da.z * db.y;
        s.m[11] = mu * ia.m[8] + da.x * da.x + da.y * da.y;
        s.m[12] = da.x * db.z;
        s.m[13] = da.y * db.z;
        s.m[14] = -da.x * db.x - da.y * db.y;
        s.m[15] = mu * ib.m[0] + db.y * db.y + db.z * db.z;
        s.m[16] = mu * ib.m[1] - db.x * db.y;
        s.m[17] = mu * ib.m[2] - db.x * db.z;
        s.m[18] = mu * ib.m[4] + db.x * db.x + db.z * db.z;
        s.m[19] = mu * ib.m[5] - db.y * db.z;
        s.m[20] = mu * ib.m[8] + db.x * db.x + db.y * db.y;
        F32 x[6];
        x[0] = w[0].x;
        x[1] = w[0].y;
        x[2] = w[0].z;
        x[3] = w[1].x;
        x[4] = w[1].y;
        x[5] = w[1].z;
        fn_801B6F38(s.m, x, 6, 0.0001f);
        w[0].x = x[0];
        w[0].y = x[1];
        w[0].z = x[2];
        w[1].x = x[3];
        w[1].y = x[4];
        w[1].z = x[5];
        rel = (rel + Cross(w[0], da) - Cross(w[1], db)) / (ma + mb);
        mom /= ma + mb;
        a->SetVelocity(rel * mb + mom, MulCol(ra, w[0]));
        b->SetVelocity(rel * -ma + mom, MulCol(rb, w[1]));
    }
}
