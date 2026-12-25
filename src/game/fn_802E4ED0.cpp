// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=2,a4=2 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=2,a4=2 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0,a4=0 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=0,a4=0 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=4,a4=4 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=4,a4=4 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0,a4=2 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=0,a4=2 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=2,a4=4 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=2,a4=4 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=4,a4=0 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=4,a4=0 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=3,a4=1 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=3,a4=1 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=1,a4=3 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=1,a4=3 PPC_POKE=a2+0x94=5,a2+0x98=5,a2+0xac=0x91400000,0x91400024=0x10,0x9140002c=0x91410000
#include "port/types.h"
#include "math/vec.h"
// Cross product with cofactors, proved by fn_801B1D18, fn_801B5CF8, fn_801B05A4, fn_801B299C. Needs port/types.h, math/vec.h.
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; };
struct VertBuf {
    GP(VbDesc) d;
    Vec3f& Pos(int i) { return *(Vec3f*)(d->data + i * d->stride); }
};
struct Water {
    char pad[0x94]; S32 w, h; F32 dx, dy, idx, idy; VertBuf mesh;
    Vec3f* At(int x, int y)
    {
        if (x < 0 || x >= w || y < 0 || y >= h) return 0;
        return &mesh.Pos(x + y * w);
    }
};
// Surface normal of a grid vertex: normalised sum of the cross products of consecutive neighbour offsets.
extern "C" Vec3f fn_802E4ED0(Water* g, int x, int y)
{
    Vec3f* c = &g->mesh.Pos(x + y * g->w);
    Vec3f n(0.0f, 0.0f, 0.0f);
    Vec3f* p[8];
    p[0] = g->At(x + 1, y);
    p[1] = g->At(x + 1, y + 1);
    p[2] = g->At(x, y + 1);
    p[3] = g->At(x - 1, y + 1);
    p[4] = g->At(x - 1, y);
    p[5] = g->At(x - 1, y - 1);
    p[6] = g->At(x, y - 1);
    p[7] = g->At(x + 1, y - 1);
    Vec3f d[8];
    if (p[0]) d[0] = *p[0] - *c;
    if (p[1]) d[1] = *p[1] - *c;
    if (p[2]) d[2] = *p[2] - *c;
    if (p[3]) d[3] = *p[3] - *c;
    if (p[4]) d[4] = *p[4] - *c;
    if (p[5]) d[5] = *p[5] - *c;
    if (p[6]) d[6] = *p[6] - *c;
    if (p[7]) d[7] = *p[7] - *c;
    if (p[0] && p[1]) n += Cross(d[0], d[1]);
    if (p[1] && p[2]) n += Cross(d[1], d[2]);
    if (p[2] && p[3]) n += Cross(d[2], d[3]);
    if (p[3] && p[4]) n += Cross(d[3], d[4]);
    if (p[4] && p[5]) n += Cross(d[4], d[5]);
    if (p[5] && p[6]) n += Cross(d[5], d[6]);
    if (p[6] && p[7]) n += Cross(d[6], d[7]);
    if (p[7] && p[0]) n += Cross(d[7], d[0]);
    float l = n.Length();
    n *= 1.0f / l;
    return n;
}
