// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x824=10,a1+0x898=2
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x824=9,a1+0x898=1
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=a1+0x824=4
// ppcdiff-run: --sane PPC_ARGS=a2=4 PPC_POKE=a1+0x824=3
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x824=5
// ppcdiff-run: --sane PPC_ARGS=a2=3 PPC_POKE=a1+0x824=2
// ppcdiff-run: --sane PPC_ARGS=a2=5 PPC_POKE=a1+0x824=11
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern const float lbl_8035BF4C[], lbl_8035BF50[], lbl_8035BF54[], lbl_8035BF58[];   // 1, 0, 2, 0.35
extern char lbl_8035BF08[], lbl_8035BF1C[], lbl_8035BF2C[], lbl_8035BF3C[];   // sound names
void fn_801C0BD0(char*, char*, char*, float, float);   // sound on an object
void fn_80206BE4(void* o, int id, float t, float b);
}
// Changes how the creature (s) holds its carried thing: plays the stance's (+0x824: 10, 9, 4, 3) sound, then for
// mode 0 drops it (blend 1 over 1 when held at stage 2, else over 2; stage 5), mode 2 raises it (0.35 / 2; stage
// 1), mode 4 hides it (0 / 1; stage 3). The stage is kept in +0x898.
extern "C" void fn_800B6A34(char* s, int mode)
{
    switch (F(S32, s, 0x824)) {
    case 10:
        fn_801C0BD0(lbl_8035BF08, s, 0, lbl_8035BF4C[0], lbl_8035BF50[0]);
        break;
    case 9:
        fn_801C0BD0(lbl_8035BF1C, s, 0, lbl_8035BF4C[0], lbl_8035BF50[0]);
        break;
    case 4:
        fn_801C0BD0(lbl_8035BF2C, s, 0, lbl_8035BF4C[0], lbl_8035BF50[0]);
        break;
    case 3:
        fn_801C0BD0(lbl_8035BF3C, s, 0, lbl_8035BF4C[0], lbl_8035BF50[0]);
        break;
    }
    switch (mode) {
    case 0:
        if (F(S32, s, 0x898) == 2) fn_80206BE4(s, 0, lbl_8035BF4C[0], lbl_8035BF4C[0]);
        else fn_80206BE4(s, 0, lbl_8035BF4C[0], lbl_8035BF54[0]);
        F(S32, s, 0x898) = 5;
        break;
    case 2:
        fn_80206BE4(s, 0, lbl_8035BF58[0], lbl_8035BF54[0]);
        F(S32, s, 0x898) = 1;
        break;
    case 4:
        fn_80206BE4(s, 0, lbl_8035BF50[0], lbl_8035BF4C[0]);
        F(S32, s, 0x898) = 3;
        break;
    }
}
