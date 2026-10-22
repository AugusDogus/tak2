#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038AC7C[];
extern const F32 lbl_8038AC80[];
int fn_802FAB84(void*, void*, void*);  // in a2=6 out a3=3
}
struct PL { GP(GP(char)) data; S32 count; };
static inline char* At(PL* pl, int k)
{
    int n = pl->count;
    if (k < 0) {
        do {
            k += n;
        } while (k < 0);
    }
    if (k >= n) {
        do {
            k -= n;
        } while (k >= n);
    }
    return pl->data[k];
}
static inline bool Slab(float p, float d, float h, int i0, int i1, S32* ni, F32* tn, S32* fi, F32* tf)
{
    if (!IsZero(d, __builtin_fabsf(p) + h)) {
        float t0 = (p + h) / d;
        float t1 = (p - h) / d;
        if (!(t1 > t0)) {   // plain bgt to the t1 > t0 side: equal or NaN take this side, as in the original
            if (t1 > *tf || t0 < *tn)
                return false;
            if (t1 > *tn) {
                *ni = i0;
                *tn = t1;
            }
            if (t0 < *tf) {
                *fi = i1;
                *tf = t0;
            }
        } else {
            if (t0 > *tf || *tn > t1)
                return false;
            if (t0 > *tn) {
                *ni = i1;
                *tn = t0;
            }
            if (t1 < *tf) {
                *fi = i0;
                *tf = t1;
            }
        }
    } else if (__builtin_fabsf(p) > h)
        return false;
    return true;   // shared by both sides, as in the original (one li r0, 1)
}
extern "C" int fn_802FEFA4(char* o, F32* ray, Vec3f* out)
{
    Vec3f d(ray[3] - ray[0], ray[4] - ray[1], ray[5] - ray[2]);
    F32* c = F(F32*, o, 0x94);
    Vec3f rel(ray[0] - c[0], ray[1] - c[1], ray[2] - c[2]);
    F32* M = F(F32*, o, 0x90);
    float L[3];
    L[0] = rel.x * M[0] + rel.y * M[1] + rel.z * M[2];
    L[1] = rel.x * M[3] + rel.y * M[4] + rel.z * M[5];
    L[2] = rel.x * M[6] + rel.y * M[7] + rel.z * M[8];
    float dl[3];
    dl[0] = d.x * M[0] + d.y * M[1] + d.z * M[2];
    dl[1] = d.x * M[3] + d.y * M[4] + d.z * M[5];
    dl[2] = d.x * M[6] + d.y * M[7] + d.z * M[8];
    float h0 = F(float, o, 0x80);
    float h1 = F(float, o, 0x84);
    float h2 = F(float, o, 0x88);
    int ni;
    int fi;
    float tn = lbl_8038AC7C[0];
    float tf = lbl_8038AC80[0];
    bool hit = false;
    if (Slab(-L[0], dl[0], h0, 0, 1, &ni, &tn, &fi, &tf) && Slab(-L[1], dl[1], h1, 2, 3, &ni, &tn, &fi, &tf)
        && Slab(-L[2], dl[2], h2, 4, 5, &ni, &tn, &fi, &tf))
        hit = true;
    if (hit) {
        PL* pl = F(PL*, o, 0);
        int n = pl->count;
        for (int i = 0; i < n; i++) {
            if (fn_802FAB84(At(F(PL*, o, 0), i), ray, &d)) {
                if (out)
                    *out = d;
                return 1;
            }
        }
    }
    return 0;
}
