// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=1,fn_8012ED18=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106524=7,0x92100314=0x3f800000 PPC_RET=fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x3e02,fn_8011A730=1 PPC_RETF=fn_80182684=2.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106524=7,0x92100314=0x3f800000 PPC_RET=fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x3e01,fn_8011A730=1 PPC_RETF=fn_80182684=0.5
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106524=7 PPC_RET=fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x100,fn_8011A730=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106524=6 PPC_RET=fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x3e01,fn_8011A730=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106524=7 PPC_RET=fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x3e03,fn_8011A730=1 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_8040512C[4];             // input name (small data)
extern char lbl_80360E14[], lbl_80360E28[];     // input names
int fn_8010F17C(char*);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
int fn_8011A730(char*);
void fn_8011B0F8(char*, float, int);
void fn_8011B814(void*, int, int);
void fn_8011B9B8(void*, int, int, float);
void fn_8012EC78(void*, int);
int fn_8012ED18(char*, char*, int);
float fn_80182684(char*, int);
int fn_802ABEEC(char*, int);
}
// Heavy-attack input of a player ability block (s; *s = player), sibling of fn_8012CE74. Skipped while the
// player's state +0x210 is above 2 or the block is inactive. The input is armed (fn_8012EC78 3) and tested; when
// pressed: with more than six charges and enough power (+0x314) the power flag 0x40000 of the model's +0x104 is
// set and the cost taken, else the flag is cleared; the meter channel 5 is reset, the prompts updated (kind 0xa
// during animation 0x3e02, else 8), animations 0x3e01/0x3e02 lead into move 0x3e00, and the input is released.
extern "C" void fn_8012D098(char* s)
{
    int a0 = (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0);
    char* pl = F(GP(char), s, 0);
    if (F(S32, pl, 0x210) > 2) return;
    if (fn_8010F17C(pl) == 0) return;
    fn_8012EC78(s, 3);
    if (fn_8012ED18(s, lbl_8040512C, 2) == 0) return;
    bool power = false;
    pl = F(GP(char), s, 0);
    if (F(S32, pl, 0x6524) > 6 && fn_8011A730(F(GP(char), pl, 0x5bf8)) != 0) {
        pl = F(GP(char), s, 0);
        float cost = F(F32, pl, 0x314);
        if (!OLt(fn_80182684(F(GP(char), pl, 0x5bf8), 0x14), cost)) power = true;
    }
    if (power) {
        char* m = F(GP(char), F(GP(char), s, 0), 0x80);
        F(U32, m, 0x104) = F(U32, m, 0x104) | 0x40000;
        pl = F(GP(char), s, 0);
        fn_8011B0F8(F(GP(char), pl, 0x5bf8), F(F32, pl, 0x314), 0);
    } else {
        char* m = F(GP(char), F(GP(char), s, 0), 0x80);
        F(U32, m, 0x104) = F(U32, m, 0x104) & ~0x40000u;
    }
    fn_8011B9B8(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0, 1.0f);
    fn_8011B814(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0);
    fn_801150F4(F(GP(char), s, 0), lbl_80360E14, 2, 0);
    if (a0 == 0x3e01) fn_801150F4(F(GP(char), s, 0), lbl_80360E28, 8, 0);
    else if (a0 == 0x3e02) fn_801150F4(F(GP(char), s, 0), lbl_80360E28, 0xa, 0);
    else fn_801150F4(F(GP(char), s, 0), lbl_80360E28, 8, 0);
    if (a0 == 0x3e01 || a0 == 0x3e02) fn_801187FC(F(GP(char), s, 0), 0x3e00, 1, 1, 0, 1);
    fn_8012EC78(s, 0);
}
