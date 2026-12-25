#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
int Rand__RangeInt(S32*, int, int);         // random integer in a range
float RandRange(S32* seed, float lo, float hi);   // random float in a range
}
struct Swarm { char p0[0x5e8]; F32 spread; };
// Random point near `base` for the swarm (s): three random weights (0..20000 each, normalised by their sum)
// scaled by a random factor 0..1 and the spread +0x5e8, added to base.
extern "C" Vec3f fn_800B1768(Swarm* s, Vec3f base)
{
    int a = Rand__RangeInt(&lbl_80405F88, 0, 20000);
    int b = Rand__RangeInt(&lbl_80405F88, 0, 20000);
    int c = Rand__RangeInt(&lbl_80405F88, 0, 20000);
    int sum = a + b + c;
    Vec3f w((float)a / sum, (float)b / sum, (float)c / sum);
    Vec3f& v = w;
    float r = RandRange(&lbl_80405F88, 0.0f, 1.0f);
    Vec3f p(v.x * r * s->spread, v.y * r * s->spread, v.z * r * s->spread);
    p = p + base;
    return p;
}
