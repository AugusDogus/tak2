// ppcdiff-run: PPC_RET=fn_80119790=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=3 PPC_RET=fn_80119790=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1 PPC_RET=fn_80119790=0,fn_8010F17C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106364=0 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8012ED18=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106364=0x92200000,0x922001fc=0x30 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8012ED18=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106364=0,0x92106524=5 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x3e02,fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106364=0,0x92106524=5 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x3e01,fn_8011A730=1 PPC_RETF=fn_80182684=-1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106364=0,0x92106524=5 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x100,fn_8011A730=0 PPC_RETF=fn_80182684=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106364=0,0x92106524=2 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x3e01,fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106364=0,0x92106524=5 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x3e03,fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92106364=0,0x92106524=5 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8012ED18=1,fn_802ABEEC=0x100,fn_8011A730=1 PPC_RETF=fn_80182684=0 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern S32 lbl_803C5E8C[];               // class id / mask
extern char lbl_80405124[4];             // input name (small data)
extern char lbl_80360E14[], lbl_80360E28[];     // input names
int fn_8010F17C(char*);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
int fn_80119790(char*, int);
int fn_8011A730(char*);
void fn_8011B0F8(char*, float, int);
void fn_8011B814(void*, int, int);
void fn_8011B9B8(void*, int, int, float);
void fn_8012EC78(void*, int);
int fn_8012ED18(char*, char*, int);
float fn_80182684(char*, int);
int fn_802ABEEC(char*, int);
}
// Throw input of a player ability block (s; *s = player). Skipped while a request is pending, the player's state
// +0x210 is above 2, the block is inactive, or an object of class lbl_803C5E8C in state 0x30 is carried. The
// input is armed (fn_8012EC78 2) and tested; when pressed: with more than three charges and enough power (+0x318)
// the power throw flag 0x40000 of the model's +0x104 is set and the cost taken, else the flag is cleared; the
// meter channel 5 is reset, the prompts updated (kind 6 during animation 0x3e01, else 5), animations 0x3e01/0x3e02
// lead into move 0x3e00, and the input is released.
extern "C" void fn_8012CE74(char* s)
{
    int a0 = (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0);
    if (fn_80119790(F(GP(char), s, 0), 1) != 0) return;
    char* pl = F(GP(char), s, 0);
    if (F(S32, pl, 0x210) > 2) return;
    if (fn_8010F17C(pl) == 0) return;
    char* c = F(GP(char), F(GP(char), s, 0), 0x6364);
    if (c != 0 && (F(S32, c, 0) & lbl_803C5E8C[1]) == lbl_803C5E8C[0] && F(S32, c, 0x1fc) == 0x30) return;
    fn_8012EC78(s, 2);
    if (fn_8012ED18(s, lbl_80405124, 2) == 0) return;
    bool power = false;
    pl = F(GP(char), s, 0);
    if (F(S32, pl, 0x6524) > 3 && fn_8011A730(F(GP(char), pl, 0x5bf8)) != 0) {
        pl = F(GP(char), s, 0);
        float cost = F(F32, pl, 0x318);
        if (!OLt(fn_80182684(F(GP(char), pl, 0x5bf8), 0x14), cost)) power = true;
    }
    if (power) {
        char* m = F(GP(char), F(GP(char), s, 0), 0x80);
        F(U32, m, 0x104) = F(U32, m, 0x104) | 0x40000;
        pl = F(GP(char), s, 0);
        fn_8011B0F8(F(GP(char), pl, 0x5bf8), F(F32, pl, 0x318), 0);
    } else {
        char* m = F(GP(char), F(GP(char), s, 0), 0x80);
        F(U32, m, 0x104) = F(U32, m, 0x104) & ~0x40000u;
    }
    fn_8011B9B8(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0, 1.0f);
    fn_8011B814(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0);
    fn_801150F4(F(GP(char), s, 0), lbl_80360E14, 2, 0);
    if (a0 == 0x3e02) fn_801150F4(F(GP(char), s, 0), lbl_80360E28, 5, 0);
    else if (a0 == 0x3e01) fn_801150F4(F(GP(char), s, 0), lbl_80360E28, 6, 0);
    else fn_801150F4(F(GP(char), s, 0), lbl_80360E28, 5, 0);
    if (a0 == 0x3e01 || a0 == 0x3e02) fn_801187FC(F(GP(char), s, 0), 0x3e00, 1, 1, 0, 1);
    fn_8012EC78(s, 0);
}
