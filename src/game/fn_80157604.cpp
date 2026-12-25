#include "port/types.h"
struct Game { char p0[0x3a0]; GP(S32) world; };
extern "C" GP(Game) gWorld;
struct Glide {
    char p0[0x16c];
    F32 stall, slope;                    // +0x16c
    char p174[8];
    F32 base;                            // +0x17c
};
extern "C" float fn_80157604(Glide* p, F32* over, float x)
{
    float r = p->base;
    if (x < 0.0f) {
        if (gWorld->world[1] == 0x28) r += p->slope * x * 0.5f;
        else r = 0.0f;
        *over = 0.0f;
    } else if (x > 0.0f && x <= p->stall) {
        r += p->slope * x;
        *over = 0.0f;
    } else if (x > p->stall && x <= p->stall * 2.0f) {
        r += p->slope * 2.0f * p->stall + -p->slope * x;
        *over = 0.0f;
    } else if (x > p->stall * 2.0f) {
        *over = x - p->stall * 2.0f;
    }
    return r;
}
