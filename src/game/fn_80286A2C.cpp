#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80344EA0[];
extern char lbl_8037FE18[];
extern S32 lbl_80406FD8, lbl_80406FD4, lbl_80406FBC, lbl_80406FD0, lbl_80406FAC, lbl_80406FC0, lbl_80406FA4, lbl_80406FC4;
extern char lbl_803D620C[];
extern const F32 lbl_80383980[];
extern const F32 lbl_80383984[];
void fn_80251F14(void*);
int fn_802C3820(void*, void*, void*);  // in a2=17 out a3=35
char* fn_802523B0(void*, int);
void fn_8000FBA0(F32*, F32*);
int fn_8020E6CC(F32*, F32*);  // in a1=16 out a2=16
}
static inline void Rel(char* L)
{
    if (F(int, L, 0x70)) {
        char* P = F(char*, L, 0x18);
        int x74 = F(int, L, 0x74);
        float f78 = F(float, L, 0x78);
        if (F(int, P, 0x30)) {
            if (F(char*, P, 0x2c) == L) {
                int m = lbl_80406FD8;
                F(int, P, 0x2c) = x74;
                int k = F(int, P, 0x1c) & m;
                if (k == 0x20)
                    F(float, P, 0x20) = f78;
                else if (k == 0x10)
                    F(float, P, 0x24) = f78;
                else if (k == 0x30)
                    F(float, P, 0x28) = f78;
            }
        }
    }
}
static inline void Mul4(F32* C, const F32* X, const F32* Y, float zero, float one)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float t = X[r * 4 + 1] * Y[4 + c];
            t = X[r * 4] * Y[c] + t;
            C[r * 4 + c] = X[r * 4 + 2] * Y[8 + c] + t;
        }
        C[r * 4 + 3] = zero;
    }
    for (int c = 0; c < 3; c++) {
        float t = X[13] * Y[4 + c];
        t = X[12] * Y[c] + t;
        t = X[14] * Y[8 + c] + t;
        C[12 + c] = t + Y[12 + c];
    }
    C[15] = one;
}
extern "C" int fn_80286A2C(char* o, Vec3f* a, Vec3f* b, char* out)
{
    char* list = F(char*, o, 0x160);
    if (!list)
        return 0;
    if (F(int, o, 0x16c) == 0)
        fn_80251F14(o);
    int Lw[40];
    char* L = (char*)Lw;
    float zero = lbl_80383980[0];
    float one = lbl_80383984[0];
    F(char*, L, 0x10) = lbl_80344EA0;
    F(int, L, 0) = 0;
    F(int, L, 0x14) = 1;
    F(int, L, 0x18) = 0;
    F(int, L, 0x1c) = 0;
    F(int, L, 0x70) = 0;
    F(int, L, 0x20) = 0;
    F(char*, L, 0x10) = lbl_8037FE18;
    int ctx[20];
    F(int, ctx, 0) = 1;
    F(float, ctx, 4) = zero;
    F(float, ctx, 8) = zero;
    F(float, ctx, 0xc) = zero;
    F(float, ctx, 0x10) = one;
    F(float, ctx, 0x14) = zero;
    F(float, ctx, 0x18) = zero;
    F(int, ctx, 0x30) = 0;
    F(int, ctx, 0x1c) = 0;
    F(Vec3f, lbl_803D620C, 0) = *a;
    F(Vec3f, lbl_803D620C, 0xc) = *b;
    int m = F(int, ctx, 0x1c);
    m = (m & ~lbl_80406FD4) | (lbl_80406FBC & lbl_80406FD4);
    F(float, ctx, 0x20) = zero;
    m = (m & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
    m = (m & ~lbl_80406FD8) | (lbl_80406FC0 & lbl_80406FD8);
    m = (m & ~lbl_80406FD0) | (lbl_80406FA4 & lbl_80406FD0);
    m = (m & ~lbl_80406FD8) | (lbl_80406FC4 & lbl_80406FD8);
    F(Vec3f, ctx, 4) = *a;
    F(Vec3f, ctx, 0x10) = *b;
    F(int, ctx, 0x1c) = m;
    F(float, ctx, 0x24) = one;
    int idx = fn_802C3820(list, ctx, L);
    if (idx < 0) {
        F(char*, L, 0x10) = lbl_8037FE18;
        Rel(L);
        F(char*, L, 0x10) = lbl_80344EA0;
        return 0;
    }
    Vec3f hp = F(Vec3f, L, 0x7c);
    F(Vec3f, out, 0x10) = hp;
    char* n = fn_802523B0(o, idx);
    F(char*, out, 0x34) = n;
    const F32* M = (const F32*)(F(char*, o, 0x80) + 0x10);
    float E[16];
    float D[16];
    Mul4(E, (const F32*)n, M, zero, one);
    fn_8000FBA0(D, E);
    if (fn_8020E6CC(D, E)) {
        for (int i = 0; i < 16; i++)
            D[i] = E[i];
    }
    Vec3f v = F(Vec3f, out, 0x10);
    volatile float tx = v.y * D[4];
    float x = v.x * D[0] + tx;
    x = v.z * D[8] + x;
    volatile float ty = v.y * D[5];
    float y = v.x * D[1] + ty;
    y = v.z * D[9] + y;
    volatile float tz = v.y * D[6];
    float z = v.x * D[2] + tz;
    z = v.z * D[10] + z;
    Vec3f W(x + D[12], y + D[13], z + D[14]);
    F(Vec3f, out, 0x1c) = W;
    F(char*, L, 0x10) = lbl_8037FE18;
    Rel(L);
    F(char*, L, 0x10) = lbl_80344EA0;
    return 1;
}
