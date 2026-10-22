#include "port/types.h"
#include "math/vec.h"
struct O {
    char pad[0x2c];
    GP(Vec3f) tgt;
    char pad2[0x68 - 0x30];
    F32 f68;
    S32 i6c;
    F32 f70, f74;
};
extern "C" float lbl_80381D84[];
extern "C" float lbl_80381D88[];
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
extern "C" float fn_80265804(O* o, Vec3f* p) {
    if (o->i6c == 0) return o->f68;
    Vec3f d = *p - *o->tgt;
    float t = Clamp((d.Length() - o->f70) * o->f74, lbl_80381D84[0], lbl_80381D88[0]);
    return (lbl_80381D88[0] - t) * o->f68;
}
