#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_803D575C[];
extern const F32 lbl_80380A00[];
}
// out a4=3 a5=3 a6=3 a7=3
extern "C" void fn_8024E380(void* o, void* b, int idx, Vec3f* r6, Vec3f* r7, Vec3f* r8, Vec3f* r9)
{
    Vec3f* P = F(Vec3f*, b, 0x24);
    F32* M = F(F32*, b, 0x20);
    Vec3f* e = (Vec3f*)(F(char*, o, 0xc) + idx * 0x34 + 0x28);
    Vec3f d = *e - *P;
    Vec3f t(d.x * M[0] + d.y * M[1] + d.z * M[2],
            d.x * M[3] + d.y * M[4] + d.z * M[5],
            d.x * M[6] + d.y * M[7] + d.z * M[8]);
    *r6 = t;
    Vec3f s(lbl_803D575C[0] + r6->x, lbl_803D575C[1] + r6->y, lbl_803D575C[2] + r6->z);
    Vec3f h(s.x * lbl_80380A00[0], s.y * lbl_80380A00[0], s.z * lbl_80380A00[0]);
    *r7 = h;
    Vec3f dd(r6->x - r7->x, r6->y - r7->y, r6->z - r7->z);
    *r8 = dd;
    float sc = F(float, o, 0x178);
    Vec3f v(F(float, b, 0x10) * sc, F(float, b, 0x14) * sc, F(float, b, 0x18) * sc);
    *r9 = v;
    float k = sc * F(float, o, 0x18) * F(float, F(char*, o, 0x3c) + idx * 0x6c, 0x68);
    Vec3f w(r9->x + k, r9->y + k, r9->z + k);
    *r9 = w;
}
