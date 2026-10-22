#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x458=0x92000000,a1+0x45c=2,0x92000014=0,0x92000038=1,0x92000000=0x40a00000,0x92000024=0x40a00000 PPC_RETF=fn_80305EE4=1.0,fn_80306208=7.0
// ppcdiff-run: --sane PPC_POKE=a1+0x458=0x92000000,a1+0x45c=2,0x92000014=1,0x92000038=0,0x92000000=0x40a00000,0x92000024=0x40a00000 PPC_RETF=fn_80305EE4=2.0,fn_80306208=3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x458=0x92000000,a1+0x45c=1,0x92000014=0,0x92000000=0x40a00000 PPC_RETF=fn_80305EE4=9.0
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x458=0x92000000,a1+0x45c=2,0x92000014=0,0x92000038=1,0x92000000=0x40a00000,0x92000024=0x40a00000 PPC_RETF=fn_80305EE4=1.0,fn_80306208=2.0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x458=0x92000000,a1+0x45c=1,0x92000014=0 PPC_RETF=fn_80305EE4=1.0
// ppcdiff-plain: off random shape kinds leave the distance uninitialised in the original (stale f31)
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
float fn_80305EE4(void* w, char* seg, float x, float z);     // distance to a segment shape
float fn_80306208(void* w, char* arc, float x, float z);     // distance to an arc shape
float fn_8018D424(float);                                    // sinf
extern const F32 lbl_80406F70;                             // pi/2
}
struct ShapeList { GP(char) items; S32 count; };                // 0x24-byte shapes: radius +0, amplitude +4, kind +0x14
// Water disturbance at (x, z): for every shape of the list at +0x458 whose distance (segment kind 0, arc kind 1) is
// inside its radius, sin(pi/2 * (radius - d) / radius) * amplitude is accumulated; the mean over the hit shapes is
// returned (0 when none). A shape of another kind reuses the previous distance (uninitialised for the first one in
// the original; 0 here). Equivalent: the int-to-float magic double would need the pool; best native variant 89.4%.
extern "C" float fn_80306524(char* w, float x, float z)
{
    S32 hits = 0;
    float sum = 0.0f;
    float d = 0.0f;                                          // the original leaves it uninitialised until a kind 0/1 shape
    ShapeList* list = (ShapeList*)(w + 0x458);
    for (S32 i = 0; i < list->count; i++) {
        char* shape = F(GP(char), w, 0x458) + i * 0x24;
        switch (F(S32, shape, 0x14)) {
        case 0: d = fn_80305EE4(w, shape, x, z); break;
        case 1: d = fn_80306208(w, shape, x, z); break;
        }
        if (!OGe(d, F(F32, shape, 0))) {
            hits++;
            d = (F(F32, shape, 0) - d) / F(F32, shape, 0);
            d = d * lbl_80406F70;
            sum += fn_8018D424(d) * F(F32, shape, 4);
        }
    }
    if (hits != 0) return sum / (float)hits;
    return 0.0f;
}
