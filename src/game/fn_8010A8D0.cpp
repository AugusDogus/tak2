#include "port/types.h"
#include "math/vec.h"
struct Player { char pad[0x34]; Vec3f pos; char p40[0x24]; Vec3f vel; char p70[0x264]; F32 gravity; };
struct Target { Vec3f pos; S32 kind; F32 value; S32 next; };
struct State { GP(Player) o; char pad[0x16c]; S32 f170; };
extern "C" int fn_8010AA88(State*, Target*, float);
static inline float Inv(float t) { if (!IsZero(t, 1.0f)) return 1.0f / t; return 0.0f; }
// Launches the player on a ballistic jump to the target t: the launch speed is the value itself (kind 1) or
// sqrt(2 g h) for an apex height h (the value, raised by the target's height above the player for kind 3, and
// for kinds 4 / 5 when the target is higher). The horizontal velocity covers the distance in the flight time.
// Returns 0 when there is no solution.
extern "C" int fn_8010A8D0(State* s, Target* t)
{
    float vy;
    if (t->kind == 1) {
        vy = t->value;
    } else {
        float h = t->value;
        if (t->kind == 3 || ((t->kind == 4 || t->kind == 5) && !(t->pos.y <= s->o->pos.y)))
            h += t->pos.y - s->o->pos.y;
        if (h < 0.0f) return 0;
        vy = sqrtf(2.0f * s->o->gravity * h);
    }
    float disc = vy * vy + 2.0f * s->o->gravity * (s->o->pos.y - t->pos.y);
    if (!(disc >= 0.0f)) return 0;
    float inv = (vy + sqrtf(disc)) / s->o->gravity; if (!IsZero(inv, 1.0f)) inv = 1.0f / inv; else inv = 0.0f;
    s->o->vel.Set(inv * (t->pos.x - s->o->pos.x), vy, inv * (t->pos.z - s->o->pos.z));
    fn_8010AA88(s, t, 1000.0f);
    s->f170 = t->next;
    return 1;
}
