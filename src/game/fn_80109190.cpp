// ppcdiff_c: vsret=3
// ppcdiff-run: --sane PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_RET=fn_801084D4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_RET=fn_801084D4=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=f1=0.5 PPC_RET=fn_801084D4=0x92000000
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_801084D4=0x92000000
#include "port/types.h"
#include "math/vec.h"
struct Rail { char p0[0x3c]; Vec3f pos; S32 self; F32 radius, push; };
struct Cam { char p0[0x8c]; Vec3f pos; };
struct Hits;
extern "C" {
Vec3f fn_80108824(Rail*, Cam*, float);     // the pushed-out point for the default radius
Hits* fn_801084D4(Rail*, float);           // sphere query around pos
void fn_8010817C(Rail*, Hits*, int);         // collects the contacts (pass 0 and 1)
Vec3f fn_80108248(Rail*);                  // push-out vector
}
// Camera point pushed out of the scene: the first pass (fn_80108824) with the default radius, then a second sphere
// query with its own radius and push factor.
extern "C" Vec3f fn_80109190(Rail* o, Cam* cam, float t)
{
    if (!(__builtin_fabsf(t) >= 1e-07f)) return cam->pos;
    o->pos = fn_80108824(o, cam, t);
    Hits* h = fn_801084D4(o, o->radius);
    if (h) {
        fn_8010817C(o, h, 0);
        fn_8010817C(o, h, 1);
        Vec3f d = fn_80108248(o) * o->push; return o->pos + d;
    }
    return o->pos;
}
