#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_8021428C(Vec3f* eye, Vec3f* at, Vec3f* up, void* out);   // look-at; in a1=3 a2=3 a3=3
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// Camera fixed to the target's frame: eye = target position + local offset (c+0x14) in the target's frame; the
// local rotation (c+0x20) is applied in that frame, and its forward and up rows give the look-at point and the up
// vector for fn_8021428C.
extern "C" void fn_801001D0(char* c, void* out)
{
    char* tgt = F(GP(char), c, 0x10);
    PORT_TEMP(Vec3f, eye)(F(F32, tgt, 0x34), F(F32, tgt, 0x38), F(F32, tgt, 0x3c));
    float M[9];
    for (int i = 0; i < 9; i++)
        M[i] = F(F32, tgt, 0x40 + i * 4);
    float ox = F(F32, c, 0x14), oy = F(F32, c, 0x18), oz = F(F32, c, 0x1c);
    float wx = oz * M[6] + (ox * M[0] + Mulf(oy, M[3]));
    float wy = oz * M[7] + (ox * M[1] + Mulf(oy, M[4]));
    float wz = oz * M[8] + (ox * M[2] + Mulf(oy, M[5]));
    eye.x = eye.x + wx;
    eye.y = eye.y + wy;
    eye.z = eye.z + wz;
    char* L = c + 0x20;
    float N[9];
    for (int n = 0; n < 9; n++) {
        int i = n / 3, j = n % 3;
        N[n] = M[i * 3 + 2] * F(F32, L, (6 + j) * 4) + (M[i * 3] * F(F32, L, j * 4) + Mulf(M[i * 3 + 1], F(F32, L, (3 + j) * 4)));
    }
    PORT_TEMP(Vec3f, at)(N[6] + eye.x, N[7] + eye.y, N[8] + eye.z);
    PORT_TEMP(Vec3f, up)(N[3], N[4], N[5]);
    fn_8021428C(&eye, &at, &up, out);
}
