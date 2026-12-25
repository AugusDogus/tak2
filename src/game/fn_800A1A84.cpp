// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
static inline Vec3f operator*(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Mover {
    char p0[0x40];
    Mtx33 rot;                           // 0x40
    char p64[0x19c - 0x64];
    F32 rate;                            // 0x19c
    char p1a0[0x1f8 - 0x1a0];
    Mtx33 extra;                         // 0x1f8
    char p21c[0x30c - 0x21c];
    Vec3f drift;                         // 0x30c
    void AddDrift(const Vec3f& v) { drift += extra * v; }
};
extern "C" {
extern Vec3f lbl_803D3C40;               // drift direction
extern F32 lbl_804055D0;                 // drift speed
void fn_801AF0B8(Mover*);                // base step
}
// Step of a drifting object: base step, then the global drift direction scaled by the drift speed and the
// object's rate is taken into the object's frame and its extra rotation and added to the drift offset.
extern "C" void fn_800A1A84(Mover* o)
{
    fn_801AF0B8(o);
    o->AddDrift(o->rot * (lbl_803D3C40 * (o->rate * lbl_804055D0)));
}
