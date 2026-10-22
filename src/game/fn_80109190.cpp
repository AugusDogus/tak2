// ppcdiff_c: vsret=3
// ppcdiff-run: --sane PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_RET=fn_801084D4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_RET=fn_801084D4=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=f1=0.5 PPC_RET=fn_801084D4=0x92000000
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_801084D4=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
void fn_80108824(Vec3f* out, char* c);             // out a1=3   point on the rail at the current parameter
char* fn_801084D4(char* p, float r);               // rail segment at a parameter
void fn_8010817C(char* p, char* l, int f);         // segment end data (f: 0 start, 1 end)
void fn_80108248(Vec3f* out, char* c);             // out a1=3   rail direction
extern const float lbl_8035F488[];                 // 1e-7
}
static inline float Fabs(float x) { return __builtin_fabsf(x); }
// Equivalent (75%): the original keeps the x product in a register and reloads y/z of the scaled direction before the add.
// Camera rail position: with a zero blend the other camera's position (+0x8c) is returned; otherwise the rail
// point at the current parameter is taken (kept at +0x3c) and, when the parameter lies on a segment, both segment
// ends are refreshed and the rail direction scaled by +0x50 is added.
extern "C" Vec3f fn_80109190(char* c, char* other, float t)
{
    if (!OGe(Fabs(t), lbl_8035F488[0])) {
        return F(Vec3f, other, 0x8c);
    }
    Vec3f* pos = &F(Vec3f, c, 0x3c);
    Vec3f p;
    fn_80108824(&p, c);
    *pos = p;
    char* seg = fn_801084D4(c, F(F32, c, 0x4c));
    if (seg != 0) {
        fn_8010817C(c, seg, 0);
        fn_8010817C(c, seg, 1);
        Vec3f d;
        fn_80108248(&d, c);
        float s = F(F32, c, 0x50);
        p.Set(d.x * s, d.y * s, d.z * s);
        return *pos + p;
    }
    return *pos;
}
