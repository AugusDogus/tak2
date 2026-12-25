#include "port/types.h"
struct V4 { F32 x, y, z, w; const V4& Ref() const { return *this; } };
struct Key { F32 t, v, z; };
struct Curve { char p0[0x40]; S32 count; S32 f44; Key keys[1]; };
struct Player { GP(Curve) curve; S32 loop; };
extern "C" void fn_801C99B4(float t, Key* p0, Key* p1, Key* p2, Key* p3, void* out, int tangent);
// Value of the Bezier key curve at time t: clamps to the last key, or wraps once when looping.
extern "C" float fn_80215838(Player* o, float t)
{
    Key* last = &o->curve->keys[o->curve->count - 1];
    if (o->loop == 0) {
        if (t >= last->t) return last->v;
    } else if (t > last->t) {
        t -= last->t;
    }
    float r = 0.0f;
    for (int i = 3; i < o->curve->count; i += 3) {
        if (o->curve->keys[i].t >= t) {
            Key* b = &o->curve->keys[i];
            Key* a = &o->curve->keys[i - 3];
            float t0 = a->t;
            float len = b->t - t0;
            V4 v;
            for (int k = 0; k < 1; k++) {
                fn_801C99B4((t - t0) / len, &o->curve->keys[i - 3], &o->curve->keys[i - 2], &o->curve->keys[i - 1], &o->curve->keys[i], &v, 0);
                t += t - v.x;
                r = v.Ref().y;
            }
            return r;
        }
    }
    return r;
}
