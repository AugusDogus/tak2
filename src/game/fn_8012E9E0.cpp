// ppcdiff-run: --sane PPC_RET=fn_8011A730=0
// ppcdiff-run: --sane PPC_RET=fn_8011A730=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=0,0x921028c0=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=0,0x921028c0=0,0x920002f0=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=0,0x921028c0=0,0x920002f0=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=0,0x921028c0=0,0x920002f0=0xffffffff
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300004=0x29,0x92102144=1,0x9210210c=0x92400000,0x92400080=0x92500000,0x92500104=1,0x8040641C=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300004=0x29,0x92102144=1,0x9210210c=0x92400000,0x92400080=0x92500000,0x92500104=1,0x8040641C=0xbf800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300004=0x29,0x92102144=1,0x9210210c=0x92400000,0x92400080=0x92500000,0x92500104=2,0x8040641C=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300004=0x29,0x92102144=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char* lbl_80404F64;
extern F32 lbl_803D527C;                 // game time
extern F32 lbl_8040641C;
int fn_8011A730(char*);
void fn_8012BB9C(char* s, S32 alt);
void fn_8012BEFC(char*);
void fn_801307F8(char* p);
void fn_80131CCC(char*);
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
float fn_80182684(char*, int);
}
// Per-frame update of a player ability block (s; owner at +0, player state block at +0xf0): runs the block's
// step, shifts the heading history (+0x300 -> +0x304 -> +0x308) and picks the powered or the plain pair of hand
// anchors depending on the meter (+0x5bf8 active and at least the owner's +0x2ec of energy). On a plain surface
// (+0x2824 set, +0x2850 clear) the request +0x31c is cleared and, while drawing (+0x28c0), the grace counter +0x2f0
// is held at 2 until +0x2ec + +0x5d0 has passed; otherwise it counts down and fn_8012BB9C(s, 0) fires when it
// drops below 0. In level 0x29 an active helper (state +0x1fb8) triggers fn_801307F8 unless lbl_8040641C is -1.
extern "C" void fn_8012E9E0(char* s)
{
    fn_80131CCC(F(GP(char), s, 0xf0));
    fn_8012BEFC(s);
    F(F32, s, 0x308) = F(F32, s, 0x304);
    F(F32, s, 0x304) = F(F32, s, 0x300);
    F(F32, s, 0x300) = F(F32, F(GP(char), s, 0), 0x36c);
    bool powered = false;
    if (fn_8011A730(F(GP(char), F(GP(char), s, 0), 0x5bf8)) != 0) {
        char* own = F(GP(char), s, 0);
        float need = F(F32, own, 0x2ec);
        if (!OLt(fn_80182684(F(GP(char), own, 0x5bf8), 0x14), need)) powered = true;
    }
    char* b = F(GP(char), s, 0xf0);
    if (powered) {
        fn_80140B64(b + 0x128, b + 0x274);
        b = F(GP(char), s, 0xf0);
        fn_80140BC0(b + 0x128, b + 0x5a4);
    } else {
        fn_80140B64(b + 0x128, b + 0x130);
        b = F(GP(char), s, 0xf0);
        fn_80140BC0(b + 0x128, b + 0x568);
    }
    b = F(GP(char), s, 0xf0);
    if (F(S32, b, 0x2824) != 0 && F(S32, b, 0x2850) == 0) {
        F(S32, s, 0x31c) = 0;
        if (F(S32, b, 0x28c0) != 0) {
            if (!OLt(F(F32, s, 0x2ec) + F(F32, b, 0x5d0), lbl_803D527C)) F(S32, s, 0x2f0) = 2;
        } else {
            S32 n = F(S32, s, 0x2f0);
            if (n >= 0) {
                n--;
                F(S32, s, 0x2f0) = n;
                if (n < 0) fn_8012BB9C(s, 0);
            }
        }
    }
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x29) {
        b = F(GP(char), s, 0xf0);
        char* q = b + 0x1fb8;
        U32 on = 0;
        if (F(S32, q, 0x18c) != 0) on = F(U32, F(GP(char), F(GP(char), q, 0x154), 0x80), 0x104) & 1;
        if (on != 0 && lbl_8040641C != -1.0f) fn_801307F8(b);
    }
}
