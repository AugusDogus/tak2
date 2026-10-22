// ppcdiff-run: --sane PPC_POKE=a1+0x150=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0,0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=0,0x92000190=0 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0,0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=1,0x92000190=0x92300000 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0,0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=1,0x92105bc4=0x92400000,0x92400084=0 PPC_RET=fn_80214620=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=2 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0,0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=1,0x92105bc4=0x92400000,0x92400084=1 PPC_RET=fn_80214620=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;               // HUD / game state
void fn_8005559C(char*, int, int, float);
void fn_800FC350(void*);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
int fn_80214620(void*, int);             // camera mode switch
void fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_80294BF0(void*);
}
// Ends a player ability's aiming stage (s; owner at +0), once (+0x150): unless the meter (+0x5bf8) is busy the
// owner starts move 0x5f00 and the held model (+0x154) plays 0x400; the letterbox fade ends, the aim effect
// (+0x190) is freed, the camera returns to mode 0xa (restarting its blend) and the player's view slot is reset.
extern "C" void fn_80163C28(char* s)
{
    if (F(S32, s, 0x150) != 0) return;
    F(S32, s, 0x150) = 1;
    char* own = F(GP(char), s, 0);
    if (F(S32, F(GP(char), own, 0x5bf8), 0x1b8) == 0) {
        fn_801187FC(own, 0x5f00, 0, 0, 0, 1);
        fn_8023B8C8(F(GP(char), s, 0x154), 0x400, 0, 0, 0);
    }
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
    if (F(GP(void), s, 0x190) != 0) {
        fn_80294BF0(F(GP(void), s, 0x190));
        F(GP(void), s, 0x190) = 0;
    }
    char* cam = F(GP(char), F(GP(char), s, 0), 0x5bc4);
    if (fn_80214620(cam + 0x70, 0xa) != 0) {
        F(F32, cam, 0x8c) = 0.0f;
        if (F(S32, cam, 0x84) != 0) {
            F(F32, cam, 0x8c) = F(F32, cam, 0x88);
            F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
            for (int i = 0; i < 9; i++) F(F32, cam, 0xa0 + i * 4) = F(F32, cam, 0x4c + i * 4);
        }
    }
    fn_800FC350(lbl_80404F64 + F(S32, F(GP(char), s, 0), 0x60fc) * 0x260 + 0x2d18);
}
