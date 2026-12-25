// ppcdiff-run: PPC_ARGS=a2=1,f1=0.5,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100000=0x40000000,0x92100004=0x40000000
// ppcdiff-run: PPC_ARGS=a2=1,f1=50.0,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100000=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0,f1=0.5,f2=2.0
// ppcdiff-run: PPC_ARGS=a2=1,f1=0.5,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100000=0x40000000,a3+0=0,a3+8=0
// ppcdiff-run: PPC_ARGS=a2=1,f1=0.5,f2=0.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100000=0x40000000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
// Affine 4x4 (row vectors, position in row 3).
struct M4 {
    F32 m[4][4];
    // World point to local space of a rigid matrix.
    void ToLocal(Vec3f& out, const Vec3f& p) const
    {
        float x = p.x - m[3][0], y = p.y - m[3][1], z = p.z - m[3][2];
        out.Set(x * m[0][0] + y * m[0][1] + z * m[0][2], x * m[1][0] + y * m[1][1] + z * m[1][2],
                x * m[2][0] + y * m[2][1] + z * m[2][2]);
    }
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct Config { F32 radius, speed; };
struct Body {
    char p0[0x88c];
    M4 frame;                            // 0x88c
    char p8cc[0x8d8 - 0x8cc];
    Vec3f push;                          // 0x8d8
    char p8e4[0x9a8 - 0x8e4];
    GP(Config) cfg;                      // 0x9a8
    const M4& Frame() const { return frame; }
};
// Steering push of a vehicle-like body (p) along a given flat direction (third sibling of fn_800E0874): applied when
// `on` is set and the squared distance d2 is below the square of the config value +0, with the config speed +4.
extern "C" void fn_800E0F40(Body* p, int on, float d2, float mass, Vec3f* dir)
{
    if (!on) return;
    if (d2 >= p->cfg->radius * p->cfg->radius) return;
    Vec3f d = *dir;
    SetY(d, 0.0f);
    d.Normalize();
    Vec3f l, v = d * p->cfg->speed;
    p->Frame().ToLocal(l, v);
    p->push += l * 0.03333f * (1.0f / mass);
}
