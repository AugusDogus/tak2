#include "port/types.h"
extern "C" {
extern F32 lbl_803D5278[];               // frame time
float sqrtf(float);                // sqrt
}
struct Sound;
extern "C" {
void fn_802E8870(Sound*);                // set the idle bit
void fn_802E8880(Sound*);                // clear the idle bit
}
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
struct Water { S32 f0; F32 level; };
struct Sound {
    char p0[0x8c];
    F32 out;                 // +0x8c
    char p90[0x108 - 0x90];
    GP(Water) water;         // +0x108
    char p10c[0x120 - 0x10c];
    F32 base, height;        // +0x120
    GP(F32) master;          // +0x128
    F32 fade, rate, target;  // +0x12c
    S32 mode;                // +0x138
    char p13c[0x150 - 0x13c];
    F32 band, slope;         // +0x150
    F32 radius, falloff;     // +0x158
    bool Done() { return rate < 0.0f ? fade <= target : fade >= target; }
};
// Volume of a positional water sound for a listener at height h and squared distance d2: a height falloff (kept in
// mode 1), a distance falloff beyond the radius, and a fade that moves with its rate to its target (the idle bit is
// cleared while fading and set by a finished fade to 0), times the base volume and the optional master volume.
extern "C" int fn_8030869C(Sound* s, float h, float d2)
{
    float v;
    if (s->slope == 0.0f) v = 1.0f;
    else v = Clamp(1.0f - (__builtin_fabsf(h - s->water->level) - s->band) * s->slope, 0.0f, 1.0f);
    if (s->mode == 1) s->height = v;
    if (d2 > s->radius * s->radius) v *= 1.0f - (sqrtf(d2) - s->radius) * s->falloff;
    if (s->rate != 0.0f) {
        s->fade += s->rate * lbl_803D5278[0];
        fn_802E8880(s);
        if (s->Done()) {
            s->rate = 0.0f;
            s->fade = s->target;
            if (s->fade == 0.0f) fn_802E8870(s);
        }
    }
    v *= s->fade;
    s->out = s->base * v;
    if (s->master) s->out *= *s->master;
}
