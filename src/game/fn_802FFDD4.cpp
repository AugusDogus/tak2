#include "port/types.h"
#include "math/vec.h"
struct Wave { Vec2f pos; F32 f8, fc, life, amp; };
struct Waves {
    char p0[0x294];
    GP(Wave) arr;
    S32 p298;
    S32 n;
    F32 radiusSq;
    char p2a4[0x20];
    F32 speed;
    S32 active;
};
static inline Vec2f Sub(const Vec2f& a, const Vec2f& b)
{
    Vec2f r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
extern "C" float fn_802FFDD4(Waves* o, float a, float x, float y)
{
    if (!o->active) return 0.0f;
    Vec2f p(x, y);
    float best = 0.0f;
    int found = 0;
    for (int i = 0; i < o->n; i++) {
        if (o->arr[i].life < 0.0f) continue;
        found = 1;
        Vec2f d = Sub(o->arr[i].pos, p);
        float dd = d.x * d.x + d.y * d.y;
        if (dd >= o->radiusSq) continue;
        float k = (o->radiusSq - dd) * (1.0f / o->radiusSq);
        float t = o->arr[i].life;
        t *= o->speed + 1.0f;
        if (t > 1.0f) t = 1.0f - (t - 1.0f);   // fade in, then out
        best = Max(best, k * t * o->arr[i].amp);
    }
    o->active = found;
    return best;
}
