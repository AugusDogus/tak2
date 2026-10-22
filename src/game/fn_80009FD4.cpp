// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" const float lbl_803459DC[];
#define VEC_ONE lbl_803459DC[0]
#include "math/vec.h"
extern "C" {
extern const float lbl_803459D8[], lbl_803459E0[], lbl_803459E4[], lbl_803459E8[], lbl_803459EC[];
extern const float lbl_803459F0[], lbl_803459F4[];
extern float lbl_80406F68, lbl_80406F6C, lbl_80406F88;
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
void fn_802AB564(void*, void*, int);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
}
static inline float Atan2(float y, float x) {
    float z = lbl_803459D8[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_803459E4[0];
        return -lbl_80406F68 * lbl_803459E4[0];
    }
    return fn_8018C24C(y, x);
}
static inline float DistXZ2(const Vec3f& a, const Vec3f& b) { Vec3f d = a - b; return d.x * d.x + d.z * d.z; }

// Script: next point for the caller to reach the far side of object arg0 while going around the
// circle (centre arg1/arg2, squared radius arg3). Returns x, z, and whether the point is final.
extern "C" void fn_80009FD4(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    Vec3f c(lbl_803459D8[0], lbl_803459D8[0], lbl_803459D8[0]);
    c.x = fn_802AB6B8(a, b);
    c.z = fn_802AB6B8(a, b);
    float r2 = fn_802AB6B8(a, b);
    char* self = F(char*, a, 0xc8);
#define sp F(Vec3f, self, 0x34)
#define op F(Vec3f, o, 0x34)
    // point just behind the object, away from the caller
    Vec3f d = sp - op;
    d.Normalize();
    d += d;
    Vec3f p = op + d;
    float pd = DistXZ2(p, c);
    float sd = DistXZ2(sp, c);
    if (pd < r2 || !(pd >= sd)) {
        fn_802AB5A4(a, b, p.x);
        fn_802AB5A4(a, b, p.z);
        fn_802AB564(a, b, 1);
        return;
    }
    int final = 1;
    float da = Atan2(sp.x - c.x, sp.z - c.z) - Atan2(sp.x - op.x, sp.z - op.z);
    if (da > lbl_803459E8[0] || !(da >= lbl_803459EC[0])) da = lbl_803459D8[0];
    float pi = lbl_80406F68;
    while (da < -pi) da += lbl_80406F6C;
    while (da > pi) da -= lbl_80406F6C;
    if (!(__builtin_fabsf(da) >= lbl_80406F88 * lbl_803459F0[0])) {
        if (!(sd >= r2)) {
            // inside the circle: go to where the line to p leaves it
            float t = (fn_8018CF54(r2) - fn_8018CF54(sd)) / (fn_8018CF54(pd) - fn_8018CF54(sd));
            t *= lbl_803459F4[0];
            p = sp + (p - sp) * t;
        } else {
            p = sp;
            final = 0;
        }
    } else {
        // walk around the circle by a fixed arc length
        float R = fn_8018CF54(sd);
        float step = lbl_80406F6C * (lbl_803459E0[0] / ((lbl_80406F68 + lbl_80406F68) * R));
        float ang = Atan2(op.x - c.x, op.z - c.z);
        if (da < lbl_803459D8[0]) ang += step;
        else ang -= step;
        p.x = R * (fn_8018D424(ang) * lbl_803459F4[0]) + c.x;
        p.z = R * (fn_8018D25C(ang) * lbl_803459F4[0]) + c.z;
    }
    fn_802AB5A4(a, b, p.x);
    fn_802AB5A4(a, b, p.z);
    fn_802AB564(a, b, final);
#undef sp
#undef op
}
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=10.0/0.0/200.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=10.0/0.0/50.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=-10.0/0.0/102.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0x3f800000,a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0xbf800000 PPC_RETFSEQ=fn_802AB6B8=-10.0/0.0/102.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=0.1/0.05/0.013
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=0.1/0.05/0.01
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=0.0/0.0/0.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.0/0.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0/0.0
