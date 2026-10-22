#include "port/types.h"
struct Vec3 { F32 x, y, z; Vec3(float a, float b, float c) { x = a; y = b; z = c; } };
extern "C" {
extern S32 lbl_804063D0;
extern F32 lbl_80406F68;              // pi
extern const F32 lbl_803500C4[], lbl_803500C8[], lbl_803500CC[], lbl_803500D0[], lbl_803500D4[],
    lbl_803500D8[], lbl_803500DC[], lbl_803500E0[];
float fn_8018D424(float);               // sinf
}

// Point at parameter t on the title camera arc (mirrored when lbl_804063D0 is set).
extern "C" Vec3 fn_80057E20(float t) {
    if (lbl_804063D0) t = lbl_803500C4[0] - t;
    float a = lbl_80406F68 * lbl_803500C8[0];
    float s = fn_8018D424(t * (lbl_80406F68 * lbl_803500CC[0] - a) + a);
    Vec3 r(t * lbl_803500D0[0] + lbl_803500D4[0], s * lbl_803500D8[0] + lbl_803500DC[0], s * lbl_803500E0[0]);
    return r;
}
