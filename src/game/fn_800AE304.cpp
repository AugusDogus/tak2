// ppcdiff-run: --sane PPC_ARGS=f1=100.0 PPC_RET=fn_800AFE88=0x92000000 PPC_POKE=0x92000000=0,0x92000004=0,0x92000008=0,a2+0=0x3f800000,a2+4=0,a2+8=0,a1+0x4ac=0x41200000,a1+0x4b0=0,a1+0x4b4=0
// ppcdiff-run: --sane PPC_ARGS=f1=100.0 PPC_RET=fn_800AFE88=0x92000000 PPC_POKE=0x92000000=0,0x92000004=0,0x92000008=0,a2+0=0x3f800000,a2+4=0,a2+8=0,a1+0x4ac=0x3f000000,a1+0x4b0=0,a1+0x4b4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_RET=fn_800AFE88=0x92000000 PPC_POKE=0x92000000=0,0x92000004=0,0x92000008=0,a2+0=0x3f800000,a2+4=0,a2+8=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_800AFE88=0x92000000
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_800AFE88=0x92000000
#include "port/types.h"
#include "math/vec.h"
struct Trigger {
    char p0[0x410];
    char segment[0x4ac - 0x410];
    Vec3f end;
};
extern "C" Vec3f* fn_800AFE88(void* s, Vec3f* p);     // closest point of the segment to p (static result)
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
// Is p within `radius` of the trigger's segment and at least one unit away from the trigger's end point?
extern "C" int fn_800AE304(Trigger* o, Vec3f* p, float radius)
{
    Vec3f c = *fn_800AFE88(o->segment, p);
    if (LenSq(c - *p) > radius * radius)
        return 0;
    return LenSq(c - o->end) >= 1.0f;
}
