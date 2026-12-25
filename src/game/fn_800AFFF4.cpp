#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.6 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=-0.5 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=1.5 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.99 PPC_POKE=0x92000008=4,0x9200000c=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.1 PPC_POKE=0x92000008=7,0x9200000c=0x92100000 --zerobss
// ppcdiff-plain: off the point count is random (the index would leave the mapped array)
#include "math/vec.h"
extern "C" {
extern Vec3f lbl_803BF770;              // the result vector (function-local static of the original, at its own address)
extern S32 lbl_80405BA0;                // its guard
}
struct Point { char p0[0x28]; Vec3f pos; };
struct Path { char p0[8]; S32 n; GP(Point) pts; Point& At(int i) { return pts[i]; } };
// Position on a path (o: point count +8, 0x34-byte points at +0xc with the position at +0x28) at parameter t in
// 0..1: the segment index is int(count * t) clamped to the points, the rest is interpolated linearly towards the
// next point (the last point is returned as is). The result lives in a static vector (the
// original's, lbl_803BF770: callers get a guest address).
extern "C" Vec3f* fn_800AFFF4(Path* o, float t)
{
    int i = (int)((float)o->n * t);
    if (i < 0) {
        i = 0;
        t = 0.0f;
    } else if (i > o->n - 1) {
        i = o->n - 1;
    }
    if (i == o->n - 1) t = 0.0f;
    else { t -= (float)i / (float)o->n; t *= (float)o->n; }
    if (!lbl_80405BA0) lbl_80405BA0 = 1;
    if (t == 0.0f) lbl_803BF770 = o->At(i).pos;
    else lbl_803BF770 = o->At(i).pos + (o->At(i + 1).pos - o->At(i).pos) * t;
    return &lbl_803BF770;
}
