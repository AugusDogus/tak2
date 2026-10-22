#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct H { char pad[4]; Vec3f v; };
struct O { char pad[0xc]; S32 n; GP(H) h[1]; };
extern "C" float fn_8025F6D4(O* o, Vec3f* p) {
    Vec3f d = *p - o->h[0]->v;
    float best = (d * d).Ref().Sum();
    for (int i = 1; i < o->n; i++) {
        Vec3f e = *p - o->h[i]->v;
        float s = (e * e).Ref().Sum();
        if (s < best) best = s;
    }
    return best;
}
