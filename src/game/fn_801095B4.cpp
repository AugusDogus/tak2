// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=1 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=1,0x92000000=0x92200000,0x92205bc4=0x92300000,0x92300084=0 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=1,0x92000000=0x92200000,0x92205bc4=0x92300000,0x92300084=1 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=1 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92000170=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_800FC4D8(char* p, U32 m);        // clear camera flags
void fn_800FE834(char*, int, float);
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera mode object by id
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Free-look nudge of a player component (s; *s = player) by the stick (sx, sy), unless the charge is enabled or
// +0x170 is clear: the camera goes to mode 10 (saving the view for blending), its flag 0x800000 is cleared and
// its second value set to 0.5; the look offset (+0x15c x, +0x164 z) moves by 0.1 per unit of stick along the
// player's right axis (negated sx) and forward axis (sy).
extern "C" void fn_801095B4(char* s, float sx, float sy)
{
    if (F(S32, F(GP(char), s, 0xf0), 0x2824) != 0) return;
    if (F(S32, s, 0x170) == 0) return;
    char* cm = F(GP(char), F(GP(char), s, 0), 0x5bc4);
    if (fn_80214620(cm + 0x70, 0xa) != 0) {
        F(F32, cm, 0x8c) = 0.0f;
        if (F(S32, cm, 0x84) != 0) {
            F(F32, cm, 0x8c) = F(F32, cm, 0x88);
            U32 wx = F(U32, cm, 0x40), wz = F(U32, cm, 0x48), wy = F(U32, cm, 0x44);
            F(U32, cm, 0x94) = wx;
            F(U32, cm, 0x9c) = wz;
            F(U32, cm, 0x98) = wy;
            for (int i = 0; i < 9; i++) F(F32, cm, 0xa0 + i * 4) = F(F32, cm, 0x4c + i * 4);
        }
    }
    char* c = fn_8021467C(cm + 0x70, 0xa);
    fn_800FC4D8(c, 0x800000);
    fn_800FE834(c, 0, 0.5f);
    float nx = -sx;
    F32* m = (F32*)(F(GP(char), s, 0) + 0x40);
    F(F32, s, 0x15c) = nx * Mulf(m[0], 0.1f) + F(F32, s, 0x15c);
    F(F32, s, 0x164) = nx * Mulf(m[2], 0.1f) + F(F32, s, 0x164);
    m = (F32*)(F(GP(char), s, 0) + 0x40);
    F(F32, s, 0x15c) = sy * Mulf(m[6], 0.1f) + F(F32, s, 0x15c);
    F(F32, s, 0x164) = sy * Mulf(m[8], 0.1f) + F(F32, s, 0x164);
}
