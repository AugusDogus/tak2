#include "port/types.h"
#include "math/vec.h"
extern "C" { float fn_8018CF54(float); int fn_801B6580(void*, Vec3f*, Vec3f*, Vec3f*, int, float); }
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Ballistic solve for a fixed launch speed |*v|: finds the flight time that minimises the
// horizontal range ratio, sets v->y accordingly, then either finishes through fn_801B6580
// (pick == 0) or just clears the horizontal components.
extern "C" int fn_801B66EC(void* s, Vec3f* p0, Vec3f* p1, Vec3f* v, int pick, int e, float g) {
    Vec3f t = *v * *v;
    float speed = fn_8018CF54(t.Ref().Sum());
    Vec3f d = *p0 - *p1;
    float dy = p1->y - p0->y;
    t.x = d.x * d.x; t.y = d.y * d.y; t.z = d.z * d.z;
    float R = fn_8018CF54(d.x * d.x + d.z * d.z);
    float A = dy * dy + R * R;
    float B = -(speed * speed * R * R) - dy * g * R * R;
    float disc = B * B - A * (g * g * R * R * R * R * 0.25f * 4.0f);
    if (!(disc >= 0.0f)) { F(int, s, 0) = 0; return 0; }
    float sq = fn_8018CF54(disc);
    float x[2];
    x[0] = (-B + sq) / (A + A);
    x[1] = (-B - sq) / (A + A);
    float best = 1000.0f, bestt = 0.0f;
    for (int i = 0; i < 2; i++) {
        if (x[i] >= 0.0f) {
            float tt = fn_8018CF54(x[i]);
            x[i] = tt;
            float cand = R / tt;
            if (cand < best) { best = cand; bestt = tt; }
        }
    }
    if (best == 1000.0f) { F(int, s, 0) = 0; return 0; }
    float ratio = bestt / speed;
    if (ratio > 1.0f) ratio = 1.0f;
    float vy = speed * fn_8018CF54(1.0f - ratio * ratio);
    v->y = vy;
    float gt = g * best * best * 0.5f;
    v->y = -vy;
    float e1 = __builtin_fabsf((p0->y + vy * best + gt) - p1->y);
    float e2 = __builtin_fabsf((p0->y + -vy * best + gt) - p1->y);
    if (!(e2 <= e1)) v->y = vy;
    if (pick == 0) return fn_801B6580(s, p0, p1, v, e, g);
    v->z = 0.0f;
    v->x = 0.0f;
    return 1;
}
