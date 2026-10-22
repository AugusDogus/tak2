#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000700,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000701,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000303,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=0,0x9200280c=1,0x921001dc=0,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=0,0x9200280c=1,0x921001dc=2,0x92002838=0x3f000000 PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=-1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=1,0x92002838=0x3f000000 PPC_RET=fn_8011A730=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=0,0x9200280c=0,0x92002838=0x3f800000 PPC_RET=fn_8011A730=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100,0x92002824=0,0x9200280c=0,0x92002838=0x40000000 PPC_RET=fn_8011A730=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92100080=0x92200000,0x922000f0=0x92300000,0x92000128=0x92400000,0x92300008=0x00000100 PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
void fn_8011507C(char*, int, int);       // store the step
int fn_8011A730(char*);
void fn_8011B0F8(char*, float, int);
void fn_8013C2A4(char*, int);
float fn_80140EC8(char* a, int b);
void fn_80140F9C(char*, int, F32*, F32*);   // out a3=1 a4=1
float fn_80182684(char*, int);
float fn_8018CF54(float);                // sqrt
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
// Start a jump of a player ability block (s; *s = player) unless the player's state +0x210 is above 2: the
// vertical speed comes from the jump table (+0x128, kind +0x282c), boosted by 1.43 during animations 0x700/0x701/
// 0x303 or (second jump with flag 2 of +0x1dc) and replaced by the table's +0x24 for a plain second jump, which
// costs +0x2e4 of the power meter (a first jump costs +0x2e0). When sqrt(1 - c^2) is negligible against c = +0x2838
// (capped at 1) only the step is cleared; otherwise the speed is applied (+0x68), the step stored, and the jump state initialised.
extern "C" void fn_80138C9C(char* s)
{
    char* pl = F(GP(char), s, 0);
    if (F(S32, pl, 0x210) > 2) {
        fn_8011507C(pl, 0, 0);
        F(F32, s, 0x2804) = 0.0f;
        return;
    }
    F(F32, pl, 0x68) = F(F32, s, 0x28e8);
    F(S32, s, 0x2810) = 0;
    F(F32, s, 0x2800) = 0.0f;
    float cost = 0.0f;
    int anim = F(S16, F(GP(char), F(GP(char), F(GP(char), s, 0), 0x80), 0xf0), 0xa);
    float jv = fn_80140EC8(s + 0x128, F(S32, s, 0x282c));
    if (anim == 0x700 || anim == 0x701 || anim == 0x303) {
        jv = jv * 1.4299999475479126f;
    } else if (F(S32, s, 0x2824) == 0 && F(S32, s, 0x280c) != 0) {
        pl = F(GP(char), s, 0);
        if (!(F(U32, pl, 0x1dc) & 2)) {
            cost = F(F32, pl, 0x2e4);
            jv = F(F32, F(GP(char), s, 0x128), 0x24);
        } else {
            jv = jv * 1.4299999475479126f;
        }
    } else {
        cost = F(F32, F(GP(char), s, 0), 0x2e0);
    }
    if (fn_8011A730(F(GP(char), F(GP(char), s, 0), 0x5bf8)) != 0) {
        if (!OLt(fn_80182684(F(GP(char), F(GP(char), s, 0), 0x5bf8), 0x14), cost))
            fn_8011B0F8(F(GP(char), F(GP(char), s, 0), 0x5bf8), cost, 0);
    }
    float c = F(F32, s, 0x2838);
    if (!OLe(c, 1.0f)) c = 1.0f;
    float r = fn_8018CF54(1.0f - c * c);
    if (Tiny(c, r)) {
        fn_8011507C(F(GP(char), s, 0), 0, 0);
        return;
    }
    PORT_TEMP0(F32, a);
    PORT_TEMP0(F32, b);
    fn_80140F9C(s + 0x128, F(S32, s, 0x282c), &a, &b);
    F(F32, F(GP(char), s, 0), 0x68) = jv;
    fn_8011507C(F(GP(char), s, 0), 1, 0);
    fn_8013C2A4(s, 0);
    F(S32, s, 0x2824) = 0;
    F(F32, s, 0x2830) = 0.0f;
    F(S32, s, 0x28cc) = 1;
    F(S32, s, 0x28c8) = 1;
    F(F32, s, 0x2804) = 0.0f;
}
