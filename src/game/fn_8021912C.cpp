#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037F6CC[];
}
extern "C" int fn_8021912C(char* o)
{
    if (F(unsigned, o, 0x20) & 1)
        return F(int, o, 0x24);
    F(unsigned, o, 0x20) = F(unsigned, o, 0x20) | 1;
    F(int, o, 0x24) = 0;
    char* A = F(char*, o, 0x18);
    float K = lbl_8037F6CC[0];
    float c1x = F(float, A, 4), c1y = F(float, A, 8), c1z = F(float, A, 0xc);
    float c2x = F(float, A, 0x10), c2y = F(float, A, 0x14), c2z = F(float, A, 0x18);
    float hx = (c2x - c1x) * K, hy = (c2y - c1y) * K, hz = (c2z - c1z) * K;
    float mx = (c2x + c1x) * K, my = (c2y + c1y) * K, mz = (c2z + c1z) * K;
    char* B = F(char*, o, 0x1c);
    const F32* R = F(const F32*, B, 0x20);
    const F32* bc = F(const F32*, B, 0x24);
    float tx = bc[0] - mx, ty = bc[1] - my, tz = bc[2] - mz;
    float bx = F(float, B, 0x10), by = F(float, B, 0x14), bz = F(float, B, 0x18);
    float aR0 = __builtin_fabs(R[0]), aR3 = __builtin_fabs(R[3]), aR6 = __builtin_fabs(R[6]);
    float aR1 = __builtin_fabs(R[1]), aR4 = __builtin_fabs(R[4]), aR7 = __builtin_fabs(R[7]);
    float aR2 = __builtin_fabs(R[2]), aR5 = __builtin_fabs(R[5]), aR8 = __builtin_fabs(R[8]);
    float R0 = R[0], R1 = R[1], R2 = R[2], R3 = R[3], R4 = R[4], R5 = R[5], R6 = R[6], R7 = R[7], R8 = R[8];
    if (hx + bx * aR0 + by * aR3 + bz * aR6 < __builtin_fabs(tx)) return 0;
    if (hy + bx * aR1 + by * aR4 + bz * aR7 < __builtin_fabs(ty)) return 0;
    if (hz + bx * aR2 + by * aR5 + bz * aR8 < __builtin_fabs(tz)) return 0;
    if (hx * aR0 + hy * aR1 + hz * aR2 + bx < __builtin_fabs(tx * R0 + ty * R1 + tz * R2)) return 0;
    if (hx * aR3 + hy * aR4 + hz * aR5 + by < __builtin_fabs(tx * R3 + ty * R4 + tz * R5)) return 0;
    if (hx * aR6 + hy * aR7 + hz * aR8 + bz < __builtin_fabs(tx * R6 + ty * R7 + tz * R8)) return 0;
    if (hz * aR1 + hy * aR2 + by * aR6 + bz * aR3 < __builtin_fabs(tz * R1 - ty * R2)) return 0;
    if (hz * aR4 + hy * aR5 + bx * aR6 + bz * aR0 < __builtin_fabs(tz * R4 - ty * R5)) return 0;
    if (hz * aR7 + hy * aR8 + bx * aR3 + by * aR0 < __builtin_fabs(tz * R7 - ty * R8)) return 0;
    if (hz * aR0 + hx * aR2 + by * aR7 + bz * aR4 < __builtin_fabs(tx * R2 - tz * R0)) return 0;
    if (hz * aR3 + hx * aR5 + bx * aR7 + bz * aR1 < __builtin_fabs(tx * R5 - tz * R3)) return 0;
    if (hz * aR6 + hx * aR8 + bx * aR4 + by * aR1 < __builtin_fabs(tx * R8 - tz * R6)) return 0;
    if (hy * aR0 + hx * aR1 + by * aR8 + bz * aR5 < __builtin_fabs(ty * R0 - tx * R1)) return 0;
    if (hy * aR3 + hx * aR4 + bx * aR8 + bz * aR2 < __builtin_fabs(ty * R3 - tx * R4)) return 0;
    if (hy * aR6 + hx * aR7 + bx * aR5 + by * aR2 < __builtin_fabs(ty * R6 - tx * R7)) return 0;
    F(int, o, 0x24) = 1;
    return 1;
}
