// ppcdiff-run: --sane PPC_POKE=a1+0x870=0 PPC_RET=fn_802ABAD4=0
// ppcdiff-run: --sane PPC_POKE=a1+0x870=0 PPC_RET=fn_802ABAD4=2
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1
// ppcdiff-run: --sane PPC_POKE=a1+0x870=0 PPC_RET=fn_802ABAD4=0 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1 PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8035D488[];              // property name
void fn_8020F088(void*, F32*, F32*, F32*, F32*, F32*, F32*, F32*, F32*);  // out a2=6 a3=3 a4=1 a5=1 a6=1 a7=1 a8=1 a9=1
int fn_802ABAD4(char*, int, char*);      // model int property
}
// World position of a creature's grab point (out). The local point (+0x7fc) is set up once (+0x870): from the
// model's bounds (fn_8020F088, box into +0x808) shifted by (0, -0.25, 0.85), or by (0, -0.35, 0.9) when the
// model's size property (+0x88c) is non-zero. It is then taken through the creature's matrix (+0x40) and position.
extern "C" void fn_800DEC10(char* s, Vec3f* out)
{
    if (F(S32, s, 0x870) == 0) {
        PORT_TEMP0(F32, a); PORT_TEMP0(F32, b); PORT_TEMP0(F32, c); PORT_TEMP0(F32, d); PORT_TEMP0(F32, e);
        PORT_TEMP0(F32, f);
        fn_8020F088(F(GP(void), F(GP(char), F(GP(char), s, 0x574), 0), 0xd8), (F32*)(s + 0x808), (F32*)(s + 0x7fc),
                    &a, &b, &c, &d, &e, &f);
        S32 v = fn_802ABAD4(F(GP(char), s, 0x80), 3, lbl_8035D488);
        F(S32, s, 0x88c) = v;
        volatile float zero = 0.0f;
        float ox = zero, oy, oz;
        if (v == 0) { oy = -0.25f; oz = 0.85f; }
        else { oy = -0.35f; oz = 0.9f; }
        float x = F(F32, s, 0x7fc) + ox, y = F(F32, s, 0x800) + oy, z = F(F32, s, 0x804) + oz;
        F(F32, s, 0x7fc) = x;
        F(F32, s, 0x804) = z;
        F(F32, s, 0x800) = y;
        F(S32, s, 0x870) = 1;
    }
    F32* m = (F32*)(s + 0x40);
    float x = F(F32, s, 0x7fc), y = F(F32, s, 0x800), z = F(F32, s, 0x804);
    float wx = z * m[6] + (x * m[0] + y * m[3]);
    float wy = z * m[7] + (x * m[1] + y * m[4]);
    float wz = z * m[8] + (x * m[2] + y * m[5]);
    wx = wx + F(F32, s, 0x34);
    wz = wz + F(F32, s, 0x3c);
    wy = wy + F(F32, s, 0x38);
    out->z = wz;
    out->x = wx;
    out->y = wy;
}
