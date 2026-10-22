#include "port/types.h"
struct Grow { char pad[0xa4]; F32 size; F32 rate; S32 pad_ac; F32 delay; char padb4[0xd0 - 0xb4]; U32 flags; };
// Advance the growth: wait out the delay, then grow by rate*dt; 0 when finished or disabled (owns its literal).
extern "C" int fn_80082848(Grow* o, float dt)
{
    if (o->rate != 0.0f) {
        float v = o->delay;
        if (v != 0.0f) {
            if (!(v <= 0.0f)) {
                float n = v - dt;
                o->delay = n;
                if (!(n >= 0.0f)) o->delay = 0.0f;
            } else if (!(v >= 0.0f)) {
                float n = v + dt;
                o->delay = n;
                if (!(n <= 0.0f)) o->delay = 0.0f;
            }
            if (o->delay != 0.0f) goto done;
        }
        if (!(o->flags & 1)) return 0;
        o->size = o->rate * dt + o->size;
        if (o->size <= 0.0f) return 0;
    }
done:
    return 1;
}
