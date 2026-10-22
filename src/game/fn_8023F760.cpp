#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct T {
    char pad[0x34];
    VS6(a)
    virtual void Go();
};
struct O {
    GP(T) t;
    char pad[0x14 - 4];
    F32 f14, f18;
    Vec3f v1c;
    char pad2[0x28 - 0x28];
    Vec3f v28;
};
extern "C" void fn_8023F760(O* o) {
    Vec3f c;
    Vec3f* v = &o->v1c;
    Vec3f t(v->x - o->f14 * o->f18, v->y - o->f14 * o->f18, v->z - o->f14 * o->f18);
    *v = t;
    c = *v;
    Vec3f* w = &o->v28;
    Vec3f t2(w->x + o->f14 * o->f18, w->y + o->f14 * o->f18, w->z + o->f14 * o->f18);
    *w = t2;
    c = *w;
    if (o->t) o->t->Go();
}
