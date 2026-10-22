#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0x3f800000,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=5000/0.5
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0x3f800000,0x9260003c=0,0x803D5278=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=3.0/100
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0,0x9260003c=0
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0x3f800000,0x9260003c=0
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0xbf800000,0x9260003c=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0x3f800000,0x9260003c=0x7fc00000
// ppcdiff-run: PPC_RET=fn_8006687C=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0 PPC_RETFSEQ=fn_802AB6B8=0/0/0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,a1+0xc8=0x92500000,0x92500034=0x3f800000,0x9250003c=0 PPC_RETFSEQ=fn_802AB6B8=0/0/0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,a1+0xc8=0x92500000,0x92500034=0xbf800000,0x9250003c=0 PPC_RETFSEQ=fn_802AB6B8=0/0/0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x47000000,0x9250003c=0 PPC_RETFSEQ=fn_802AB6B8=0/0/0 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern float lbl_80406F68, lbl_80406F6C;  // pi, 2pi
extern float lbl_803466D4[], lbl_803466D8[], lbl_803466DC[], lbl_803466E0[];  // 0, 0.5, 1000, -1000
int fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
float fn_8018C24C(float, float);        // atan2f
float fn_802AB6B8(void*, void*);
void fn_801E1964(int, float);
extern F32 lbl_803D5278[];          // frame time
char* fn_8006687C(void*, Vec3f*, Vec3f*);  // target near point
}
static inline float Atan2(float y, float x, float z) {
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_803466D8[0];
        return -lbl_80406F68 * lbl_803466D8[0];
    }
    return fn_8018C24C(y, x);
}
static inline float Sane(float a) {
    if (a > lbl_803466DC[0] || !(a >= lbl_803466E0[0])) a = lbl_803466D4[0];
    return a;
}
static inline float WrapPi(float a) {
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}

// Script (ctrl, angle, rate): turn angle towards the target near the caller by at most
// rate * frame time; pass the new angle to ctrl (if any) and return it.
extern "C" void fn_800151BC(char* a, void* b) {
    int ctrl = fn_802AB650(a, b);
    float cur = fn_802AB6B8(a, b);
    float rate = fn_802AB6B8(a, b);
    char* self = F(char*, a, 0xc8);
    float dt = lbl_803D5278[0];
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f* pp = &p;
    Vec3f out;
    char* t = fn_8006687C(lbl_80404F64, pp, &out);
    if (t) {
        *pp = F(Vec3f, t, 0x34);
        Vec3f d = *pp - F(Vec3f, self, 0x34);
        float ang = Atan2(d.x, d.z, lbl_803466D4[0]);
        float target = WrapPi(Sane(ang));   // unused, as in the original
        float now = WrapPi(Sane(cur));      // unused, as in the original
        float diff = WrapPi(Sane(ang - cur));
        float step = rate * dt;
        float ad = fabsf(diff);
        float m = step;
        if (!(step <= ad)) m = ad;
        if (!(diff >= lbl_803466D4[0])) m = -m;
        cur += m;
        if (ctrl) fn_801E1964(ctrl, cur);
    }
    fn_802AB5A4(a, b, cur);
}
