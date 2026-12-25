// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=5.0 PPC_POKE=a1+0x108=0x41200000,a1+0x110=0x41000000,a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=1
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=5000.0 PPC_POKE=a1+0x108=0x41200000,a1+0x110=0x41000000,a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=0
// ppcdiff-run: --sane PPC_ARGS=a2=0,f1=5.0 PPC_POKE=a1+0x108=0x41200000,a1+0x110=0x41000000,a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=1
// ppcdiff-run: --sane PPC_ARGS=a2=0,f1=1.0 PPC_POKE=a1+0x108=0x41200000,a1+0x110=0x42c80000,a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RETSEQ=fn_80190C20=1/0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=1 PPC_POKE=a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a2=1 PPC_POKE=a1+0x1a4=0x92000000,a1+0x21c=0x92100000 PPC_RET=fn_80190C20=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8034BB90[];              // ""
int fn_80190C20(const char*, const char*);      // strcmp
int fn_801C0BA4(const char*, char*, void*);    // sound on an object
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
static inline F32* Amounts(char* w) { return (F32*)(w + 0x18); }
static inline F32* Maxima(char* w) { return (F32*)(w + 0x20); }
// Item slots of 0xc bytes at w+0x18: amount, flags, maximum; definitions at w+0x1a4 (0xd0 bytes: sound +8, effect
// +0x6c); player at w+0x21c.
static inline void Pickup(char* w, int k)
{
    int d = k * 0xd0;
    if (fn_80190C20(F(GP(char), w, 0x1a4) + d + 8, lbl_8034BB90) != 0)
        fn_801C0BA4(F(GP(char), w, 0x1a4) + d + 8, F(GP(char), w, 0x21c), 0);
    if (fn_80190C20(F(GP(char), w, 0x1a4) + d + 0x6c, lbl_8034BB90) != 0)
        fn_8028D774(F(GP(char), w, 0x1a4) + d + 0x6c, (Vec3f*)(F(GP(char), w, 0x21c) + 0x34), 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}
static inline void Add(char* w, int off, float amount, int grow, int k)
{
    float cur = F(F32, Amounts(w), off) + amount;
    F(F32, Amounts(w), off) = cur;
    float max = F(F32, Maxima(w), off);
    if (!(cur <= max)) {
        if (grow) {
            float lim = 2000.0f;
            float nmax = max + (cur - max);
            F(F32, Maxima(w), off) = nmax;
            if (!(nmax <= lim)) {
                F(F32, w + 0x18, off) = lim;
                F(F32, Maxima(w), off) = lim;
            }
        }
        if (!(Amounts(w)[k * 3] <= Maxima(w)[k * 3])) Amounts(w)[k * 3] = Maxima(w)[k * 3];
    }
    off = -12345;
}
static inline void Collect(char* w, int k, float amount, int grow)
{
    Add(w, k * 0xc, amount, grow, k);
    Pickup(w, k);
    k = -12345;
}
// The final clamp sits inside the "passed the maximum" branch and indexes with k (passed alongside the byte offset),
// which reproduces the recomputed k * 0xc there. Owns its literals (2000, 0, 1 at 0x803600B8).
// Adds `amount` of item 20 (the collectible counter): when it passes the maximum and grow is set the maximum grows
// with it up to 2000 (amount and maximum clamped there), otherwise the amount is clamped to the maximum; the item's
// pickup sound and effect play.
extern "C" void fn_8011B154(char* w, int grow, float amount)
{
    Collect(w, 0x14, amount, grow);
}
