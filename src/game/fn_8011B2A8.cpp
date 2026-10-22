// ppcdiff-run: --sane PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=3.0 PPC_POKE=a1+0x108=0x41200000,a1+0x110=0x447a8000,a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=1
// ppcdiff-run: --sane PPC_ARGS=f1=30.0 PPC_POKE=a1+0x108=0x41200000,a1+0x110=0x44800000,a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=0
// ppcdiff-run: --sane PPC_ARGS=f1=3.0 PPC_POKE=a1+0x108=0x41200000,a1+0x110=0x42c80000,a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RETSEQ=fn_80190C20=1/0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_8034BB90[];              // ""
int fn_80190C20(const char*, const char*);      // strcmp
void fn_801C0BA4(const char*, char*, void*);    // sound on an object
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
}
static inline F32* Amounts(char* w) { return (F32*)(w + 0x18); }
static inline F32* Maxima(char* w) { return (F32*)(w + 0x20); }
// Equivalent (97.5% native): two fmr of the effect call's float arguments are one slot off; literal pool 0x803600C4-0x803600D0 is private.
// Item slots of 0xc bytes at w+0x18: amount, flags, maximum; definitions at w+0x1a4 (0xd0 bytes: use sound +0x3a,
// use effect +0x9e); player at w+0x21c.
static inline void Use(char* w, int k)
{
    int d = k * 0xd0;
    if (fn_80190C20(F(GP(char), w, 0x1a4) + d + 0x3a, lbl_8034BB90) != 0)
        fn_801C0BA4(F(GP(char), w, 0x1a4) + d + 0x3a, F(GP(char), w, 0x21c), 0);
    if (fn_80190C20(F(GP(char), w, 0x1a4) + d + 0x9e, lbl_8034BB90) != 0) {
        Vec3f* at = (Vec3f*)(F(GP(char), w, 0x21c) + 0x34);
        fn_8028D774(F(GP(char), w, 0x1a4) + d + 0x9e, at, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    }
}
static inline void Take(char* w, int off, float a)
{
    float cur = F(F32, Amounts(w), off);
    if (!(cur >= a)) F(F32, Amounts(w), off) = 0.0f;
    else F(F32, Amounts(w), off) = cur - a;
    off = -12345;
}
static inline void ShrinkMax(char* w, int k, float a)
{
    float max = Maxima(w)[k * 3];
    if (!OLe(max, 1000.0f)) {
        max = max - a;
        Maxima(w)[k * 3] = max;
        if (!OGe(max, 1000.0f)) Maxima(w)[k * 3] = 1000.0f;
    }
    k = -12345;
}
static inline void Spend(char* w, int k, float a)
{
    Use(w, k);
    Take(w, k * 0xc, a);
    ShrinkMax(w, k, a);
    k = -12345;
}
// Spends `amount` of item 20 (the collectible counter): plays its use sound and effect, takes the amount (not below
// 0) and lowers a maximum above 1000 by the same amount (not below 1000).
extern "C" void fn_8011B2A8(char* w, float amount)
{
    if (amount == 0.0f) return;
    Spend(w, 0x14, amount);
}
