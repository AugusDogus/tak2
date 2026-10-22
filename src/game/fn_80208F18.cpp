#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a2=0
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern const F32 lbl_8037DC80[];
extern const F32 lbl_8037DC84[];
extern const F32 lbl_8037DC88[];
extern const F32 lbl_8037DC8C[];
extern const F32 lbl_8037DC90[];
extern const F32 lbl_80406F68[];
extern const F32 lbl_80406F6C[];
extern TypeId lbl_803C5D1C[];
extern S32 lbl_8040594C;
float fn_8018C24C(float, float);
void fn_80250BD4(void*, void*);
void fn_802E8418(int, void*, float, float);
void fn_8020D0D8(void*, void*);  // out a2=3
void fn_8020B34C(void*);
}
static inline float Atan2(float x, float z)
{
    float zero = lbl_8037DC80[0];
    if (z == zero) {
        if (x == zero)
            return zero;
        if (x > zero)
            return lbl_80406F68[0] * lbl_8037DC84[0];
        return -lbl_80406F68[0] * lbl_8037DC84[0];
    }
    return fn_8018C24C(x, z);
}
static inline float Norm(float a)
{
    if (a > lbl_8037DC88[0] || a < lbl_8037DC8C[0])
        a = lbl_8037DC80[0];
    float pi = lbl_80406F68[0];
    if (a < -pi) {
        do {
            a += lbl_80406F6C[0];
        } while (a < -pi);
    }
    if (a > pi) {
        do {
            a -= lbl_80406F6C[0];
        } while (a > pi);
    }
    return a;
}
extern "C" void fn_80208F18(char* o, char* tgt, char flag, float f)
{
    if (tgt) {
        F(char, o, 0x3bc) = flag;
        F(float, o, 0x3c0) = f;
        F(char*, o, 0x3b8) = tgt;
        Vec3f ta = F(Vec3f, tgt, 0x58);
        Vec3f ta2 = ta;
        float a1 = Atan2(ta2.x, ta2.z);
        Vec3f tb = F(Vec3f, o, 0x58);
        Vec3f tb2 = tb;
        float a2 = Atan2(tb2.x, tb2.z);
        float d = Norm(a2 - a1);
        F(float, o, 0x3d0) = d;
        float zero = lbl_8037DC80[0];
        F(float, o, 0x3d4) = zero;
        fn_80250BD4(o, tgt);
        if (F(int, o, 0x3f4))
            fn_802E8418(lbl_8040594C, F(void*, o, 0x3f4), zero, lbl_8037DC90[0]);
    } else {
        char* cur = F(char*, o, 0x3b8);
        if (cur) {
            if ((F(unsigned, cur, 0) & lbl_803C5D1C[0].mask) != lbl_803C5D1C[0].value) {
                char* v = o + 0x2a0;
                fn_8020D0D8(o + 0x40, v);
                float x = Norm(F(float, v, 0));
                float y = Norm(F(float, v, 4));
                float z = Norm(F(float, v, 8));
                F(float, o, 0x2a0) = x;
                F(float, v, 8) = z;
                F(float, v, 4) = y;
            }
        }
        F(int, o, 0x3b8) = 0;
        fn_80250BD4(o, 0);
        if (F(int, o, 0x3f4))
            fn_802E8418(lbl_8040594C, F(void*, o, 0x3f4), lbl_8037DC90[0], lbl_8037DC84[0]);
    }
    fn_8020B34C(o);
}
