#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000 PPC_RET=fn_80119790=1
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x803D5298=0 PPC_RET=fn_80119790=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x803D5298=1,0x9200021c=0 PPC_RET=fn_80119790=0,fn_8010F17C=1
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x803D5298=1,0x9200021c=0x3f800000 PPC_RET=fn_80119790=0,fn_8010F17C=1,fn_8011515C=2
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x803D5298=1,0x9200021c=0x3f800000 PPC_RET=fn_80119790=0,fn_8010F17C=1 PPC_RETSEQ=fn_8011515C=3/2
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x803D5298=1,0x9200021c=0x3f800000 PPC_RET=fn_80119790=0,fn_8010F17C=1 PPC_RETSEQ=fn_8011515C=0/2
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x803D5298=1,0x9200021c=0x3f800000 PPC_RET=fn_80119790=0,fn_8010F17C=1 PPC_RETSEQ=fn_8011515C=5/2
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,0x803D5298=1 PPC_RET=fn_80119790=0,fn_8010F17C=1 PPC_RETSEQ=fn_8011515C=1/2
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
int fn_80119790(char*, int);                              // player flag
void fn_80119780(void*, int);                             // clear player flag
int fn_8010F17C(char*);                                   // player may use the bola
void fn_801150F4(char*, const char*, int, int);           // show / hide a prompt
int fn_8011515C(char*, const char*, int);                 // prompt state
int fn_802ABEEC(char*, int);                              // model property
void fn_801187FC(char*, int, int, int, int, int);         // set the move mode
extern S32 lbl_803D5298[];                                // bolas unlocked
extern const char lbl_8035FAA4[];                         // "bolaState"
extern const char lbl_8035FAB0[];                         // "bolaMode"
}
// Owns .rodata 0x80360E10-0x80360E14 (0): the literal is used only here.
// Bola prompt update for the player (+0): with flag 1 set it is just cleared; without bolas (or when the player may
// not use them) both prompts are hidden, likewise while the shown health (+0x21c) is 0; otherwise the model property
// 0 is touched and, when bolaMode reads 2 with bolaState in 1..3, the move modes 0x4303 and 0x402 are set.
extern "C" void fn_8012C58C(char* c)
{
    if (fn_80119790(F(GP(char), c, 0), 1)) {
        fn_80119780(F(GP(char), c, 0), 1);
        return;
    }
    if (lbl_803D5298[0] == 0 || fn_8010F17C(F(GP(char), c, 0)) == 0) {
        fn_801150F4(F(GP(char), c, 0), lbl_8035FAA4, 0, 1);
        fn_801150F4(F(GP(char), c, 0), lbl_8035FAB0, 0, 1);
        return;
    }
    char* pl = F(GP(char), c, 0);
    if (F(F32, pl, 0x21c) == 0.0f) {
        fn_801150F4(pl, lbl_8035FAA4, 0, 1);
        fn_801150F4(F(GP(char), c, 0), lbl_8035FAB0, 0, 1);
        return;
    }
    fn_802ABEEC(F(GP(char), pl, 0x80), 0);
    int state = fn_8011515C(F(GP(char), c, 0), lbl_8035FAA4, 1);
    if (fn_8011515C(F(GP(char), c, 0), lbl_8035FAB0, 1) == 2 && state != 0 && state >= 0 && state <= 3) {
        fn_801187FC(F(GP(char), c, 0), 0x4303, 1, 1, 0, 1);
        fn_801187FC(F(GP(char), c, 0), 0x402, 1, 1, 1, 1);
    }
}
