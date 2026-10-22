// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" const float lbl_803459C8[];
#define VEC_ONE lbl_803459C8[0]
#include "math/vec.h"
extern "C" {
extern const float lbl_803459C0[], lbl_803459C4[], lbl_803459CC[], lbl_803459D0[], lbl_803459D4[];
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
void fn_802AB564(void*, void*, int);
}
static inline float DistXZ2(const Vec3f& a, const Vec3f& b) { Vec3f d = a - b; return d.x * d.x + d.z * d.z; }

// Script: approach point for the caller towards object arg0, kept outside the circle
// (centre arg1/arg2 in x/z, squared radius arg3). Returns x, z, and whether it was pushed out.
extern "C" void fn_80009AC4(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    int pushed = 0;
    Vec3f c(lbl_803459C0[0], lbl_803459C0[0], lbl_803459C0[0]);
    c.x = fn_802AB6B8(a, b);
    c.z = fn_802AB6B8(a, b);
    float r2 = fn_802AB6B8(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f p;
    Vec3f d = F(Vec3f, o, 0x34) - F(Vec3f, self, 0x34);
    if (!(d.x * d.x + d.z * d.z >= lbl_803459C4[0])) {
        p = F(Vec3f, o, 0x34);
    } else {
        d.Normalize();
        d *= lbl_803459CC[0];
        p = F(Vec3f, self, 0x34) + d;
    }
    if (!(DistXZ2(p, c) >= r2)) {
        p = F(Vec3f, self, 0x34);
        pushed = 1;
        if (!(DistXZ2(F(Vec3f, self, 0x34), c) <= r2 * lbl_803459D0[0])) {
            d = c - F(Vec3f, self, 0x34);
            d.Normalize();
            d *= lbl_803459D4[0];
            p += d;
        }
    }
    fn_802AB5A4(a, b, p.x);
    fn_802AB5A4(a, b, p.z);
    fn_802AB564(a, b, pushed);
}
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_RETFSEQ=fn_802AB6B8=3.0/0.0/1.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_RETFSEQ=fn_802AB6B8=100.0/0.0/1.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x3dcccccd PPC_RETFSEQ=fn_802AB6B8=0.0/0.0/100.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x3dcccccd PPC_RETFSEQ=fn_802AB6B8=100.0/0.0/1.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_RETFSEQ=fn_802AB6B8=3.0/0.0/0.5
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_RETFSEQ=fn_802AB6B8=0.1/0.0/1.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0/1.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x9260003c=0,0x92600034=0x41200000 PPC_RETFSEQ=fn_802AB6B8=0.0/0.0/0.5 PPC_SEEDSTUB=1
