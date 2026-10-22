#include "port/types.h"
extern "C" {
extern F32 lbl_80406F6C;
float fn_8018D424(float);
}
#include "math/vec.h"
struct Pulse { char pad[0x98]; Vec3f scale; char pada4[0xb8 - 0xa4]; F32 amp; F32 phase; F32 base; };
// Decay the pulse amplitude and apply the squash/stretch scale (volume kept) (owns its literals).
extern "C" void fn_8008276C(Pulse* o, float dt)
{
    float v = o->amp;
    float step = dt * 0.2f;
    if (!(v <= 0.0f)) {
        float n = v - step;
        o->amp = n;
        if (!(n >= 0.0f)) o->amp = 0.0f;
    } else if (!(v >= 0.0f)) {
        float n = v + step;
        o->amp = n;
        if (!(n <= 0.0f)) o->amp = 0.0f;
    }
    if (o->amp != 0.0f) {
        Vec3f* s = &o->scale;
        o->phase = lbl_80406F6C * dt + o->phase;
        float h = o->amp * fn_8018D424(o->phase) + o->base;
        s->z = h;
        float w = fn_8018CF54(1.0f / h);
        o->scale.x = w;
        s->y = w;
    }
}
