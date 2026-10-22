#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
extern "C" {
extern TypeId lbl_803C5CFC[];
extern Vec3f lbl_803D6148[];
extern S32 lbl_80405774;
int fn_802C1648(char*, Vec3f*, Vec3f*);
void fn_80078728(char*, int, Vec3f*, Vec3f*, char*);
}
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Hit reaction: contact point/normal from the collision (or own position and the default),
// normal flipped when we are the collider, then react with the attacker's strength.
extern "C" void fn_80078600(char* o, S32* x, char* c)
{
    Vec3f p;
    Vec3f n;
    if (fn_802C1648(c, &p, &n) == 0) {
        p = F(Vec3f, o, 0x34);
        n = lbl_803D6148[0];
    }
    if (o == F(char*, c, 0x18)) n = Neg(n);
    if ((*x & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].val) fn_80078728(o, x[0x98 / 4], &p, &n, c);
    else fn_80078728(o, lbl_80405774, &p, &n, c);
}
