// ppcdiff-run: --sane PPC_POKE=a1+0x824=5
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a2+0=0x200,a2+0x824=6,0x803C5E8C=0x100,0x803C5E90=0xff00
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a2+0=0x100,a2+0x824=5,0x803C5E8C=0x100,0x803C5E90=0xff00
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a2+0=0x100,a2+0x824=6,0x803C5E8C=0x100,0x803C5E90=0xff00 PPC_RET=fn_802C1648=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a2+0=0x100,a2+0x824=6,0x803C5E8C=0x100,0x803C5E90=0xff00 PPC_RET=fn_802C1648=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92100000 PPC_POKE=0x92000824=6,a2+0=0x100,a2+0x824=6,0x803C5E8C=0x100,0x803C5E90=0xff00,0x92100018=0x92000000 PPC_RET=fn_802C1648=1
#include "port/types.h"
#include "math/vec.h"

struct ClassId { S32 id; U32 mask; };
struct Creature {
    U32 id;
    char p4[0x30];
    Vec3f pos;                  // +0x34
    char p40[0x824 - 0x40];
    S32 stance;                 // +0x824
};
struct Contact {
    char p0[0x18];
    GP(Creature) first;         // +0x18
};
extern "C" {
extern ClassId lbl_803C5E8C[];             // class id / mask
extern S32 lbl_80407084, lbl_80407094;   // contact results (ignore / handled)
int fn_801E8038(Creature* o, Creature* other, Contact* ctx);   // default contact handling
int fn_802C1648(Contact*, Vec3f*, Vec3f*);   // contact point and normal
void fn_802C217C(Contact*, Vec3f*, Vec3f*, F32*, F32*);
}
static inline int IsType(Creature* o, ClassId* t) { return (S32)(o->id & t->mask) == t->id; }
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
// Contact filter of the creature (s) against `other` for the contact ctx: two shelled creatures of the same class
// (stance 6 both) do not collide normally - they are nudged apart by 0.001 along the contact normal (flipped when
// s is the contact's first body, +0x18) and the "handled" result is returned ("ignore" when the contact has no
// point). Everything else goes to the default handler.
extern "C" int fn_800B3178(Creature* s, Creature* other, Contact* ctx)
{
    if (s->stance == 6 && IsType(other, lbl_803C5E8C) && other->stance == 6) {
        Vec3f p;
        Vec3f n;
        F32 a, b;
        if (!fn_802C1648(ctx, &p, &n)) return lbl_80407084;
        fn_802C217C(ctx, &p, &n, &a, &b);
        float k = 0.001f;
        if (s == ctx->first) Flip(n);
        s->pos += n * k;
        return lbl_80407094;
    }
    return fn_801E8038(s, other, ctx);
}
