// ppcdiff-run: --sane PPC_ARGS=a4=0x3f PPC_RET=fn_802ABEEC=0x5000
// ppcdiff-run: --sane PPC_ARGS=a4=0x3f PPC_RET=fn_802ABEEC=0x5300
// ppcdiff-run: --sane PPC_ARGS=a4=0x3e
// ppcdiff-run: PPC_ARGS=a4=0x3f PPC_RET=fn_802ABEEC=0 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
extern char lbl_8036504C[];              // animation name
void fn_80167D8C(char*, char*, float, int);   // start an animation on the float
int fn_802ABEEC(char*, int);             // current animation id
}
// A product rounded on its own (the original multiplies in this order; -ffast-math would regroup the constants).
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Hit reaction of the float (s) to a hit of kind 0x3f at point p, unless animation 0x5000 plays: the offset of p
// from the float (+0xfc), turned into its frame (rows of +0xcc), times 5 * 0.03333 / frame time is added to the
// push +0x118, and the bump animation 0x5300 starts with the config's blend time (+0x34c -> +0xa8).
extern "C" void fn_80166E84(char* s, void* unused, Vec3f* p, int kind)
{
    if (kind != 0x3f) return;
    if (fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0) == 0x5000) return;
    F32* m = (F32*)(s + 0xcc);
    float inv = 1.0f / lbl_803D5278;
    float dx = p->x - m[12], dy = p->y - m[13], dz = p->z - m[14];
    float lx = dz * m[2] + (dx * m[0] + dy * m[1]);
    float ly = dz * m[6] + (dx * m[4] + dy * m[5]);
    float lz = dz * m[10] + (dx * m[8] + dy * m[9]);
    lx = Mulf(Mulf(Mulf(lx, 5.0f), 0.03333f), inv);
    ly = Mulf(Mulf(Mulf(ly, 5.0f), 0.03333f), inv);
    lz = Mulf(Mulf(Mulf(lz, 5.0f), 0.03333f), inv);
    F(F32, s, 0x118) += lx;
    F(F32, s, 0x11c) += ly;
    F(F32, s, 0x120) += lz;
    fn_80167D8C(s, lbl_8036504C, F(F32, F(GP(char), s, 0x34c), 0xa8), 0x5300);
}
