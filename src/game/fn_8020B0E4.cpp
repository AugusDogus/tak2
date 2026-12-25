// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct TypeId { S32 id, mask; };
struct Shape { char pad0[0x14]; S32 kind; };
struct Body { char pad0[0x1c]; GP(Shape) shape; };
struct Hit { char pad0[0x1c]; GP(Body) body; };
struct Thing { S32 flags; };
struct Actor { char pad0[0x34]; Vec3f pos; char pad40[0x260 - 0x40]; S32 touched; };
extern "C" {
extern TypeId lbl_803C5CFC[2];
const Vec3f& fn_8022E5A8(Shape*);
void fn_8020B2D8(Actor*, Vec3f*, Vec3f*, int, Thing*);
}
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline Thing* Cast(Thing* t) { return (t->flags & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].id ? t : 0; }
// Reports a hit by t: at the actor's position, along the normal of the shape that was hit (up when there is none).
extern "C" void fn_8020B0E4(Actor* o, Thing* t, Hit* hit)
{
    Thing* mark = Cast(t);
    Vec3f pos = o->pos;
    Vec3f dir(0.0f, 1.0f, 0.0f);
    if (hit->body && hit->body->shape->kind == 2) {
        dir = fn_8022E5A8(hit->body->shape);
        if (!Normalize(dir)) dir.Set(0.0f, 1.0f, 0.0f);
    }
    fn_8020B2D8(o, &pos, &dir, 0, mark);
    o->touched = 1;
}
