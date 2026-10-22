// ppcdiff-run: --sane PPC_POKE=0x803D5298=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=0,0x920001c0=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=0,0x920001c0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=0,0x920001c0=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=0,0x920001c0=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern S32 lbl_803D5298;
extern char lbl_80364B5C[];              // sound name
void fn_800862D4(char*, int);
void* fn_80086358(void*, int);
void fn_8011E288(void*, int);
void fn_8011E644(char*);
void fn_801C0BA4(const char*, char*, void*, float, float);   // sound on an object   // x, y (f1/f2) pass through from our caller (protoscan PASS, 2026-10-07)
}
// Fires the player's (owner of s) projectile ability once (only with lbl_803D5298 set, off surfaces, +0xf0 ->
// +0x2824, and while the cooldown +0x1c0 is 0): sound, the launcher sub-object (owner +0x5bfc, its resource list
// at +0x5c4c) is loaded with item 0x36 and count 10, reset, aimed 4.25 units ahead of the owner (matrix +0x40;
// offset kept at owner +0x5fa4), its +0x3c4 cleared and started; the cooldown becomes 1 and flag 0x10000000 of
// +0x1c4 is set.
extern "C" void fn_8015CA54(char* s, float x, float y)
{
    if (lbl_803D5298 == 0) return;
    if (F(S32, F(GP(char), s, 0xf0), 0x2824) != 0) return;
    if (F(F32, s, 0x1c0) != 0.0f) return;
    fn_801C0BA4(lbl_80364B5C, F(GP(char), s, 0), 0, x, y);
    fn_800862D4(F(GP(char), s, 0) + 0x5c4c, 0x36);
    char* own = F(GP(char), s, 0);
    fn_80086358(own + 0x5c4c, 0x36);
    F(S32, own, 0x5fa0) = 10;
    fn_8011E288(F(GP(char), s, 0) + 0x5bfc, 0);
    own = F(GP(char), s, 0);
    F32* m = (F32*)(own + 0x40);
    volatile float zero = 0.0f;                  // the original transforms a stored (0, 0, 4.25)
    float vx = zero, vy = zero, vz = 4.25f;
    float rx = vz * m[6] + (vx * m[0] + vy * m[3]);
    float ry = vz * m[7] + (vx * m[1] + vy * m[4]);
    float rz = vz * m[8] + (vx * m[2] + vy * m[5]);
    F(F32, own, 0x5fa4) = rx;
    F(F32, own, 0x5fac) = rz;
    F(F32, own, 0x5fa8) = ry;
    F(S32, F(GP(char), s, 0), 0x5fc0) = 0;
    fn_8011E644(F(GP(char), s, 0) + 0x5bfc);
    F(F32, s, 0x1c0) = 1.0f;
    F(U32, s, 0x1c4) |= 0x10000000;
}
