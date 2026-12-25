#include "port/types.h"
extern "C" {
extern GP(char) gSound;
float fn_8025BC04(char*);
float fn_8025BB94(char*);
int Audio__SetMasterSfxVolume(char*, float);
int Audio__SetMasterMusicVolume(char*, float);
int Audio__SetMasterDialogVolume(char*, float);
}
struct Game { char pad[0x3b4]; S32 done; F32 rate1; F32 rate0; F32 v0; F32 v1; F32 s0; F32 s1; };
// Step the two blend values by rate*dt toward their targets; stop when both arrive (owns its literal).
extern "C" void fn_80067760(Game* g, float dt)
{
    int da = 0;
    int db = 0;
    const float zero = 0.0f;
    if (g->done) {
        float a = fn_8025BB94(gSound);
        float b = fn_8025BC04(gSound);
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
        Audio__SetMasterSfxVolume(gSound, a);
        Audio__SetMasterMusicVolume(gSound, b);
        Audio__SetMasterDialogVolume(gSound, a);
        if (db && da) g->done = 0;
    }
}
