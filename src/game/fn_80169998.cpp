// ppcdiff-run: --sane PPC_POKE=a1+0x17c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200017c=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92200004=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200017c=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92200004=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200017c=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92200004=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
extern char lbl_803655C4[];              // prompt name
extern char lbl_803655D0[];              // animation name
void fn_801150F4(char*, const char*, int, int);
void fn_80167D8C(char*, char*, float, int);   // start an animation on the float
}
// A product rounded on its own (the original multiplies in this order; -ffast-math would regroup the constants).
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Releases a charged jump of the float (s; owner at +0, float at +0xf0): with a charge pending (+0x17c) and the
// config (+0x34c) allowing it (+4 clear), the float is marked (+0xc8) and pushed up by
// charge (+0x180) * config +0x58 / config +0x30, scaled by 0.03333 / frame time; the prompt is set, animation
// 0x4a00 started and the charge cleared.
extern "C" void fn_80169998(char* s)
{
    if (F(S32, s, 0x17c) == 0) return;
    char* b = F(GP(char), s, 0xf0);
    char* cfg = F(GP(char), b, 0x34c);
    if (F(S32, cfg, 4) != 0) return;
    float k = F(F32, s, 0x180) * F(F32, cfg, 0x58) / F(F32, cfg, 0x30);
    F(S32, b, 0xc8) = 1;
    float inv = 1.0f / lbl_803D5278;
    volatile float zero = 0.0f;                  // the original scales a stored (0, k, 0)
    float vx = Mulf(Mulf(zero, 0.03333f), inv);
    float vy = Mulf(Mulf(k, 0.03333f), inv);
    b = F(GP(char), s, 0xf0);
    float nx = F(F32, b, 0x118) + vx, ny = F(F32, b, 0x11c) + vy;
    F(F32, b, 0x118) = nx;
    F(volatile F32, b, 0x120) = F(F32, b, 0x120);
    F(F32, b, 0x11c) = ny;
    fn_801150F4(F(GP(char), s, 0), lbl_803655C4, 1, 0);
    fn_80167D8C(F(GP(char), s, 0xf0), lbl_803655D0, 0.0f, 0x4a00);
    F(S32, s, 0x17c) = 0;
    F(F32, s, 0x180) = 0.0f;
}
