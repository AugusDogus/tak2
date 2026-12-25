#include "port/types.h"
struct Player;
struct Tuning { F32 dead, top, cruise, fc, f10, rateLo, rateHi, margin; };
struct Drive { char p0[0xac]; F32 decay; };
struct Meter {
    GP(Player) pl;
    char p4[0xec];
    GP(Drive) drive;                     // +0xf0
    char pf4[0x10];
    S32 locked;                          // +0x104
    char p108[0x84];
    GP(Tuning) tune;                     // +0x18c
    char p190[0xac];
    S32 mode;                            // +0x23c
    F32 cur, target, rate, lo, hi, f254, blend;
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
float expf(float);                // exp
float sqrtf(float);                // sqrt
float fn_801CDF4C(S32*);                 // random [0, 1)
float RandRange(S32*, float, float);   // random in a range
}
// Pick the next swing limits of a balance meter (s; tuning at +0x18c, owner data at +0xf0): cur = +0x240,
// target = +0x244. A random rate (+0x248, sqrt-distributed between the tuning's +0x14 and +0x18) gives an
// exponential band; depending on where cur lies against it (with a random tie-break in between) the mode +0x23c
// becomes 0..3 and the low/high limits +0x24c/+0x250 are set, widened by the tuning's margin +0x1c. Unless +0x104
// is set, the matching input prompt is shown (mode bit 1 -> 1, bit 0 -> 2, else 0).
extern "C" void fn_8014BCF0(Meter* s)
{
    if (s->cur > s->target) {
        s->lo = s->target - s->tune->margin;
        s->hi = s->tune->top;
        if (s->cur < s->tune->cruise) {
            float hi = (s->target - s->tune->top) * s->blend + s->tune->top;
            if (s->cur < hi) {
                float r = sqrtf(fn_801CDF4C(&lbl_80405F88));
                s->rate = (s->tune->rateHi - s->tune->rateLo) * r + s->tune->rateLo;
                float e = expf(-s->rate * s->drive->decay);
                float lim = (s->target - s->tune->cruise) * e + s->tune->cruise;
                if (s->cur <= lim || s->cur < RandRange(&lbl_80405F88, lim, hi)) {
                    s->hi = hi;
                    s->mode = 3;
                } else
                    s->mode = 1;
            } else
                s->mode = 1;
        } else
            s->mode = 1;
        s->hi += s->tune->margin;
    } else {
        s->lo = 0.0f;
        s->hi = s->target + s->tune->margin;
        float r = sqrtf(fn_801CDF4C(&lbl_80405F88));
        s->rate = (s->tune->rateHi - s->tune->rateLo) * r + s->tune->rateLo;
        if (s->cur > s->tune->cruise) {
            float e = expf(-s->rate * s->drive->decay);
            float lo = s->target * e;
            if (s->cur > lo) {
                float lim = (s->target - s->tune->cruise) * e + s->tune->cruise;
                if (s->cur >= lim || s->cur > RandRange(&lbl_80405F88, lo, lim)) {
                    s->lo = lo;
                    s->mode = 2;
                } else
                    s->mode = 0;
            } else
                s->mode = 0;
        } else
            s->mode = 0;
        s->lo -= s->tune->margin;
    }
    if (!s->locked) {
        if (s->mode & 2) CActor_SetAnimScriptVarInt(s->pl, "swimCommand", 1, 0);
        else if (s->mode & 1) CActor_SetAnimScriptVarInt(s->pl, "swimCommand", 2, 0);
        else CActor_SetAnimScriptVarInt(s->pl, "swimCommand", 0, 0);
    }
}
