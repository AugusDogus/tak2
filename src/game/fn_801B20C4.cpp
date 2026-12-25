#include "port/types.h"
extern "C" float lbl_8037948C[];
#define VEC_ONE lbl_8037948C[0]
#include "math/vec.h"
extern "C" { extern Vec3f lbl_803D3C40; extern Vec3f lbl_803D3C4C; extern F32 lbl_804055D0; }
extern "C" void Physics__SetGravity(Vec3f* v) {
    float len = v->Length();
    float k = VEC_ONE / len;
    lbl_804055D0 = len;
    lbl_803D3C40 = *v * k;
    lbl_803D3C4C = lbl_803D3C40 * len;
}
