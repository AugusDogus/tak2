// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern F32 lbl_803D3C40[];               // drift direction (3 floats)
extern F32 lbl_804055D0;                 // drift speed
void fn_801AF0B8(char*);                 // base step
}
// A product rounded on its own (the original multiplies in this order; -ffast-math would fuse it into the sums).
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
static inline void Rot(const F32* m, float x, float y, float z, float* o)
{
    o[0] = z * m[2] + (x * m[0] + y * m[1]);
    o[1] = z * m[5] + (x * m[3] + y * m[4]);
    o[2] = z * m[8] + (x * m[6] + y * m[7]);
}
// Step of a drifting object (o): base step, then the global drift direction scaled by the drift speed and the
// object's rate (+0x19c) is taken into the object's frame (transposed matrix +0x40) and its extra rotation (+0x1f8) and added to the
// drift offset +0x30c.
extern "C" void fn_800A1A84(char* o)
{
    fn_801AF0B8(o);
    float k = Mulf(F(F32, o, 0x19c), lbl_804055D0);
    float vx = Mulf(lbl_803D3C40[0], k), vy = Mulf(lbl_803D3C40[1], k), vz = Mulf(lbl_803D3C40[2], k);
    float r[3], s[3];
    Rot((F32*)(o + 0x40), vx, vy, vz, r);
    Rot((F32*)(o + 0x1f8), r[0], r[1], r[2], s);
    float x = F(F32, o, 0x30c) + s[0], y = F(F32, o, 0x310) + s[1], z = F(F32, o, 0x314) + s[2];
    F(F32, o, 0x30c) = x;
    F(F32, o, 0x314) = z;
    F(F32, o, 0x310) = y;
}
