#include "port/types.h"
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
struct Blend { char p0[0x5c]; F32 t; char p60[0xa8 - 0x60]; F32 time; };
extern "C" void fn_800AF8D8(Blend* p, float dt) { p->t += dt / p->time; p->t = Max(p->t, 0.0f); p->t = Min(p->t, 1.0f); }
