// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
extern "C" { float fn_8018D25C(float); }
struct Hit { Vec2f pos; F32 time; };
struct Water { char pad[0xf0]; Hit hits[3]; F32 rise, hold, fall; F32 speed, width, lead, amp, end, phase; char pad138[0x154 - 0x138]; F32 time; };
static inline float Dist(const Vec2f& p, float x, float y) { float dx = x - p.x, dy = y - p.y; return fn_8018CF54(dx * dx + dy * dy); }
extern "C" float fn_802FFA9C(Water* o, float unused, float x, float y)
{
    float sum = 0.0f;
    float top = o->rise + o->hold;
    float old = o->time - (top + o->fall);
    for (int i = 0; i < 3; i++) {
        if (o->hits[i].time < old) continue;
        float t = o->time - o->hits[i].time;
        float k;
        if (t < o->rise) k = t / o->rise;
        else if (t < top) k = 1.0f;
        else k = 1.0f - (t - top) / o->fall;
        float d = Dist(o->hits[i].pos, x, y);
        d = (d - o->speed * t + o->lead) * (1.0f / o->width);
        if (d < 0.0f || d > o->end) continue;
        float w = 1.0f - __builtin_fabsf(d * (1.0f / o->end) * 2.0f - 1.0f);
        sum += k * (fn_8018D25C(d + o->phase) * w * o->amp);
    }
    return sum;
}
