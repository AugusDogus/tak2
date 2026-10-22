#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern Vec3f lbl_803D60DC[8];
void fn_8026F9E0(void*);
void fn_8026FB34(void*, void*, int);
}
static inline Vec3f Xf(const Vec3f& v, const F32* m)
{
    return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                 v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                 v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}
extern "C" void fn_80270A7C(char* o, F32* M)
{
    for (int i = 0; i < 8; i++) {
        F32* s = (F32*)(o + i * 0x10);
        F32* d = (F32*)(o + 0x80 + i * 0x10);
        float nx = s[0], ny = s[1], nz = s[2];
        float vx = nx * M[0] + ny * M[4] + nz * M[8];
        float vy = nx * M[1] + ny * M[5] + nz * M[9];
        float vz = nx * M[2] + ny * M[6] + nz * M[10];
        d[0] = vx;
        d[1] = vy;
        d[2] = vz;
        float nw = -s[3];
        Vec3f pt(nx * nw, ny * nw, nz * nw);
        Vec3f q0 = pt;
        Vec3f q = Xf(q0, M);
        float a = vx * q.x;
        float b = vy * q.y;
        float c = vz * q.z;
        d[3] = -a + -b + -c;
    }
    for (int i = 0; i < 8; i++) {
        Vec3f p = *(Vec3f*)(o + 0x100 + i * 12);
        Vec3f q = Xf(p, M);
        lbl_803D60DC[i] = q;
    }
    fn_8026F9E0(o + 0x190);
    fn_8026FB34(o + 0x190, lbl_803D60DC, 8);
    for (int i = 0; i < 4; i++) {
        Vec3f p = *(Vec3f*)(o + 0x160 + i * 12);
        Vec3f q = Xf(p, M);
        lbl_803D60DC[4 + i] = q;
    }
    fn_8026F9E0(o + 0x1a8);
    fn_8026FB34(o + 0x1a8, lbl_803D60DC, 8);
}
