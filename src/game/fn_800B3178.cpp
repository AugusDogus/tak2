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
extern ClassId kClass_Enemy[];             // class id / mask
extern S32 lbl_80407084, lbl_80407094;   // contact results (ignore / handled)
int fn_801E8038(Creature* o, Creature* other, Contact* ctx);   // default contact handling
int Contact__GetPlane(Contact*, Vec3f*, Vec3f*);   // contact point and normal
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
    if (s->stance == 6 && IsType(other, kClass_Enemy) && other->stance == 6) {
        Vec3f p;
        Vec3f n;
        F32 a, b;
        if (!Contact__GetPlane(ctx, &p, &n)) return lbl_80407084;
        fn_802C217C(ctx, &p, &n, &a, &b);
        float k = 0.001f;
        if (s == ctx->first) Flip(n);
        s->pos += n * k;
        return lbl_80407094;
    }
    return fn_801E8038(s, other, ctx);
}
