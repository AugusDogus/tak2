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
    float d = sqrtf(c->dist2);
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
