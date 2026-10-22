// ppcdiff-run: --sane PPC_ARGS=f1=100.0 PPC_RET=fn_800AFE88=0x92000000 PPC_POKE=0x92000000=0,0x92000004=0,0x92000008=0,a2+0=0x3f800000,a2+4=0,a2+8=0,a1+0x4ac=0x41200000,a1+0x4b0=0,a1+0x4b4=0
// ppcdiff-run: --sane PPC_ARGS=f1=100.0 PPC_RET=fn_800AFE88=0x92000000 PPC_POKE=0x92000000=0,0x92000004=0,0x92000008=0,a2+0=0x3f800000,a2+4=0,a2+8=0,a1+0x4ac=0x3f000000,a1+0x4b0=0,a1+0x4b4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_RET=fn_800AFE88=0x92000000 PPC_POKE=0x92000000=0,0x92000004=0,0x92000008=0,a2+0=0x3f800000,a2+4=0,a2+8=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_800AFE88=0x92000000
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_800AFE88=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
Vec3f* fn_800AFE88(char* s, Vec3f* p);     // closest point of the trigger's segment (+0x410) to p (static result)
extern const float lbl_8035B600[];         // 1
}
static inline float Dist2(const Vec3f& a, const Vec3f& b)
{
    Vec3f d = a - b;
    return (d * d).Ref().Sum();
}
// Equivalent (45% native): same temporaries, different scheduling / float register numbering.
// Is p within `radius` of the trigger's segment and at least one unit away from the trigger's end point (+0x4ac)?
extern "C" int fn_800AE304(char* o, Vec3f* p, float radius)
{
    Vec3f c = *fn_800AFE88(o + 0x410, p);
    if (Dist2(c, *p) > radius * radius) return 0;
    return !OLt(Dist2(c, F(Vec3f, o, 0x4ac)), lbl_8035B600[0]);
}
