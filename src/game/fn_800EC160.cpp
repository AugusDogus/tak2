#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8035E080[];
}
static inline Mtx33 MulM(const Mtx33& a, const Mtx33& b) {
    Mtx33 r;
    r.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6];
    r.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7];
    r.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8];
    r.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6];
    r.m[4] = a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7];
    r.m[5] = a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8];
    r.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6];
    r.m[7] = a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7];
    r.m[8] = a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8];
    return r;
}
static inline void CopyM(Mtx33* d, Mtx33* s) {
    d->m[0] = s->m[0]; d->m[1] = s->m[1]; d->m[2] = s->m[2];
    d->m[3] = s->m[3]; d->m[4] = s->m[4]; d->m[5] = s->m[5];
    d->m[6] = s->m[6]; d->m[7] = s->m[7]; d->m[8] = s->m[8];
}
struct Ep { VS8(a) virtual Vec3f s8(); };
#define V(o) F(Vec3f, p, o)

// Refresh the world-space cache of the attachment p: position +0x108, frame +0x114, plane hit
// parameter +0x13c (when flag 4 of +0x44 is set), points +0xf0/+0xd8 and the end point +0xcc.
extern "C" void fn_800EC160(char* p) {
    char* o = F(char*, p, 0x48);
    Mtx33* M = &F(Mtx33, o, 0x40);
    Vec3f R = V(0x4c) * *M;
    V(0x108) = R + F(Vec3f, o, 0x34);
    Mtx33 C = MulM(F(Mtx33, p, 0x58), *M);
    Mtx33 C2 = C;
    CopyM(&F(Mtx33, p, 0x114), &C2);
    Vec3f row1 = Vec3f(C2.m[3], C2.m[4], C2.m[5]);
    if (F(unsigned char, p, 0x44) & 4) {
        Vec3f d = V(0xd8) - V(0x108);
        Vec3f e = d * V(0xe4);
        Vec3f g = row1 * V(0xe4);
        F(float, p, 0x13c) = e.Sum() / g.Sum();
    }
    float t = F(float, p, 0x13c);
    Mtx33* A = &F(Mtx33, p, 0x58);
    Vec3f rowA = Vec3f(A->m[3], A->m[4], A->m[5]);
    Vec3f W = rowA * t;
    V(0xf0) = W + V(0x4c);
    Vec3f R2 = V(0xf0) * F(Mtx33, F(char*, p, 0x48), 0x40);
    V(0xd8) = R2 + F(Vec3f, F(char*, p, 0x48), 0x34);
    if (F(char*, p, 0xbc) != 0) {
        Vec3f r = ((Ep*)F(char*, p, 0xbc))->s8();
        V(0xcc) = r;
    } else {
        float k = lbl_8035E080[0];
        Vec3f* pv = &V(0xcc);
        pv->x = k; pv->z = k; pv->y = k;
    }
}
