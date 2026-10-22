#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_803D5298;
extern char lbl_80405F88[];
extern const F32 lbl_803833A4[];
extern const F32 lbl_803833A8[];
extern const F32 lbl_803833AC[];
extern const F32 lbl_803833B0[];
float fn_801CDFCC(void*, float, float);
void fn_8000FBA0(F32*, F32*);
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
extern "C" void fn_80278D94(int unused, char* o)
{
    if (!lbl_803D5298)
        return;
    if (!(F(unsigned, o, 0x70) & 1))
        return;
    float K = lbl_803833A4[0];
    F(float, o, 0x60) = fn_801CDFCC(lbl_80405F88, K - F(float, o, 0x64), K);
    char* par = F(char*, o, 0xb4);
    if (par) {
        char* mm = F(char*, o, 0xb8);
        if (mm) {
            const F32* Mp = (const F32*)(F(char*, par, 0x80) + 0x10);
            float E[16];
            float D[16];
            Mul4(E, (const F32*)mm, Mp, lbl_803833A8[0], K);
            fn_8000FBA0(D, E);
            Vec3f v = F(Vec3f, o, 0x34);
            float x = v.y * D[4];
            x = v.x * D[0] + x;
            x = v.z * D[8] + x;
            float y = v.y * D[5];
            y = v.x * D[1] + y;
            y = v.z * D[9] + y;
            float z = v.y * D[6];
            z = v.x * D[2] + z;
            z = v.z * D[10] + z;
            x = x + D[12];
            y = y + D[13];
            z = z + D[14];
            Vec3f r(x + F(float, o, 0x40), y + F(float, o, 0x44), z + F(float, o, 0x48));
            F(Vec3f, o, 0x10) = r;
        } else {
            const F32* m = (const F32*)(par + 0x40);
            Vec3f v = F(Vec3f, o, 0x34);
            float x = v.y * m[3];
            x = v.x * m[0] + x;
            x = v.z * m[6] + x;
            float y = v.y * m[4];
            y = v.x * m[1] + y;
            y = v.z * m[7] + y;
            float z = v.y * m[5];
            z = v.x * m[2] + z;
            z = v.z * m[8] + z;
            Vec3f q(x + F(float, par, 0x34), y + F(float, par, 0x38), z + F(float, par, 0x3c));
            Vec3f r(q.x + F(float, o, 0x40), q.y + F(float, o, 0x44), q.z + F(float, o, 0x48));
            F(Vec3f, o, 0x10) = r;
        }
    }
    if (F(unsigned, o, 0x70) & 2) {
        float a = fn_801CDFCC(lbl_80405F88, lbl_803833AC[0], lbl_803833A4[0]);
        float b = fn_801CDFCC(lbl_80405F88, lbl_803833AC[0], lbl_803833A4[0]);
        float c = fn_801CDFCC(lbl_80405F88, lbl_803833AC[0], lbl_803833A4[0]);
        float s = F(float, o, 0x68);
        Vec3f v(a * s, b * s, c * s);
        Vec3f r(F(float, o, 0x1c) + v.x, F(float, o, 0x20) + v.y, F(float, o, 0x24) + v.z);
        F(Vec3f, o, 0x10) = r;
    } else if (F(unsigned, o, 0x70) & 4) {
        float a = fn_801CDFCC(lbl_80405F88, lbl_803833AC[0], lbl_803833A4[0]);
        float b = fn_801CDFCC(lbl_80405F88, lbl_803833AC[0], lbl_803833A4[0]);
        float c = fn_801CDFCC(lbl_80405F88, lbl_803833AC[0], lbl_803833A4[0]);
        float s = F(float, o, 0x6c) * lbl_803833B0[0];
        Vec3f v(a * s, b * s, c * s);
        Vec3f r(F(float, o, 0x1c) + v.x, F(float, o, 0x20) + v.y, F(float, o, 0x24) + v.z);
        F(Vec3f, o, 0x10) = r;
    }
}
