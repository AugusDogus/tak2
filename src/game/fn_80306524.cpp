// ppcdiff-run: --sane PPC_POKE=a1+0x458=0x92000000,a1+0x45c=2,0x92000014=0,0x92000038=1,0x92000000=0x40a00000,0x92000024=0x40a00000 PPC_RETF=fn_80305EE4=1.0,fn_80306208=7.0
// ppcdiff-run: --sane PPC_POKE=a1+0x458=0x92000000,a1+0x45c=2,0x92000014=1,0x92000038=0,0x92000000=0x40a00000,0x92000024=0x40a00000 PPC_RETF=fn_80305EE4=2.0,fn_80306208=3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x458=0x92000000,a1+0x45c=1,0x92000014=0,0x92000000=0x40a00000 PPC_RETF=fn_80305EE4=9.0
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x458=0x92000000,a1+0x45c=2,0x92000014=0,0x92000038=1,0x92000000=0x40a00000,0x92000024=0x40a00000 PPC_RETF=fn_80305EE4=1.0,fn_80306208=2.0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x458=0x92000000,a1+0x45c=1,0x92000014=0 PPC_RETF=fn_80305EE4=1.0
// ppcdiff-plain: off random shape kinds leave the distance uninitialised in the original (stale f31)
#include "port/types.h"
extern "C" {
extern const F32 lbl_80406F70;                               // pi/2
float fn_8018D424(float);                                    // sinf
}
struct Shape { F32 radius, amp; F32 ax, ay, az; S32 kind; F32 bx, by, bz; };      // 0x24 bytes
struct ShapeList {
    GP(Shape) items; S32 count;
    int Count() const { return count; }
    Shape& operator[](int i) { return items[i]; }
};
struct Water { char p0[0x458]; ShapeList shapes; };
extern "C" {
float fn_80305EE4(Water* w, Shape* seg, float x, float z);   // distance to a segment shape
float fn_80306208(Water* w, Shape* arc, float x, float z);   // distance to an arc shape
}
// Water disturbance at (x, z): for every shape of the list at +0x458 whose distance (segment kind 0, arc kind 1) is
// inside its radius, sin(pi/2 * (radius - d) / radius) * amplitude is accumulated; the mean over the hit shapes is
// returned (0 when none). A shape of another kind reuses the previous distance (uninitialised for the first one).
extern "C" float fn_80306524(Water* w, float x, float z)
{
    float sum = 0.0f;
    int hits = 0;
    float d;
    for (int i = 0; i < w->shapes.Count(); i++) {
        Shape* s = &w->shapes[i];
        switch (s->kind) {
        case 0: d = fn_80305EE4(w, s, x, z); break;
        case 1: d = fn_80306208(w, s, x, z); break;
        }
        if (d < s->radius) {
            hits++;
            d = (s->radius - d) / s->radius;
            d *= lbl_80406F70;
            sum += fn_8018D424(d) * s->amp;
        }
    }
    if (!hits) return 0.0f;
    return sum / (float)hits;
}
