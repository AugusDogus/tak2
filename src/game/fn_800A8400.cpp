#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/cross.h"
extern "C" {
extern int lbl_80405BEC, lbl_80405C00;
void fn_800A83B0(char*);
}
struct S24 { S32 a, b, c, d, e, f; };
static inline void CopyM(Mtx33* d, Mtx33* s) {
    d->m[0] = s->m[0]; d->m[1] = s->m[1]; d->m[2] = s->m[2];
    d->m[3] = s->m[3]; d->m[4] = s->m[4]; d->m[5] = s->m[5];
    d->m[6] = s->m[6]; d->m[7] = s->m[7]; d->m[8] = s->m[8];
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

// Refresh the cached world-space attachment data of p (+0x4c0 copy, +0x46c/+0x49c/+0x27c points, +0x478 frame).
extern "C" void fn_800A8400(char* p) {
    F(S24, p, 0x4c0) = F(S24, p, 0x4d8);
    fn_800A83B0(p);
    if (F(int, p, 0x454) != 0) {
    Vec3f Z(0.0f, 0.0f, 0.0f);
    F(float, p, 0x460) = 0.0f;
    F(float, p, 0x464) = 0.0f;
    F(float, p, 0x468) = 0.0f;
    Vec3f v8(F(float, p, 0x424), F(float, p, 0x428), F(float, p, 0x42c));
    Mtx33* M = &F(Mtx33, p, 0x40);
    Vec3f out = v8 * *M;
    F(Vec3f, p, 0x46c) = out + F(Vec3f, p, 0x34);
    Mtx33 C = MulM(F(Mtx33, p, 0x430), *M);
    Mtx33 t = C;
    CopyM(&F(Mtx33, p, 0x478), &t);
    Vec3f c = Cross(F(Vec3f, p, 0x70), v8);
    Vec3f cc = c;
    Vec3f sc = F(Vec3f, p, 0x418) * F(float, p, 0x464);
    Vec3f c2 = cc + sc;
    F(Vec3f, p, 0x49c) = c2 * *M + F(Vec3f, p, 0x64);
    Vec3f o2 = F(Vec3f, p, 0x288) * F(Mtx33, p, 0x478);
    F(Vec3f, p, 0x27c) = o2 + F(Vec3f, p, 0x46c);
    F(int, p, 0x134) = lbl_80405BEC;
    } else {
        F(int, p, 0x134) = lbl_80405C00;
    }
}
