// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=1,fn_801152A8=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=1 PPC_RETF=fn_80182684=1000.0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=1 PPC_RETF=fn_80182684=-1000.0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000,0x92000328=0xc61c4000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80119790=1
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x5c12
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x6a00
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x3e01
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x3e02
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x3e04
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x4200
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x4400
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x3e03
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=1,fn_801152A8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=1 PPC_RETF=fn_80182684=-1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000,0x92000328=0xc61c4000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0,0x92000328=0x461c4000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=1,fn_801152A8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0x92200000,0x92200000=0,0x922001fc=0x30 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200 PPC_RANDDATA=0
// ppcdiff-run: --sane PPC_RET=fn_80119790=0,fn_802ABEEC=0x200
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_80360EA4[];              // input name
extern const float lbl_80360EB0[], lbl_80360EB4[], lbl_80360EB8[];   // 0.55, 0, 0.5
extern float lbl_803D527C[];             // game time
extern S32 lbl_803C5E8C[];               // class id / mask
int fn_8010F17C(char*);
void fn_801150F4(char*, const char*, int, int);
int fn_801152A8(char*);
void fn_80115318(void*, int);            // set stance
void fn_801187FC(char*, int, int, int, int, int);
void fn_80119780(void*, int);
int fn_80119790(char*, int);
int fn_8011A730(char*);
void fn_8011B0F8(char*, float, int);
void fn_8012D804(char*, int);
float fn_80182684(char*, int);
int fn_802ABEEC(char*, int);
}
// Stance update of a player component (s; *s = player) from the two current animation ids: a pending request
// (fn_80119790) is just acknowledged; nothing happens during the listed animations or while carrying an object of
// class lbl_803C5E8C in state 0x30. If the component is inactive, or upper animation 0x100 plays in a stance, the
// stance is cleared. Otherwise the input is polled: a charge +0x6754 above 0.55 in a stance releases it (kind 7
// when the power meter allows, else 6); else, every 0.5 s (+0x328), the quick move 0x602/0x6a00 is played.
extern "C" void fn_8012DA74(char* s)
{
    int a0 = (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0);
    int a1 = (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 1);
    int st = fn_801152A8(F(GP(char), s, 0));
    if (fn_80119790(F(GP(char), s, 0), 1) != 0) {
        fn_80119780(F(GP(void), s, 0), 1);
        return;
    }
    if ((a0 & 0xff00) == 0x5c00) return;
    if (a0 == 0x6a00) return;
    if (a0 == 0x3e01 || a0 == 0x3e02) return;
    if (a0 == 0x3e04) return;
    if (a0 == 0x4200) return;
    if (a0 == 0x4400) return;
    char* pl = F(GP(char), s, 0);
    char* c = F(GP(char), pl, 0x6364);
    if (c != 0 && (F(S32, c, 0) & lbl_803C5E8C[1]) == lbl_803C5E8C[0] && F(S32, c, 0x1fc) == 0x30) return;
    if (fn_8010F17C(pl) == 0 || (a1 == 0x100 && st != 0)) {
        fn_8012D804(s, 0);
        return;
    }
    fn_801150F4(F(GP(char), s, 0), lbl_80360EA4, 0x29, 0);
    pl = F(GP(char), s, 0);
    if (!OLe(F(F32, pl, 0x6754), lbl_80360EB0[0]) && st != 0) {
        F(F32, pl, 0x6754) = lbl_80360EB4[0];
        if (fn_8011A730(F(GP(char), F(GP(char), s, 0), 0x5bf8)) != 0) {
            pl = F(GP(char), s, 0);
            float need = F(F32, pl, 0x2fc);
            if (!OLt(fn_80182684(F(GP(char), pl, 0x5bf8), 0x14), need)) {
                pl = F(GP(char), s, 0);
                fn_8011B0F8(F(GP(char), pl, 0x5bf8), F(F32, pl, 0x2fc), 0);
                fn_8012D804(s, 7);
                return;
            }
        }
        fn_8012D804(s, 6);
        return;
    }
    if (!OLe(lbl_803D527C[0], F(F32, s, 0x328))) {
        F(F32, F(GP(char), s, 0), 0x6754) = lbl_80360EB4[0];
        fn_80115318(F(GP(void), s, 0), 6);
        fn_801187FC(F(GP(char), s, 0), 0x602, 1, 1, 1, 1);
        fn_801187FC(F(GP(char), s, 0), 0x6a00, 1, 1, 0, 1);
        fn_80115318(F(GP(void), s, 0), 0);
        F(F32, s, 0x328) = lbl_803D527C[0] + lbl_80360EB8[0];
    }
}
