// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0x3f800000,a2+0x1c=0
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0x3f800000,a2+0x1c=1
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0x41200000,a2+0x1c=1
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0,a2+0x1c=1
// ppcdiff-run: PPC_POKE=a2+8=0x40000000,a2+0xc=0x3f800000,a2+0x1c=1,a2+0x24=0,a2+0x28=0x3f800000,a2+0x2c=0,a2+0x30=0x3f800000,a2+0x34=0x3f800000,a2+0x38=0
#include "port/types.h"
#include "math/vec.h"
struct Contact { char p0[8]; F32 radius, dist2; Vec3f p10; S32 hasAxis; F32 f20; Vec3f axis; Vec3f dir; Vec3f pos; };
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Push-out vector of a sphere contact: zero when not penetrating or at the centre, else direction *
// (radius / distance - 1), without its component along the constraint axis when there is one.
extern "C" Vec3f fn_80108248(Contact* c)
{
    Vec3f r(0.0f, 0.0f, 0.0f);
    if (c->dist2 >= c->radius * c->radius) return r;
    float d = fn_8018CF54(c->dist2);
    if (IsZero(d, c->radius)) return r;
    r = c->dir * (c->radius / d - 1.0f);
    if (c->hasAxis) {
        Vec3f n, q;
        q = c->pos - c->p10;
        float k = Dot(r, c->axis) / c->axis.Length();
        n = c->axis * k;
        r = r - n;
    }
    return r;
}
