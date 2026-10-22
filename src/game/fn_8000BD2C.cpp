extern "C" float lbl_80345A94[];
#define VEC_ONE lbl_80345A94[0]
#include "math/vec.h"
extern "C" { extern float lbl_803D5278[], lbl_80345A90[]; }
static inline float Max(float a, float b) { float r = b; if (a > b) r = a; return r; }
static inline float Min(float a, float b) { float r = b; if (a < b) r = a; return r; }

// Homing step: move *cur towards *target from *start, the covered distance growing by speed*dt,
// limited by `limit` (an upper bound when speed >= 0, a lower bound when negative).
// Returns the step length used.
extern "C" float fn_8000BD2C(Vec3f* start, Vec3f* cur, float speed, float limit, Vec3f* target) {
    float step;
    {
        Vec3f d = *cur - *start;
        step = speed * lbl_803D5278[0] + d.Length();
    }
    if (speed >= lbl_80345A90[0]) step = Min(step, limit);
    else step = Max(step, limit);
    Vec3f d = *target - *start;
    d.Normalize();
    d *= step;
    *cur = *start + d;
    return step;
}
