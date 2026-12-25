#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct H { char pad[4]; Vec3f v; };
struct O { char pad[0xc]; S32 n; GP(H) h[1]; };
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float DistSq(const Vec3f& a, const Vec3f& b) { return LenSq((a - b).Ref()); }
// The one of the n points closest to p.
extern "C" H* fn_8025F5A4(O* o, Vec3f* p) {
    float best = DistSq(*p, o->h[0]->v);
    int nearest = 0;
    for (int i = 1; i < o->n; i++) {
        float s = DistSq(*p, o->h[i]->v);
        if (s < best) { best = s; nearest = i; }
    }
    return o->h[nearest];
}
