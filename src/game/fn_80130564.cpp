// ppcdiff-run: --sane PPC_POKE=a1+0x5f0=4,a1+0x27dc=4
// ppcdiff-run: --sane PPC_POKE=a1+0x5f0=3,a1+0x27dc=4,a1+0x27e0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x5f0=5,a1+0x27dc=0
// ppcdiff-run: --sane PPC_POKE=a1+0x5f0=0,a1+0x27dc=2
// ppcdiff-plain: off the direction count +0x5f0 is random
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees -> radians
extern char lbl_803615E4[];              // parameter name
void fn_8011512C(char*, const char*, float, int);
void fn_8013E61C(char*);
void fn_80140C1C(char*);
void fn_8015CA20(char* p);
void fn_801609F4(char* p);
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
void* fn_801BB95C(int);                  // new[]
void fn_801BBA44(void* p);               // delete[]
}
// Re-reads the tuning of the player state block (s; owner at +0): refreshes the config (+0x128), publishes its
// +0x60 on the owner, caches the cosines of the two slope limits (+0x54, +0x58 degrees -> +0x27d4, +0x27d8),
// rebuilds the table of probe directions (+0x27e0: sin / cos pairs around the circle) when the count (+0x5f0)
// changed, refreshes three sub-states and derives +0x295c = owner gravity (+0x2d4) / +0x5f8.
extern "C" void fn_80130564(char* s)
{
    fn_80140C1C(s + 0x128);
    fn_8011512C(F(GP(char), s, 0), lbl_803615E4, F(F32, F(GP(char), s, 0x128), 0x60), 0);
    F(F32, s, 0x27d4) = fn_8018D25C(F(F32, F(GP(char), s, 0x128), 0x54) * lbl_80406F88);
    F(F32, s, 0x27d8) = fn_8018D25C(F(F32, F(GP(char), s, 0x128), 0x58) * lbl_80406F88);
    S32 n = F(S32, s, 0x5f0);
    if (F(S32, s, 0x27dc) != n) {
        void* old = F(GP(void), s, 0x27e0);
        F(S32, s, 0x27dc) = n;
        if (old != 0) fn_801BBA44(old);
        F(GP(F32), s, 0x27e0) = (F32*)fn_801BB95C(F(S32, s, 0x27dc) * 8);
        for (S32 i = 0; i < F(S32, s, 0x27dc); i++) {
            float a = (float)i * lbl_80406F6C / (float)F(S32, s, 0x27dc);
            F(GP(F32), s, 0x27e0)[i * 2] = fn_8018D424(a);
            F(GP(F32), s, 0x27e0)[i * 2 + 1] = fn_8018D25C(a);
        }
    }
    fn_8013E61C(s + 0x14d0);
    fn_801609F4(s + 0x1608);
    fn_8015CA20(s + 0x1de4);
    F(F32, s, 0x295c) = F(F32, F(GP(char), s, 0), 0x2d4) / F(F32, s, 0x5f8);
}
