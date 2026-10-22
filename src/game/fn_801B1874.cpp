#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { extern Vec3f lbl_803D3C40; float fn_8018CF54(float); }
// Impulse limiter for a contact: p+0x33c is the contact speed threshold, p+0x340 the budget.
extern "C" int fn_801B1874(char* p, Vec3f* v1, Vec3f* v2) {
    if (!(F(float, p, 0x33c) >= 0.009999999776482582f)) {
        F(float, p, 0x340) = 0.0f;
        return 0;
    }
    float zero = 0.0f;
    float budget = F(float, p, 0x340);
    if (!(budget > zero)) {
        F(float, p, 0x340) = zero;
        return 0;
    }
    Vec3f t = *v1 * lbl_803D3C40;
    float dot = t.Ref().Sum();
    if (dot > zero) {
        float m = F(float, p, 0x19c);
        float k = m * (dot * 0.5f) * dot;
        if (k >= budget) {
            float d = dot - fn_8018CF54((k - budget + (k - budget)) / m);
            Vec3f s = lbl_803D3C40 * d;
            *v1 = *v1 - s;
            F(float, p, 0x340) = zero;
            return 1;
        } else {
            Vec3f s = lbl_803D3C40 * dot;
            *v1 = *v1 - s;
            F(float, p, 0x340) = F(float, p, 0x340) - k;
        }
    }
    Vec3f sq = *v1 * *v1;
    Vec3f w = *v2 * F(Mtx33, p, 0x1a4);
    float ke = (F(float, p, 0x19c) * sq.Ref().Sum() + (*v2 * w).Ref().Sum()) * 0.5f;
    if (ke >= F(float, p, 0x340)) {
        float s = fn_8018CF54((ke - F(float, p, 0x340)) / ke);
        *v1 = *v1 * s;
        *v2 = *v2 * s;
    } else {
        v1->x = zero; v1->y = zero; v1->z = zero;
        v2->x = zero; v2->y = zero; v2->z = zero;
    }
    F(float, p, 0x340) = zero;
    return 1;
}
