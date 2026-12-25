// ppcdiff-run: PPC_POKE=a1+0x94=3,a1+0x98=3
// ppcdiff-run: PPC_POKE=a1+0x94=4,a1+0x98=2 PPC_SEEDSTUB=1
// ppcdiff: vfill=3 vargs=1
#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetRow(int i, const Vec3f& v) { m[i][0] = v.x; m[i][1] = v.y; m[i][2] = v.z; }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};
static inline Vec3f operator*(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
// Cross product with cofactors, proved by fn_801B1D18, fn_801B5CF8, fn_801B05A4, fn_801B299C. Needs port/types.h, math/vec.h.
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }
extern "C" float fn_8026BB1C(void*);   // path length
struct Path {
    char pad[0x14];
    virtual void p0();
    virtual Vec3f Point(float t);        // +0x10
    virtual Vec3f Tangent(float t);      // +0x18
    float Length() { return fn_8026BB1C(this); }
    Vec3f PointAt(float u) { return Point(u * Length()); }
    Vec3f TangentAt(float u) { return Tangent(u * Length()); }
};
struct VertBuf { GP(void) d; };
// Update of one grid vertex: mask 2 sets the position.
struct Req { U32 mask; S32 a; Vec3f pos; F32 r; S32 off; S32 b; };
struct Water {
    char pad[0x94]; S32 w, h; F32 dx, dy, idx, idy; VertBuf mesh; char padb0[0x3b8 - 0xb0];
    GP(Path) a; GP(Path) b;
};
extern "C" {
void fn_802E1AA0(Water*, M4*);          // in a2=16
int fn_8020E6CC(M4*, M4*);         // in a1=16 out a2=16
int fn_802E1610(Water*, int, int, Req*);  // in a4=5 ign a4=1
void fn_802E17A0(Water*);
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
}
// Spans the grid between two paths: builds the frame of the strip at the middle, then moves every
// vertex to the interpolation between a(t) and b(t), in that frame.
extern "C" int fn_802E6394(Water* g, Path* a, Path* b)
{
    g->a = a;
    g->b = b;
    Vec3f mid = (a->PointAt(0.5f) + b->PointAt(0.5f)) * 0.5f;
    Vec3f dir = Unit(a->TangentAt(0.5f) + b->TangentAt(0.5f));
    Vec3f side = Unit(a->PointAt(0.5f) - b->PointAt(0.5f));
    Vec3f nrm = Cross(dir, side);
    float l = nrm.Length();
    nrm *= 1.0f / l;
    side = Cross(dir, nrm);
    PORT_TEMP0(M4, M);
    M.SetIdentity();
    M.SetRow(0, side);
    M.SetRow(1, dir);
    M.SetRow(2, nrm);
    M.SetRow(3, mid);
    fn_802E1AA0(g, &M);
    PORT_TEMP0(M4, N);
    fn_8020E6CC(&M, &N);
    PORT_TEMP0(Req, q);
    q.mask = 2;
    fn_802C0C7C(&g->mesh);
    float du = 1.0f / ((float)g->w - 1.0f);
    float dv = 1.0f / ((float)g->h - 1.0f);
    float v = 0.0f;
    for (int j = 0; j < g->h; j++, v += dv) {
        Vec3f p = a->PointAt(v);
        Vec3f e = b->PointAt(v);
        Vec3f d = e - p;
        float u = 0.0f;
        for (int i = 0; i < g->w; i++, u += du) {
            q.pos = (p + d * u) * N;
            fn_802E1610(g, i, j, &q);
        }
    }
    fn_802E17A0(g);
    fn_802C0E3C(&g->mesh);
    return 1;
}
