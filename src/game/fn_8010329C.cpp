// ppcdiff-run: --sane PPC_POKE=a1+0x18=7,a1+0x1c=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_POKE=a1+0x18=2,a1+0x1c=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_POKE=a1+0x18=2,a1+0x1c=3 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_POKE=a1+0x18=2,a1+0x1c=0xa PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_POKE=a1+0x18=4,a1+0x1c=0xa PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_POKE=a1+0x18=7,a1+0x1c=0xa PPC_RET=fn_80214620=0
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=2 PPC_POKE=a1+0x18=2,a1+0x1c=0xa PPC_RET=fn_80214620=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera mode object by id
void fn_80215158(void*, float);         // set blend time
}
// Leaves a camera override (o: player +0x10, the override's mode +0x18, the mode to return to +0x1c): blend time
// 1 s, blending enabled unless the override was mode 7, switch back (restarting the blend from the current view
// when blending). Returning to mode 0xa from anything but modes 4 / 7 also restores that mode's saved offset
// (+0x2c -> mode +0x30) and look-at point (+0x20 -> mode +0x3c, +0x70, +0x7c).
extern "C" void fn_8010329C(char* o)
{
    char* cam = F(GP(char), F(GP(char), o, 0x10), 0x5bc4);
    fn_80215158(cam, 1.0f);
    F(S32, cam, 0x84) = F(S32, o, 0x18) == 7 ? 0 : 1;
    if (fn_80214620(cam + 0x70, F(S32, o, 0x1c)) != 0) {
        F(F32, cam, 0x8c) = 0.0f;
        if (F(S32, cam, 0x84) != 0) {
            F(F32, cam, 0x8c) = F(F32, cam, 0x88);
            F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
            for (int i = 0; i < 9; i++) F(F32, cam, 0xa0 + i * 4) = F(F32, cam, 0x4c + i * 4);
        }
    }
    if (F(S32, o, 0x1c) == 0xa && F(S32, o, 0x18) != 4 && F(S32, o, 0x18) != 7) {
        char* m = fn_8021467C(cam + 0x70, 0xa);
        F(Vec3f, m, 0x30) = F(Vec3f, o, 0x2c);
        F(Vec3f, m, 0x3c) = F(Vec3f, o, 0x20);
        F(Vec3f, m, 0x7c) = F(Vec3f, o, 0x20);
        F(Vec3f, m, 0x70) = F(Vec3f, o, 0x20);
    }
}
