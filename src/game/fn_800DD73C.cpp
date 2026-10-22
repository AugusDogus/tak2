// ppcdiff-run: --sane PPC_ARGS=a4=0 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,a2+0=0
// ppcdiff-run: --sane PPC_ARGS=a4=0 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,a2+0=0 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ARGS=a4=0 PPC_POKE=0x803C5D1C=5,0x803C5D20=0xff,a2+0=6 PPC_RET=fn_802C1648=1
// ppcdiff-run: --sane PPC_ARGS=a4=0 PPC_POKE=0x803C5D1C=5,0x803C5D20=0xff,a2+0=6 PPC_RET=fn_802C1648=0
// ppcdiff-run: --sane PPC_ARGS=a4=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_803C5D1C[];               // class id / mask
extern const S32 lbl_80407090;           // result: not handled
extern const S32 lbl_80407098;           // result: handled
void fn_800DD944(char*, Vec3f* pos, Vec3f* nrm, float depth);   // in a2=3 a3=3
float fn_8018CF54(float);                // sqrt
int fn_802C1648(char*, Vec3f*, Vec3f*);   // out a2=3 a3=3
void fn_802C217C(void*, Vec3f*, Vec3f*, F32*, F32*);  // in a2=3 a3=3 out a4=1 a5=1
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
// Contact callback of an object (s) against `other` through a collision shape: skipped when `skip` is set. For
// an object of class lbl_803C5D1C the contact point is its position and the normal the unit direction from it to
// s's target (+0x11c); for anything else point and normal come from the shape (fn_802C1648). The penetration
// (difference of the two extents from fn_802C217C) is then reported to fn_800DD944.
extern "C" S32 fn_800DD73C(char* s, char* other, char* shape, int skip)
{
    if (skip != 0) return lbl_80407090;
    PORT_TEMP0(Vec3f, p);
    PORT_TEMP0(Vec3f, n);
    PORT_TEMP0(F32, a);
    PORT_TEMP0(F32, b);
    if ((F(S32, other, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0]) {
        p.x = F(F32, other, 0x34); p.y = F(F32, other, 0x38); p.z = F(F32, other, 0x3c);
        char* t = F(GP(char), s, 0x11c);
        float dx = F(F32, t, 0x34) - p.x, dy = F(F32, t, 0x38) - p.y, dz = F(F32, t, 0x3c) - p.z;
        float len = fn_8018CF54(dx * dx + dy * dy + dz * dz);
        if (!Tiny(len, 1.0f)) {
            float inv = 1.0f / len;
            dx *= inv; dy *= inv; dz *= inv;
        }
        n.x = dx; n.y = dy; n.z = dz;
    } else {
        if (fn_802C1648(shape, &p, &n) == 0) return lbl_80407090;
    }
    fn_802C217C(shape, &p, &n, &a, &b);
    fn_800DD944(s, &p, &n, a - b);
    return lbl_80407098;
}
