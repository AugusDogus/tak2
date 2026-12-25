#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct H { char pad[4]; Vec3f v; };
struct O { char pad[0xc]; S32 n; GP(H) h[1]; };
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float DistSq(const Vec3f& a, const Vec3f& b) { return LenSq((a - b).Ref()); }
// Smallest squared distance from p to the n points.
extern "C" float fn_8025F6D4(O* o, Vec3f* p) {
    float best = DistSq(*p, o->h[0]->v);
    for (int i = 1; i < o->n; i++) {
        float s = DistSq(*p, o->h[i]->v);
        if (s < best) best = s;
    }
    return best;
}
