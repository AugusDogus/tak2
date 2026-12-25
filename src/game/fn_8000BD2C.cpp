#include "math/vec.h"
extern "C" { extern float lbl_803D5278[]; }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
// Homing step: move *cur towards *target from *start, the covered distance growing by speed*dt,
// limited by `limit` (an upper bound when speed >= 0, a lower bound when negative).
// Returns the step length used.
extern "C" float fn_8000BD2C(Vec3f* start, Vec3f* cur, Vec3f* target, float speed, float limit) {
    float step;
    {
        Vec3f d = *cur - *start;
        step = speed * lbl_803D5278[0] + d.Length();
    }
    if (speed >= 0.0f) step = Min(step, limit);
    else step = Max(step, limit);
    Vec3f d = *target - *start;
    d.Normalize();
    d *= step;
    *cur = *start + d;
    return step;
}
