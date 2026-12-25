#include "port/types.h"
#include "math/vec.h"
struct Arc { S32 ok, i4, i8; Vec3f from; Vec3f vel; F32 accel, f28, time; Vec3f to; };
// Ballistic arc from *p0 to *p1 with initial vertical speed v->y under acceleration g; fills s.
extern "C" int fn_801B6580(Arc* s, Vec3f* p0, Vec3f* p1, Vec3f* v, float g, int pick) {
    float ng = -g;
    float disc = v->y * v->y - 2.0f * ng * (p1->y - p0->y);
    float t = 0.0f;
    if (!(disc >= 0.0f)) {
        s->ok = 0;
        return 0;
    }
    float sq = fn_8018CF54(disc);
    t = (v->y + sq) / ng;
    if (pick && p1->y > p0->y) t = (v->y - sq) / ng;
    v->x = (p1->x - p0->x) / t;
    v->z = (p1->z - p0->z) / t;
    s->from = *p0;
    s->to = *p1;
    s->vel = *v;
    s->i8 = 1;
    s->f28 = 0.0f;
    s->accel = g;
    s->time = t;
    s->ok = 1;
    s->i4 = 0;
    return 1;
}
