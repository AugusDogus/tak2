#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 id, mask; };
struct Prop;
struct Actor { U32 type; char p4[0x1fc - 4]; S32 kind; };
extern "C" {
extern TypeId kClass_Protagonist[];            // class id / mask (actors)
extern TypeId kClass_Simple[];            // class id / mask (players)
void fn_8009AF54(Prop* p, Actor* who);    // collected by
int fn_8009B394(Prop*, Actor*, Vec3f*, Vec3f*);   // in a3=3 a4=3   contact from above?
int fn_8009BA50(Prop*, int);             // bounce off
void fn_801E84A4(Prop*, Actor*, void*);   // base contact handling
}
static inline bool IsA(Actor* o, TypeId& t) { return (o->type & t.mask) == t.id; }
struct PropDef { char p0[8]; U32 flags; };
struct Model { U16 f0, flags; };
struct Prop {
    char p0[0x34];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Model) model;
    char p84[8];
    S32 limited, uses;   // 0x8c
    char p94[0x5dc - 0x94];
    GP(PropDef) def;
    S32 taken;           // 0x5e0
    char p5e4[0x618 - 0x5e4];
    GP(Actor) thrower;
    char p61c[0x630 - 0x61c];
    F32 timer;
    bool Spent() const
    {
        bool r = false;
        if (limited && uses <= 0) r = true;
        return r;
    }
};
// Contact of a pickup (s) with `other`: ignored while its timer +0x630 runs, for non-actors, when spent (+0x8c with
// no uses left, +0x90), hidden (model +0x80 bit 0 of +2), collected (+0x5e0) or coming from its own thrower
// (+0x618). A player (class kClass_Simple) in state 9 touching a bounceable kind (+0x5dc bit 0x40 clear) just
// bounces it; otherwise a contact from above hands the pickup over.
extern "C" void fn_8009B22C(Prop* s, Actor* other, void* ctx)
{
    if (s->timer > 0.0f) return;
    if (!IsA(other, kClass_Protagonist[0])) return;
    if (s->Spent()) return;
    if (s->model->flags & 1) return;
    if (s->taken) return;
    if (!(s->def->flags & 0x40) && other && IsA(other, kClass_Simple[0]) && other->kind == 9) {
        fn_8009BA50(s, 1);
        return;
    }
    if (s->thrower && other == s->thrower) return;
    PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
    if (fn_8009B394(s, other, &s->pos, &up) == 1) {
        fn_801E84A4(s, other, ctx);
        fn_8009AF54(s, other);
    }
}
