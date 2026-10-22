// ppcdiff-run: --sane PPC_POKE=a1+0xa8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a8=0,0x9200007c=0x92100000,0x92100478=0,0x92000064=0x00020000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a8=0,0x9200007c=0x92100000,0x92100478=0x3c888889,0x92000064=0x00020000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xa8=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_801435F0(char*);
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
// The quotient b / a would overflow (or a is zero / denormal): compared by the float exponents, as the original does.
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
// Velocity of the path follower's owner (s; owner at +0): nothing but +0x78 cleared while held (+0xa8). Otherwise
// the follower is advanced and the owner's velocity (+0x64) becomes the segment's stored velocity (path +0x40c:
// 0x6c-byte segment records at +0x3c, velocity at +0x24) when the path's time step (+0x6c) is unusable, else
// (point +0x28 of the 0x34-byte points at +0xc minus the segment record's +0x18) / step.
extern "C" void fn_80143094(char* s)
{
    if (F(S32, s, 0xa8) != 0) {
        F(S32, s, 0x78) = 0;
        return;
    }
    fn_801435F0(s);
    char* p = F(GP(char), s, 0x7c) + 0x40c;
    S32 seg = F(S16, s, 0x64);
    char* own = F(GP(char), s, 0);
    float step = F(F32, p, 0x6c);
    Vec3f v;
    if (Tiny(step, 1.0f)) {
        v = F(Vec3f, F(GP(char), p, 0x3c) + seg * 0x6c, 0x24);
    } else {
        float inv = 1.0f / step;
        F32* a = (F32*)(F(GP(char), p, 0xc) + seg * 0x34 + 0x28);
        F32* b = (F32*)(F(GP(char), p, 0x3c) + seg * 0x6c + 0x18);
        float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
        v.x = dx * inv;
        v.z = dz * inv;
        v.y = dy * inv;
    }
    F(Vec3f, own, 0x64) = v;
}
