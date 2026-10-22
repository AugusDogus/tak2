#include "port/types.h"
extern "C" {
extern GP(char) lbl_80405788;
float fn_8025BC04(char*);
float fn_8025BB94(char*);
void fn_8025BB40(char*, float);
void fn_8025BBB4(char*, float);
void fn_8025BC0C(char*, float);
}
struct Game { char pad[0x3b4]; S32 done; F32 rate1; F32 rate0; F32 v0; F32 v1; F32 s0; F32 s1; };
// Step the two blend values by rate*dt toward their targets; stop when both arrive (owns its literal).
extern "C" void fn_80067760(Game* g, float dt)
{
    int da = 0;
    int db = 0;
    const float zero = 0.0f;
    if (g->done) {
        float a = fn_8025BB94(lbl_80405788);
        float b = fn_8025BC04(lbl_80405788);
        a = g->rate0 * dt + a;
        b = g->rate1 * dt + b;
        if (!(g->rate0 > zero) && !(g->rate1 > zero)) {
            if (!(a > g->s0)) {
                g->rate0 = 0.0f;
                a = g->s0;
                da = 1;
            }
            if (!(b > g->s1)) {
                b = g->s1;
                g->rate1 = 0.0f;
                db = 1;
            }
        } else {
            if (!(a < g->s0)) {
                a = g->s0;
                da = 1;
                g->rate0 = 0.0f;
            }
            if (!(b < g->s1)) {
                b = g->s1;
                db = 1;
                g->rate1 = 0.0f;
            }
        }
        fn_8025BB40(lbl_80405788, a);
        fn_8025BBB4(lbl_80405788, b);
        fn_8025BC0C(lbl_80405788, a);
        if (db && da) g->done = 0;
    }
}
