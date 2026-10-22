#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Q { VS8(a) virtual Vec3f V8(); VS2(b) virtual int V11(int a, Vec3f* v, int n); };
struct S { VS8(a) VS8(b) VS3(c) virtual void V19(int a, Vec3f* t, Vec3f* v, int r); };
extern "C" void fn_801B30B4(S* self, Q* o, int a, Vec3f* v) {
    Vec3f t = o->V8();
    Vec3f nv = Vec3f(-v->x, -v->y, -v->z);
    int r = o->V11(a, &nv, -1);
    self->V19(a, &t, v, r);
}
