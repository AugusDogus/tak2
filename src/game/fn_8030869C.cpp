// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x154=0,a1+0x138=1,a1+0x130=0,a1+0x128=0
// ppcdiff-run: --sane PPC_POKE=a1+0x154=0x3f000000,a1+0x150=0,a1+0x138=0,a1+0x130=0x3f800000,a1+0x12c=0,a1+0x134=0x3a83126f,0x803D5278=0x3c888889
// ppcdiff-run: --sane PPC_POKE=a1+0x154=0x3f000000,a1+0x150=0,a1+0x138=0,a1+0x130=0xbf800000,a1+0x12c=0x3c000000,a1+0x134=0,0x803D5278=0x3c888889
// ppcdiff-run: --sane PPC_POKE=a1+0x154=0x3f000000,a1+0x150=0,a1+0x138=0,a1+0x130=0xbf800000,a1+0x12c=0x3f800000,a1+0x134=0,0x803D5278=0x3c888889
// ppcdiff-run: --sane PPC_POKE=a1+0x154=0x3f000000,a1+0x150=0,a1+0x138=0,a1+0x130=0x3f800000,a1+0x12c=0,a1+0x134=0x3f800000,0x803D5278=0x3c888889
// ppcdiff-run: --sane PPC_ARGS=f2=100.0 PPC_POKE=a1+0x158=0x40000000,a1+0x15c=0x3d000000,a1+0x130=0
// ppcdiff-run: --sane PPC_ARGS=f2=1.0 PPC_POKE=a1+0x158=0x40000000,a1+0x15c=0x3d000000,a1+0x130=0
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
float fn_8018CF54(float);                // sqrt
void fn_802E8870(char*);                 // set the idle bit (+2 bit 0)
void fn_802E8880(char*);                 // clear the idle bit
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Volume of a positional water sound (s) for a listener at height h and squared distance d2: a height falloff
// (1 - (|h - level| - +0x150) * +0x154 clamped to 0..1, kept in +0x124 in mode 1), a distance falloff beyond the
// radius +0x158 (slope +0x15c), and the fade +0x12c which moves by the rate +0x130 per second to its target +0x134
// (the idle bit is cleared while fading and set by a finished fade to 0). The result times the base volume +0x120 (and the optional master
// volume +0x128) goes to +0x8c.
extern "C" void fn_8030869C(char* s, float h, float d2)
{
    float v;
    float k = F(F32, s, 0x154);
    if (k == 0.0f) {
        v = 1.0f;
    } else {
        float t = 1.0f - (Fabs(h - F(F32, F(GP(char), s, 0x108), 4)) - F(F32, s, 0x150)) * k;
        if (!OGe(t, 0.0f)) v = 0.0f;
        else if (!OLe(t, 1.0f)) v = 1.0f;
        else v = t;
    }
    if (F(S32, s, 0x138) == 1) F(F32, s, 0x124) = v;
    float r = F(F32, s, 0x158);
    if (!OLe(d2, r * r)) v = v * (1.0f - (fn_8018CF54(d2) - F(F32, s, 0x158)) * F(F32, s, 0x15c));
    float rate = F(F32, s, 0x130);
    if (rate != 0.0f) {
        F(F32, s, 0x12c) = rate * lbl_803D5278 + F(F32, s, 0x12c);
        fn_802E8880(s);
        bool done;
        if (!OGe(F(F32, s, 0x130), 0.0f)) done = OLe(F(F32, s, 0x12c), F(F32, s, 0x134));
        else done = OGe(F(F32, s, 0x12c), F(F32, s, 0x134));
        if (done) {
            float target = F(F32, s, 0x134);
            F(F32, s, 0x12c) = target;
            F(F32, s, 0x130) = 0.0f;
            if (target == 0.0f) fn_802E8870(s);
        }
    }
    v = v * F(F32, s, 0x12c);
    float out = F(F32, s, 0x120) * v;
    F(F32, s, 0x8c) = out;
    if (F(GP(F32), s, 0x128) != 0) F(F32, s, 0x8c) = out * *F(GP(F32), s, 0x128);
}
