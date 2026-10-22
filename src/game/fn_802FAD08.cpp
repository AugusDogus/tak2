#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038A7DC[];
extern const F32 lbl_8038A7E0[];
extern const F32 lbl_8038A7E4[];
int fn_80237A84(float);
int fn_80237AB8(int, int, int);
}
extern "C" void fn_802FAD08(char* ray, Vec3f* B, Vec3f* A, Vec3f* C, Vec3f* outP, F32* outT)
{
    Vec3f e1(B->x - A->x, B->y - A->y, B->z - A->z);
    Vec3f e2(C->x - A->x, C->y - A->y, C->z - A->z);
    Vec3f N(e2.y * e1.z - e1.y * e2.z, e1.x * e2.z - e2.x * e1.z, e2.x * e1.y - e1.x * e2.y);
    float len = N.Length();
    if (!IsZero(len, lbl_8038A7DC[0])) {
        float inv = lbl_8038A7DC[0] / len;
        N = N * inv;
    }
    Vec3f S = F(Vec3f, ray, 0);
    Vec3f d(F(float, ray, 0xc) - S.x, F(float, ray, 0x10) - S.y, F(float, ray, 0x14) - S.z);
    Vec3f dn(d.x * N.x, d.y * N.y, d.z * N.z);
    float denom = dn.x + dn.y + dn.z;
    int hit = 0;
    float t = 0;
    Vec3f P;
    if (!(__builtin_fabs(denom) < lbl_8038A7E0[0])) {
        Vec3f w(B->x - S.x, B->y - S.y, B->z - S.z);
        Vec3f wn(w.x * N.x, w.y * N.y, w.z * N.z);
        t = (wn.x + wn.y + wn.z) / denom;
        if (!(t < lbl_8038A7E4[0]) && (t < lbl_8038A7DC[0] || t == lbl_8038A7DC[0])) {
            Vec3f ds(d.x * t, d.y * t, d.z * t);
            P = Vec3f(S.x + ds.x, S.y + ds.y, S.z + ds.z);
            hit = 1;
        }
    }
    if (hit && t < *outT) {
        int s1 = fn_80237A84((A->x - B->x) * (P.z - A->z) - (A->z - B->z) * (P.x - A->x));
        int s2 = fn_80237A84((C->x - A->x) * (P.z - C->z) - (C->z - A->z) * (P.x - C->x));
        int s3 = fn_80237A84((B->x - C->x) * (P.z - B->z) - (B->z - C->z) * (P.x - B->x));
        if (fn_80237AB8(s1, s2, s3)) {
            *outT = t;
            *outP = P;
        }
    }
}
