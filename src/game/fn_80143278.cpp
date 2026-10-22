// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x00010000,0x9200007c=0x92100000,0x92100414=4,0x92100418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.0 PPC_POKE=0x920000a0=0x00010000,0x920000a4=0x41200000,0x9200007c=0x92100000,0x92100414=6,0x92100418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.0 PPC_POKE=0x920000a0=0x00010000,0x920000a4=0x40000000,0x9200007c=0x92100000,0x92100414=9,0x92100418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.0 PPC_POKE=0x920000a0=0x00030000,0x920000a4=0x42c80000,0x9200007c=0x92100000,0x92100414=4,0x92100418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x00020000,0x9200007c=0x92100000,0x92100414=5,0x92100418=0x92200000 PPC_CMPVALS=1
// ppcdiff-plain: off the path index and point count are random (long loops)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
static inline float SegLen(char* pts, S32 i)
{
    F32* a = (F32*)(pts + (i - 1) * 0x34 + 0x28);
    F32* b = (F32*)(pts + i * 0x34 + 0x28);
    float dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];
    return fn_8018CF54(dx * dx + dy * dy + dz * dz);
}
// Places a path follower (s) at its start (segment +0xa0, distance +0xa4) moved back by t * speed (+0x9c): the
// distance (+0x70) is carried over the following segments (+0x64) of the path (+0x7c: count +0x414, 0x34-byte
// points +0x418 with the position at +0x28) while it exceeds the segment length; at the end of the path the
// start is restored and +0xa8 is set.
extern "C" void fn_80143278(char* s, float t)
{
    S32 seg = F(S16, s, 0xa0);
    F(S16, s, 0x64) = (S16)seg;
    F(F32, s, 0x70) = F(F32, s, 0xa4) - F(F32, s, 0x9c) * t;
    float len = SegLen(F(GP(char), F(GP(char), s, 0x7c), 0x418), seg);
    if (OLe(F(F32, s, 0x70), len)) return;
    do {
        char* path = F(GP(char), s, 0x7c);
        S32 i = F(S16, s, 0x64);
        if (i >= F(S32, path, 0x414) - 1) {
            F(S32, s, 0xa8) = 1;
            F(F32, s, 0x70) = F(F32, s, 0xa4);
            F(U16, s, 0x64) = F(U16, s, 0xa0);
            return;
        }
        F(F32, s, 0x70) -= len;
        i = (S16)(i + 1);
        F(S16, s, 0x64) = (S16)i;
        len = SegLen(F(GP(char), path, 0x418), i);
    } while (OGt(F(F32, s, 0x70), len));
}
