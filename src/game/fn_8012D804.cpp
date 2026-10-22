// ppcdiff-run: PPC_ARGS=a2=0 PPC_RET=fn_8011515C=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_RET=fn_8011515C=0x92400000
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=1,fn_801152A8=0
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=1,fn_801152A8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=1,fn_801152A8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=0x92100000,0x92100210=2 PPC_RET=fn_8010F17C=1,fn_801152A8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=0x92100000,0x92100210=0 PPC_RET=fn_8010F17C=1,fn_801152A8=2
// ppcdiff-run: PPC_ARGS=a2=6 PPC_POKE=a1+0=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=1,fn_801152A8=3
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=1,fn_801152A8=3
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=1,fn_801152A8=4
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=1,fn_801152A8=-1
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0=0x92100000,0x92100210=1 PPC_RET=fn_8010F17C=0
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0=0x92100000,0x92100210=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80360E80[];              // input name
extern const float lbl_80360E9C[], lbl_80360EA0[];   // 0, 1
int fn_8010F17C(char*);
void fn_801150F4(char*, const char*, int, int);
void* fn_8011515C(void*, const char*, int);
int fn_801152A8(char*);
void fn_80115318(void*, int);            // set stance
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_8011B814(void*, int, int);
void fn_8011B9B8(void*, int, int, float);
void fn_80287308(void* p);
}
#define Reset(s) \
    fn_8011B9B8(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0, lbl_80360EA0[0]); \
    fn_8011B814(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0)
// Change the stance of a player component (s; *s = player). 0 clears it: stance 0, the pending input prompt is
// released and +0x6754 zeroed. Otherwise (player state +0x210 <= 2 and the component active) it depends on the
// current stance: from 0, kinds 3/2/other enter stance 3/2/1 with moves 0x602/0x600/0x601 followed by
// 0x5b00/0x5501/0x5500; from 1 -> stance 5; from 2 -> stance 4; from 3, kind 6 plays 0x5c00 into stance 6, else
// 0x5c01 into stance 7.
extern "C" void fn_8012D804(char* s, int kind)
{
    if (kind == 0) {
        fn_80115318(F(GP(void), s, 0), 0);
        void* h = fn_8011515C(F(GP(void), s, 0), lbl_80360E80, 0);
        if (h != 0) {
            fn_80287308(h);
            fn_801150F4(F(GP(char), s, 0), lbl_80360E80, 0, 0);
        }
        F(F32, F(GP(char), s, 0), 0x6754) = lbl_80360E9C[0];
        return;
    }
    if (F(S32, F(GP(char), s, 0), 0x210) > 2) return;
    if (fn_8010F17C(F(GP(char), s, 0)) == 0) return;
    switch (fn_801152A8(F(GP(char), s, 0))) {
    case 0:
        Reset(s);
        if (kind == 3) {
            fn_80115318(F(GP(void), s, 0), 3);
            fn_801187FC(F(GP(char), s, 0), 0x602, 0, 1, 1, 1);
            fn_801187FC(F(GP(char), s, 0), 0x5b00, 0, 1, 0, 1);
        } else if (kind == 2) {
            fn_80115318(F(GP(void), s, 0), 2);
            fn_801187FC(F(GP(char), s, 0), 0x600, 0, 1, 1, 1);
            fn_801187FC(F(GP(char), s, 0), 0x5501, 0, 1, 0, 1);
        } else {
            fn_80115318(F(GP(void), s, 0), 1);
            fn_801187FC(F(GP(char), s, 0), 0x601, 0, 1, 1, 1);
            fn_801187FC(F(GP(char), s, 0), 0x5500, 0, 1, 0, 1);
        }
        break;
    case 1:
        fn_80115318(F(GP(void), s, 0), 5);
        break;
    case 2:
        fn_80115318(F(GP(void), s, 0), 4);
        break;
    case 3:
        Reset(s);
        if (kind == 6) {
            fn_801187FC(F(GP(char), s, 0), 0x5c00, 0, 1, 0, 1);
            fn_80115318(F(GP(void), s, 0), 6);
        } else {
            fn_801187FC(F(GP(char), s, 0), 0x5c01, 0, 1, 0, 1);
            fn_80115318(F(GP(void), s, 0), 7);
        }
        break;
    }
}
