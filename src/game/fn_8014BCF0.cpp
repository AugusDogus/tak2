// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0,a1+0x240=0x40a00000,a1+0x244=0x40000000,a1+0x258=0x41200000 PPC_RETF=fn_801CDFCC=100.0
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0,a1+0x240=0x40a00000,a1+0x244=0x40000000,a1+0x258=0x41200000 PPC_RETF=fn_801CDFCC=-100.0
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0,a1+0x240=0x40000000,a1+0x244=0x40a00000 PPC_RETF=fn_801CDFCC=100.0
// ppcdiff-run: --sane PPC_POKE=a1+0x104=0,a1+0x240=0x40000000,a1+0x244=0x40a00000 PPC_RETF=fn_801CDFCC=-100.0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_80405F88[4];             // RNG
extern char lbl_80360A4C[];              // input name
void fn_801150F4(char*, const char*, int, int);
float fn_8018C46C(float);                // exp
float fn_8018CF54(float);                // sqrt
float fn_801CDF4C(S32*);                 // random [0, 1)
float fn_801CDFCC(S32* seed, float lo, float hi);
}
// Pick the next swing limits of a balance meter (s; tuning at +0x18c, owner data at +0xf0): cur = +0x240,
// target = +0x244. A random rate (+0x248, sqrt-distributed between the tuning's +0x14 and +0x18) gives an
// exponential band; depending on where cur lies against it (with a random tie-break in between) the mode +0x23c
// becomes 0..3 and the low/high limits +0x24c/+0x250 are set, widened by the tuning's margin +0x1c. Unless +0x104
// is set, the matching input prompt is shown (mode bit 1 -> 1, bit 0 -> 2, else 0).
extern "C" void fn_8014BCF0(char* s)
{
    float cur = F(F32, s, 0x240), tgt = F(F32, s, 0x244);
    S32 mode;
    if (!OLe(cur, tgt)) {
        char* c = F(GP(char), s, 0x18c);
        F(F32, s, 0x24c) = tgt - F(F32, c, 0x1c);
        F(F32, s, 0x250) = F(F32, c, 0x4);
        mode = 1;
        if (!OGe(cur, F(F32, c, 0x8))) {
            float lo = F(F32, c, 0x4);
            float hi = (tgt - lo) * F(F32, s, 0x258) + lo;
            if (!OGe(cur, hi)) {
                float r = fn_8018CF54(fn_801CDF4C((S32*)lbl_80405F88));
                c = F(GP(char), s, 0x18c);
                float a = F(F32, c, 0x14);
                float v = (F(F32, c, 0x18) - a) * r + a;
                F(F32, s, 0x248) = v;
                float e = fn_8018C46C(-v * F(F32, F(GP(char), s, 0xf0), 0xac));
                float b = F(F32, F(GP(char), s, 0x18c), 0x8);
                float lim = (F(F32, s, 0x244) - b) * e + b;
                bool three = true;
                if (!OLe(F(F32, s, 0x240), lim)) {
                    float x = fn_801CDFCC((S32*)lbl_80405F88, lim, hi);
                    if (OGe(F(F32, s, 0x240), x)) three = false;
                }
                if (three) {
                    mode = 3;
                    F(F32, s, 0x250) = hi;
                }
            }
        }
        F(S32, s, 0x23c) = mode;
        F(F32, s, 0x250) = F(F32, s, 0x250) + F(F32, F(GP(char), s, 0x18c), 0x1c);
    } else {
        char* c = F(GP(char), s, 0x18c);
        F(F32, s, 0x24c) = 0.0f;
        F(F32, s, 0x250) = tgt + F(F32, c, 0x1c);
        float r = fn_8018CF54(fn_801CDF4C((S32*)lbl_80405F88));
        c = F(GP(char), s, 0x18c);
        cur = F(F32, s, 0x240);
        float a = F(F32, c, 0x14);
        float v = (F(F32, c, 0x18) - a) * r + a;
        F(F32, s, 0x248) = v;
        mode = 0;
        if (!OLe(cur, F(F32, c, 0x8))) {
            float e = fn_8018C46C(-v * F(F32, F(GP(char), s, 0xf0), 0xac));
            float t = F(F32, s, 0x244);
            cur = F(F32, s, 0x240);
            float lo = t * e;
            if (!OLe(cur, lo)) {
                float b = F(F32, F(GP(char), s, 0x18c), 0x8);
                float lim = (t - b) * e + b;
                bool two = true;
                if (!OGe(cur, lim)) {
                    float x = fn_801CDFCC((S32*)lbl_80405F88, lo, lim);
                    if (OLe(F(F32, s, 0x240), x)) two = false;
                }
                if (two) {
                    mode = 2;
                    F(F32, s, 0x24c) = lo;
                }
            }
        }
        F(S32, s, 0x23c) = mode;
        F(F32, s, 0x24c) = F(F32, s, 0x24c) - F(F32, F(GP(char), s, 0x18c), 0x1c);
    }
    if (F(S32, s, 0x104) == 0) {
        S32 m = F(S32, s, 0x23c);
        int k = 0;
        if (m & 2) k = 1;
        else if (m & 1) k = 2;
        fn_801150F4(F(GP(char), s, 0), lbl_80360A4C, k, 0);
    }
}
