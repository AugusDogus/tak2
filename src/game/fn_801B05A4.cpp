#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/cross.h"
// out = R^T * B with R read straight from the body at +0x1f8, element by element.
#define RR(i) F(float, p, 0x1f8 + 4 * (i))
static inline void MulTN(Mtx33* o, char* p, const Mtx33& B) {
    o->m[0] = RR(0) * B.m[0] + RR(3) * B.m[3] + RR(6) * B.m[6];
    o->m[1] = RR(0) * B.m[1] + RR(3) * B.m[4] + RR(6) * B.m[7];
    o->m[2] = RR(0) * B.m[2] + RR(3) * B.m[5] + RR(6) * B.m[8];
    o->m[3] = RR(1) * B.m[0] + RR(4) * B.m[3] + RR(7) * B.m[6];
    o->m[4] = RR(1) * B.m[1] + RR(4) * B.m[4] + RR(7) * B.m[7];
    o->m[5] = RR(1) * B.m[2] + RR(4) * B.m[5] + RR(7) * B.m[8];
    o->m[6] = RR(2) * B.m[0] + RR(5) * B.m[3] + RR(8) * B.m[6];
    o->m[7] = RR(2) * B.m[1] + RR(5) * B.m[4] + RR(8) * B.m[7];
    o->m[8] = RR(2) * B.m[2] + RR(5) * B.m[5] + RR(8) * B.m[8];
}
static inline void Mul(Mtx33* o, const Mtx33& A, const Mtx33& B) {
    o->m[0] = A.m[0] * B.m[0] + A.m[1] * B.m[3] + A.m[2] * B.m[6];
    o->m[1] = A.m[0] * B.m[1] + A.m[1] * B.m[4] + A.m[2] * B.m[7];
    o->m[2] = A.m[0] * B.m[2] + A.m[1] * B.m[5] + A.m[2] * B.m[8];
    o->m[3] = A.m[3] * B.m[0] + A.m[4] * B.m[3] + A.m[5] * B.m[6];
    o->m[4] = A.m[3] * B.m[1] + A.m[4] * B.m[4] + A.m[5] * B.m[7];
    o->m[5] = A.m[3] * B.m[2] + A.m[4] * B.m[5] + A.m[5] * B.m[8];
    o->m[6] = A.m[6] * B.m[0] + A.m[7] * B.m[3] + A.m[8] * B.m[6];
    o->m[7] = A.m[6] * B.m[1] + A.m[7] * B.m[4] + A.m[8] * B.m[7];
    o->m[8] = A.m[6] * B.m[2] + A.m[7] * B.m[5] + A.m[8] * B.m[8];
}
// Rigid-body derived state: frame matrix C = R^T * B, velocities and inertia re-expressed in it.
extern "C" void fn_801B05A4(char* p) {
#define R F(Mtx33, p, 0x1f8)
    Mtx33& B = F(Mtx33, p, 0x228);
    Mtx33& C = F(Mtx33, p, 0x40);
    Vec3f& u = F(Vec3f, p, 0x1ec);
    MulTN(&C, p, B);
    { Vec3f w = u * C; Vec3f d = F(Vec3f, p, 0x21c) - w; F(Vec3f, p, 0x34) = d; }
    { Vec3f q = F(Vec3f, p, 0x258) * R; F(Vec3f, p, 0x70) = q; }
    {
        Vec3f cr = Cross(F(Vec3f, p, 0x70), u);
        Vec3f cc = cr;
        Vec3f c = cc * C;
        Vec3f e = F(Vec3f, p, 0x24c) - c;
        F(Vec3f, p, 0x64) = e;
    }
    { Vec3f g = F(Vec3f, p, 0x2dc) * C; Vec3f h = F(Vec3f, p, 0x34) + g; F(Vec3f, p, 0x2ac) = h; }
    {
        Mtx33 m;
        Mul(&m, F(Mtx33, p, 0x2e8), C);
        Mtx33 m2 = m;
        F(Mtx33, p, 0x2b8) = m2;
    }
}
