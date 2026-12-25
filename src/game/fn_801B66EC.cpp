#include "port/types.h"
#include "math/vec.h"
struct Arc { S32 ok, i4, i8; Vec3f from; Vec3f vel; F32 accel, f28, time; Vec3f to; };
extern "C" int fn_801B6580(Arc*, Vec3f*, Vec3f*, Vec3f*, float, int);
static inline float LenXZ(const Vec3f& d) { return fn_8018CF54(d.x * d.x + d.z * d.z); }
// Ballistic solve for a fixed launch speed |*v|: finds the flight time that minimises the
// horizontal range ratio, sets v->y accordingly, then either finishes through fn_801B6580
// (pick == 0) or just clears the horizontal components.
extern "C" int fn_801B66EC(Arc* s, Vec3f* p0, Vec3f* p1, Vec3f* v, int pick, int high, float g) {
    float speed = v->Length();
    float dy = p1->y - p0->y;
    float R = LenXZ(*p0 - *p1);
    float c = g * g * R * R * R * R * 0.25f;
    float a = dy * dy + R * R;
    float b = -(speed * speed * R * R) - dy * g * R * R;
    float c4 = c * 4.0f;  // must stay separate: folding regroups the constants
    float disc = b * b - a * c4;
    if (!(disc >= 0.0f)) {
        s->ok = 0;
        return 0;
    }
    float sq = fn_8018CF54(disc);
    float x[2];
    x[0] = (-b + sq) / (2.0f * a);
    x[1] = (-b - sq) / (2.0f * a);
    float best = 1000.0f, bestx;
    for (int i = 0; i < 2; i++) {
        if (!(x[i] < 0.0f)) {
            x[i] = fn_8018CF54(x[i]);
            float t = R / x[i];
            if (!(t >= best)) {
                best = t;
                bestx = x[i];
            }
        }
    }
    if (best == 1000.0f) {
        s->ok = 0;
        return 0;
    }
    float co = bestx / speed;
    if (!(co <= 1.0f)) co = 1.0f;
    float up = speed * fn_8018CF54(1.0f - co * co);
    float down = -up;
    v->y = up;
    float y = up * best + p0->y + g * best * best * 0.5f;
    float e0 = __builtin_fabsf(y - p1->y);
    v->y = down;
    y = down * best + p0->y + g * best * best * 0.5f;
    float e1 = __builtin_fabsf(y - p1->y);
    if (!(e1 <= e0)) v->y = up;
    if (pick != 0) {
        v->x = 0.0f;
        v->z = 0.0f;
        return 1;
    }
    return fn_801B6580(s, p0, p1, v, g, high);
}
