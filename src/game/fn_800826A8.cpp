#include "port/types.h"
// Start a pulse of amplitude depending on the size (+0xa4) unless a stronger one is running (owns its literals).
struct Pulse { char pad[0xa4]; F32 size; char pada8[0xb8 - 0xa8]; F32 amp; F32 phase; F32 base; };
extern "C" void fn_800826A8(Pulse* o, float phase)
{
    float amp = 0.35f;
    if (!(o->size <= 1.0f) && !(o->size >= 3.0f)) amp = (1.0f - o->size) * 0.075f + amp;
    else amp = 0.2f;
    if (amp < o->amp) return;
    o->amp = amp;
    o->phase = phase;
    float b = 0.6f;
    o->base = b;
    if (!(o->size <= 1.0f) && !(o->size >= 3.0f)) o->base = (1.0f - o->size) * 0.1f + b;
    else o->base = 0.4f;
}
