// ppcdiff-run: --sane PPC_ARGS=a4=0 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,a2+0=0
// ppcdiff-run: --sane PPC_ARGS=a4=0 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,a2+0=0 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ARGS=a4=0 PPC_POKE=0x803C5D1C=5,0x803C5D20=0xff,a2+0=6 PPC_RET=fn_802C1648=1
// ppcdiff-run: --sane PPC_ARGS=a4=0 PPC_POKE=0x803C5D1C=5,0x803C5D20=0xff,a2+0=6 PPC_RET=fn_802C1648=0
// ppcdiff-run: --sane PPC_ARGS=a4=1
#include "port/types.h"
#include "math/vec.h"
struct TypeId { S32 value, mask; };
struct Obj { S32 type; char p4[0x30]; Vec3f pos; char p40[0x11c - 0x40]; GP(Obj) target; };
extern "C" {
extern TypeId lbl_803C5D1C[];              // class id / mask
extern const S32 lbl_80407090;           // result: not handled
extern const S32 lbl_80407098;           // result: handled
void fn_800DD944(Obj*, Vec3f* pos, Vec3f* nrm, float depth);   // in a2=3 a3=3
int fn_802C1648(char*, Vec3f*, Vec3f*);   // out a2=3 a3=3
void fn_802C217C(void*, Vec3f*, Vec3f*, F32*, F32*);  // in a2=3 a3=3 out a4=1 a5=1
}
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
// Contact callback of an object (s) against `other` through a collision shape: skipped when `skip` is set. For
// an object of class lbl_803C5D1C the contact point is its position and the normal the unit direction from it to
// s's target (+0x11c); for anything else point and normal come from the shape (fn_802C1648). The penetration
// (difference of the two extents from fn_802C217C) is then reported to fn_800DD944.
extern "C" S32 fn_800DD73C(Obj* s, Obj* other, char* shape, int skip)
{
    if (skip) return lbl_80407090;
    PORT_TEMP0(Vec3f, p);
    PORT_TEMP0(Vec3f, n);
    if (IsType(other, lbl_803C5D1C)) {
        p = other->pos;
        n = s->target->pos - p;
        n.Normalize();
    } else {
        if (!fn_802C1648(shape, &p, &n)) return lbl_80407090;
    }
    PORT_TEMP0(F32, a);
    PORT_TEMP0(F32, b);
    fn_802C217C(shape, &p, &n, &a, &b);
    fn_800DD944(s, &p, &n, a - b);
    return lbl_80407098;
}
