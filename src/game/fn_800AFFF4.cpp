#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.6 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=-0.5 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=1.5 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.99 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.1 PPC_POKE=0x92000008=7,0x9200000c=0x92100000 --zerobss
// ppcdiff-plain: off the point count is random (the index would leave the mapped array)
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern Vec3f lbl_803BF770;              // the result vector (function-local static of the original, at its own address)
extern S32 lbl_80405BA0;                // its guard
}
// Position on a path (o: point count +8, 0x34-byte points at +0xc with the position at +0x28) at parameter t in
// 0..1: the segment index is int(count * t) clamped to the points, the rest is interpolated linearly towards the
// next point (the last point is returned as is). The result lives in a static vector (the
// original's, lbl_803BF770: callers get a guest address).
extern "C" Vec3f* fn_800AFFF4(char* o, float t)
{
    S32 n = F(S32, o, 8);
    S32 i = (S32)((float)n * t);
    if (i < 0) {
        i = 0;
        t = 0.0f;
    } else if (i > n - 1) {
        i = n - 1;
    }
    S32 n2 = F(S32, o, 8);
    float fr;
    if (i == n2 - 1) fr = 0.0f;
    else fr = (t - (float)i / (float)n2) * (float)n2;
    if (!lbl_80405BA0) lbl_80405BA0 = 1;
    Vec3f& pt = lbl_803BF770;
    char* pts = F(GP(char), o, 0xc);
    if (fr == 0.0f) {
        pt = F(Vec3f, pts, i * 0x34 + 0x28);
    } else {
        Vec3f a = F(Vec3f, pts, i * 0x34 + 0x28);
        Vec3f b = F(Vec3f, pts, (i + 1) * 0x34 + 0x28);
        Vec3f r;
        r.x = a.x + (b.x - a.x) * fr;
        r.y = a.y + (b.y - a.y) * fr;
        r.z = a.z + (b.z - a.z) * fr;
        pt = r;
    }
    return &pt;
}
