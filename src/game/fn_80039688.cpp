#include "port/types.h"
// ppcdiff-run: PPC_RETFSEQ=fn_801C6F94=0.5/3.0/7.0 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x214=0x92600000,a1+0x21c=3,0x92600000=11,0x9260003c=17,0x92600078=18,a1+0x18=2,a1+0x54=0x92700000,0x92700028=0x92710000,0x92710080=0x92720000,a1+0x5c=0x3f800000,a1+0x60=0x40000000,a1+0x64=0x40400000
// ppcdiff-run: PPC_RETFSEQ=fn_801C6F94=2.0/3.0/7.0 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x214=0x92600000,a1+0x21c=3,0x92600000=11,0x9260003c=17,0x92600078=18,a1+0x18=2,a1+0x54=0x92700000,0x92700028=0x92710000,0x92710080=0x92720000,a1+0x5c=0x3f800000,a1+0x60=0x40000000,a1+0x64=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(void) lbl_80390E60[];            // curve kind -> evaluator data
extern const F32 lbl_8034BBD8[];      // 0.0
extern const F32 lbl_8034BBDC[];      // 1.0
float fn_801C6F94(void*, void*, float); // evaluate curve at t
void fn_8023BCA4(void*, int, F32*);   // bone matrix; out a3=16
}
struct Track {
    S32 kind;
    char curve[0x38];
};
static inline Vec3f& Pos(char* p) { return F(Vec3f, p, 0x68); }
static inline Vec4f& Rot(char* p) { return F(Vec4f, p, 0x74); }
static inline Vec3f& Scale(char* p) { return F(Vec3f, p, 0x84); }
static inline Vec3f Xform(const Vec3f& v, const F32* m) {
    return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                 v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                 v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}

// Evaluate the command's animation tracks at time t into position, rotation, scale, alpha
// (clamped to [0, 1]) and the other channels; an attached command (type 2) then follows its
// parent's bone.
extern "C" void fn_80039688(char* p, float t) {
    float lo = lbl_8034BBD8[0];
    float hi = lbl_8034BBDC[0];
    for (int i = 0; i < F(int, p, 0x21c); i++) {
        Track* tr = &F(Track*, p, 0x214)[i];
        float v = fn_801C6F94(tr->curve, lbl_80390E60[tr->kind], t);
        switch (F(Track*, p, 0x214)[i].kind) {
        case 1: Pos(p).x = v; break;
        case 2: Pos(p).y = v; break;
        case 3: Pos(p).z = v; break;
        case 4: Rot(p).x = v; break;
        case 5: Rot(p).y = v; break;
        case 6: Rot(p).z = v; break;
        case 7: Rot(p).w = v; break;
        case 8: Scale(p).x = v; break;
        case 9: Scale(p).y = v; break;
        case 10: Scale(p).z = v; break;
        case 11: {
            float a = lo;
            if (!(v <= lo)) a = v;
            float b = hi;
            if (!(a >= hi)) b = a;
            F(float, p, 0xb8) = b;
            break;
        }
        case 12: F(float, p, 0xbc) = v; break;
        case 13: F(float, p, 0xc0) = v; break;
        case 14: F(float, p, 0xc4) = v; break;
        case 17: F(float, p, 0xc8) = v; break;
        case 18: F(float, p, 0xcc) = v; break;
        case 19: F(float, p, 0xd0) = v; break;
        }
    }
    if (F(int, p, 0x18) == 2 && F(char*, p, 0x54)) {
        float m[16];
        fn_8023BCA4(F(void*, F(char*, p, 0x54), 0x28), F(unsigned char, p, 0x58), m);
        Vec3f a = Xform(F(Vec3f, p, 0x5c), m);
        F(Vec3f, p, 0x68) = Xform(a, (F32*)(F(char*, F(char*, F(char*, p, 0x54), 0x28), 0x80) + 0x10));
    }
}
