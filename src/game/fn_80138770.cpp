// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x924001b8=0xc PPC_RET=fn_802AFFB4=8
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x924001b8=0xc,0x92106188=0,0x9210618c=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x924001b8=3
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0x92500000 PPC_RET=fn_80083270=1
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0x92500000 PPC_RET=fn_80083270=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x9230000a=0x3000000
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x9230000a=0x2000000
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x92100210=3
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e4=0x77
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e4=0x77,0x92100210=5
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038ec=0x77,0x924001b8=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038ec=0x77,0x924001b8=1
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038ec=0x77,0x92100210=5
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x55,a1+0x2970=0,0x920038e0=0x55
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x55,a1+0x2970=0,0x920038e4=0x55
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=0,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=0,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x92106188=0,0x9210618c=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=0,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e4=0x77
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0x42c80000,0x920038e0=0x77
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_803D525C[];              // frame clock (+0x1c frame time, +0x3c running flag)
extern char lbl_8035D40C[];              // animation name
extern char* lbl_80404F64;               // game globals
int fn_80083270(char* o, Vec3f* p);
void fn_80115880(void*, float);          // change the player's health by an amount
int fn_80115E5C(char*, char*, float);    // play an animation on the player
void fn_801187FC(char*, int, int, int, int, int);   // hit reaction
void fn_80138A7C(void*);
void fn_80138B2C(char*);
void fn_8028741C(char*, int);            // effect on/off
unsigned fn_802AFFB4(char*);
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
static inline float Divf(float a, float b)
{
    volatile float r = a / b;
    return r;
}
// Hazard-surface tick of a player component (s; *s = player). While the player stands on a surface (s+0x2824) its
// surface id (s+0x282c) is tracked in s+0x296c with a countdown s+0x2970 (restarted from 0 on a change). When the
// countdown is not above 0 the surface kind decides: globals+0x38e0 burns (hit reaction or, in state 0xc, a slow
// burn; both effects on), +0x38e4 drains health and calls fn_80138A7C, +0x38ec hurts when the player's state is 0;
// any other surface parks the countdown at a huge value. On leaving a surface the burn effects are switched off, or
// fn_80138B2C for the drain surface.
extern "C" void fn_80138770(char* s)
{
    if (F(S32, lbl_803D525C, 0x3c) == 0)
        return;
    int prev = F(S32, s, 0x296c);
    if (F(S32, s, 0x2824) != 0) {
        if (F(S32, s, 0x282c) != prev) {
            F(S32, s, 0x296c) = F(S32, s, 0x282c);
            F(F32, s, 0x2970) = 0.0f;
        }
        float t = F(F32, s, 0x2970) - F(F32, lbl_803D525C, 0x1c);
        F(F32, s, 0x2970) = t;
        if (!OGt(t, 0.0f)) {
            char* g = lbl_80404F64;
            int id = F(S32, s, 0x296c);
            if (id == F(S32, g, 0x38e0)) {
                char* pl = F(GP(char), s, 0);
                if (!(F(S32, pl, 0x210) > 2)) {
                    bool safe = false;
                    if (F(GP(char), g, 0x2c) != 0) {
                        PORT_TEMP(Vec3f, p)(F(F32, pl, 0x34), F(F32, pl, 0x38), F(F32, pl, 0x3c));
                        if (fn_80083270(F(GP(char), g, 0x2c), &p) == 1)
                            safe = true;
                    }
                    if (!safe) {
                        pl = F(GP(char), s, 0);
                        char* m = F(GP(char), pl, 0x80);
                        int kind = F(S16, F(GP(char), m, 0xf0), 0xa);
                        if (kind != 0x300 && kind != 0x200) {
                            float div;
                            if (F(S32, F(GP(char), pl, 0x5bf8), 0x1b8) == 0xc) {
                                div = 20.0f;
                                if (fn_802AFFB4(m + 0x108) == 8)
                                    fn_80115E5C(F(GP(char), s, 0), lbl_8035D40C, 1.0f);
                            } else {
                                fn_801187FC(pl, 0x2300, 0, 1, 0, 1);
                                div = 1.0f;
                            }
                            fn_80115880(F(GP(char), s, 0), Mulf(Divf(-1.0f, div), F(F32, lbl_803D525C, 0x1c)));
                            char* e = F(GP(char), F(GP(char), s, 0), 0x6188);
                            if (e != 0)
                                fn_8028741C(e, 1);
                            e = F(GP(char), F(GP(char), s, 0), 0x618c);
                            if (e != 0)
                                fn_8028741C(e, 1);
                        }
                    }
                }
            } else if (id == F(S32, g, 0x38e4)) {
                char* pl = F(GP(char), s, 0);
                if (!(F(S32, pl, 0x210) > 2)) {
                    fn_80115880(pl, F(F32, lbl_803D525C, 0x1c) * -10.0f);
                    fn_80138A7C(s);
                    fn_80115E5C(F(GP(char), s, 0), lbl_8035D40C, 1.0f);
                }
            } else if (id == F(S32, g, 0x38ec)) {
                char* pl = F(GP(char), s, 0);
                if (!(F(S32, pl, 0x210) > 2) && F(S32, F(GP(char), pl, 0x5bf8), 0x1b8) == 0) {
                    fn_801187FC(pl, 0x2300, 0, 1, 0, 1);
                    fn_80115880(F(GP(char), s, 0), F(F32, lbl_803D525C, 0x1c) * -0.3333333432674408f);
                }
            } else {
                F(U32, s, 0x2970) = 0x7f7f0906;      // about 3.39e38: never fires again on this surface
            }
        }
    } else {
        F(S32, s, 0x296c) = -1;
    }
    if (F(S32, s, 0x296c) != prev) {
        char* g = lbl_80404F64;
        if (prev == F(S32, g, 0x38e0)) {
            char* e = F(GP(char), F(GP(char), s, 0), 0x6188);
            if (e != 0)
                fn_8028741C(e, 0);
            e = F(GP(char), F(GP(char), s, 0), 0x618c);
            if (e != 0)
                fn_8028741C(e, 0);
        } else if (prev == F(S32, g, 0x38e4)) {
            fn_80138B2C(s);
        }
    }
}
