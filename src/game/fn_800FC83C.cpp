// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x80404F64=0x92000000,0x920003a0=0x92010000,0x920003dc=0x92300000,0x920003e4=1,0x9210032c=0,a1+0x13c=1,a1+0x100=0x447a0000,a1+0xe8=0x3e800000,a1+0x14=0,0x92010004=1
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x80404F64=0x92000000,0x920003a0=0x92010000,0x920003dc=0x92300000,0x920003e4=1,0x9210032c=4,a1+0x13c=1,a1+0x100=0x447a0000,a1+0xe8=0x3e800000,a1+0x14=0x40,a1+0xb4=0,0x92010004=1 PPC_AFTER=fn_800F65B0:a4+0=0
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x80404F64=0x92000000,0x920003a0=0x92010000,0x920003dc=0x92300000,0x920003e4=1,0x9210032c=4,a1+0x13c=1,a1+0x100=0x447a0000,a1+0xe8=0x3e800000,a1+0x14=0,a1+0xb4=0,0x92010004=1 PPC_AFTER=fn_800F65B0:a4+0=0
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x80404F64=0x92000000,0x920003a0=0x92010000,0x920003dc=0x92300000,0x920003e4=1,0x9210032c=1,a1+0x13c=0,a1+0xe8=0x3f800000,a1+0xf0=0x41f00000,a1+0xf4=0x42c80000,a1+0x14=0,a1+0xb4=0,0x92010004=0x28,0x92305bdc=1
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x80404F64=0x92000000,0x920003a0=0x92010000,0x920003dc=0x92300000,0x920003e4=1,0x9210032c=1,a1+0x13c=0,a1+0xe8=0x3f800000,a1+0xf0=0x41200000,a1+0xf4=0x42c80000,a1+0xec=0x447a0000,a1+0x14=0,a1+0xb4=0,0x92010004=0x28,0x92305bdc=0 PPC_ARGS=f1=1.0,f2=1.0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff_c: frange=4 zeroish=fn_800F65B0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#define VEC_ONE 1.0f
#include "math/vec.h"
struct TypeId2 { S32 val; S32 mask; };
extern "C" {
extern TypeId2 lbl_803C5D1C[];
extern GP(char) lbl_80404F64;
void fn_800F65B0(char*, int, int, S32*);
void fn_800FED0C(char*, int);
void fn_800FED44(char*, float);
float fn_8018CF54(float);
}
struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline bool IsS(int id, TypeId2* t) { return (id & t->mask) == t->val; }

// Camera follow speed update: move the camera p toward `out` along the current direction, with speed
// state p+0xf0 (acceleration p+0xec, limit p+0xf4); `out` is replaced by the stepped position.
extern "C" void fn_800FC83C(char* p, Vec3f* out, float a, float b) {
    char* o = F(GP(char), p, 0x10);
    int m = F(S32, o, 0x32c);
    F(S32, p, 0x140) = 0;
    fn_800F65B0(p, m, F(S32, o + 0x40c, m * 4), (S32*)(p + 0x140));
    Vec3f Dc;
    Vec3f n;
    Dc = *out - F(Vec3f, p, 0x30);
    n = Dc;
    float len = fn_8018CF54((n * n).Ref().Sum());
    if (!IsZero(len, 1.0f)) n *= VEC_ONE / len;
    Vec3f C2 = F(Vec3f, F(GP(char), p, 0x10), 0x64);
    float f31 = F(F32, p, 0xe8);
    float dist = fn_8018CF54((Dc * Dc).Ref().Sum());
    int w = 0;
    if (F(S32, p, 0x13c) != 0 && m == 0xb) {
        char* t = F(GP(char), F(GP(char), p, 0x10) + 0x40c, F(S32, F(GP(char), p, 0x10), 0x32c) * 4);
        char* q = F(GP(char), t, 0x2828);
        if (q != 0 && IsS(F(S32, q, 0), lbl_803C5D1C)) w = (F(S32, q, 0x1fc) == 10);
    }
    int skip = 1;
    if (dist < fabsf(F(F32, p, 0x100)) && f31 < 0.5f && !(F(U32, p, 0x14) & 0xa0200)
        && !(m == 4 && F(S32, p, 0x140) == 0) && m != 6 && m != 2 && m != 5 && F(S32, p, 0x13c) != 0 && w == 0) {
        fn_800FED0C(p, 1);
        skip = 0;
    }
    if (skip) {
        if (!(F(U32, p, 0xb4) & 4) || (F(U32, p, 0x14) & 0x200)) {
            if (F(F32, p, 0xf0) < F(F32, p, 0xf4)) F(F32, p, 0xf0) = a * F(F32, p, 0xec) + F(F32, p, 0xf0);
            if (m == 4 && F(S32, p, 0x140) == 0) {
                if (F(U32, p, 0x14) & 0x180040) {
                    fn_800FED0C(p, 1);
                    fn_800FED44(p, 6.0f);
                } else {
                    fn_800FED44(p, 35.0f);
                }
            } else {
                if (f31 < 29.0f && F(F32, p, 0xf0) >= 29.0f) F(F32, p, 0xf0) = 29.0f;
                if (F(F32, p, 0xf0) > F(F32, p, 0xf4)) F(F32, p, 0xf0) = F(F32, p, 0xf4);
            }
        }
    }
    if (f31 < F(F32, p, 0xf4) && fabsf(F(F32, p, 0xcc)) < fabsf(F(F32, p, 0x100)) && n.y < 0.8f) {
        f31 = F(F32, p, 0xf0);
    } else {
        f31 = F(F32, p, 0xf0) + F(F32, p, 0xf0);
    }
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x28) {
        char* pl = ((PGlobals*)lbl_80404F64)->Get(0);
        if (F(S32, pl, 0x5bdc) != 0) f31 = f31 * 10.0f;
    }
    f31 = f31 * (b * a);
    Vec3f v = Vec3f(n.x * f31, n.y * f31, n.z * f31);
    if (dist > fn_8018CF54((v * v).Ref().Sum())) {
        Vec3f st = n * f31;
        *out = F(Vec3f, p, 0x30) + st;
    }
}
