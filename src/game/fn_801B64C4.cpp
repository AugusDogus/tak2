#include "port/types.h"
#include "math/vec.h"
struct Arc { S32 ok, i4, i8; Vec3f from; Vec3f vel; F32 accel, f28, time; Vec3f to; };
static inline void Zero(Vec3f* v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
extern "C" void fn_801B64C4(Arc* s, Vec3f* p, Vec3f* v, float g) {
    s->from = *p;
    Zero(&s->to);
    s->vel = *v;
    s->i8 = 0;
    s->f28 = 0.0f;
    s->accel = g;
    s->ok = 1;
    s->i4 = 0;
}
