#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038A098[];
extern const F32 lbl_8038A09C[];
extern const F32 lbl_8038A0A0[];
int fn_80237A84(float);
int fn_80237AB8(int, int, int);
}
struct Hit { Vec3f p; Vec3f n; S32 pad; F32 t; };
extern "C" int fn_802E3E90(int unused, char* ray, Vec3f* B, Vec3f* A, Vec3f* C, Hit* out)
{
    Vec3f e1(B->x - A->x, B->y - A->y, B->z - A->z);
    Vec3f e2(C->x - A->x, C->y - A->y, C->z - A->z);
    Vec3f N(e2.y * e1.z - e1.y * e2.z, e1.x * e2.z - e2.x * e1.z, e2.x * e1.y - e1.x * e2.y);
    float len = N.Length();
    if (!IsZero(len, lbl_8038A098[0])) {
        float inv = lbl_8038A098[0] / len;
        N = N * inv;
    }
    Vec3f S = F(Vec3f, ray, 0);
    Vec3f d(F(float, ray, 0xc) - S.x, F(float, ray, 0x10) - S.y, F(float, ray, 0x14) - S.z);
    Vec3f dn(d.x * N.x, d.y * N.y, d.z * N.z);
    float denom = dn.x + dn.y + dn.z;
    int hit = 0;
    float t = 0;
    Vec3f P;
    if (!(__builtin_fabs(denom) < lbl_8038A09C[0])) {
        Vec3f w(B->x - S.x, B->y - S.y, B->z - S.z);
        Vec3f wn(w.x * N.x, w.y * N.y, w.z * N.z);
        t = (wn.x + wn.y + wn.z) / denom;
        if (!(t < lbl_8038A0A0[0]) && (t < lbl_8038A098[0] || t == lbl_8038A098[0])) {
            Vec3f ds(d.x * t, d.y * t, d.z * t);
            P = Vec3f(S.x + ds.x, S.y + ds.y, S.z + ds.z);
            hit = 1;
        }
    }
    if (hit && t < out->t) {
        int s1 = fn_80237A84((A->x - B->x) * (P.y - A->y) - (A->y - B->y) * (P.x - A->x));
        int s2 = fn_80237A84((C->x - A->x) * (P.y - C->y) - (C->y - A->y) * (P.x - C->x));
        int s3 = fn_80237A84((B->x - C->x) * (P.y - B->y) - (B->y - C->y) * (P.x - B->x));
        if (fn_80237AB8(s1, s2, s3)) {
            out->p = P;
            out->n = N;
            out->t = t;
            return 1;
        }
    }
    return 0;
}
