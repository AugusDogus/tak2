#include "port/types.h"
extern "C" {
extern GP(char) lbl_80405788;
float fn_8025BC04(char*);
float fn_8025BB94(char*);
}
struct Game { char pad[0x3b4]; S32 done; F32 rate1; F32 rate0; F32 v0; F32 v1; F32 s0; F32 s1; };
// One-time setup of the two blend rates: (v0, v1) / t, negated when starting fresh (owns its literals).
extern "C" void fn_80067674(Game* g, int fresh, float t)
{
    if (g->done == 0) {
        if (fresh) {
            g->s0 = g->s1 = 0.001f;
            g->v1 = fn_8025BC04(lbl_80405788);
            g->v0 = fn_8025BB94(lbl_80405788);
        } else {
            g->s1 = g->v1;
            g->s0 = g->v0;
        }
        if (!(t > 0.0f)) {
            g->rate0 = g->v0;
            g->rate1 = g->v1;
        } else {
            g->rate0 = g->v0 / t;
            g->rate1 = g->v1 / t;
        }
        if (fresh) {
            g->rate0 = -g->rate0;
            g->rate1 = -g->rate1;
        }
        g->done = 1;
    }
}
