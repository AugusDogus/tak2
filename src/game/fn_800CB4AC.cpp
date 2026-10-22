// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=0 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1301,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=1 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1301,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=0 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1302,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=1 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1302,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=0 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1300,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=1 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1300,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_8035CB24[]; }
#define VEC_ONE lbl_8035CB24[0]
#include "math/vec.h"
extern "C" {
extern float lbl_803D527C[];
extern float lbl_803D525C[];
extern float lbl_80406F6C;   // 2 pi
extern int lbl_80405F88;     // random generator state
float fn_801CDFCC(int* seed, float lo, float hi);
float fn_8018D424(float);
float fn_8018D25C(float);
unsigned fn_802AFFB4(char*);
void fn_801E8AE8(char*, float);
void fn_800B6A34(char*, int);
int fn_8023B8C8(char*, int, int, int, int);
void fn_800B6808(char*, int);
void fn_800B65C8(char*, int);
int fn_800939CC(char*, int);
void fn_80093A50(char*, Vec3f*, int, float);
int fn_800D4CD4(char*, Vec3f*);
}

// Spawner/attack state machine (p+0x934: 0 init, 1 spray of effects, 3 move to the marker, 5 finish).
extern "C" void fn_800CB4AC(char* p) {
    if (F(int, p, 0x960) != 0) return;
    switch (F(int, p, 0x934)) {
    case 0:
        F(int, p, 0xa20) = 0;
        fn_801E8AE8(p, 0.0f);
        if (F(int, F(char*, F(char*, p, 0x908), 0x5bf8), 0x1b8) != 0xc) fn_800B6A34(p, 2);
        fn_8023B8C8(p, 0x400, 1, 0, 0);
        fn_800B6808(p, 1);
        F(int, p, 0x77c) = 0;
        F(float, p, 0x968) = 0.0f;
        F(int, p, 0x960) = 1;
        F(int, p, 0x944) = 0;
        F(float, p, 0x964) = lbl_803D527C[0];
        break;
    case 1:
        if (fn_802AFFB4(F(char*, p, 0x80) + 0x108) <= 0x31) {
            float* clk = lbl_803D525C;
            if (clk[8] <= F(float, p, 0x968)) return;
            float zero = 0.0f;
            F(int, p, 0xa28) = 1;
            F(float, p, 0xa34) = zero;
            F(int, p, 0xa24) = 1;
            F(float, p, 0xa30) = F(float, p, 0x91c);
            fn_800939CC(p, 0x4b);
            float a = fn_801CDFCC(&lbl_80405F88, -0.5f, 0.5f);
            float b = fn_801CDFCC(&lbl_80405F88, -0.25f, 0.5f);
            b = b + 1.0f;
            float c = fn_801CDFCC(&lbl_80405F88, -2.0f, zero);
            Vec3f v = Vec3f(a, b, c);
            Vec3f t = v * F(Mtx33, p, 0x40);
            v = t;
            t = v + F(Vec3f, p, 0x90c);
            v = t;
            fn_80093A50(p, &v, 0, 7.0f);
            F(float, p, 0x968) = clk[8] + 0.15f;
            if (F(int, p, 0x944) != 0) {
                F(int, p, 0x944) = 0;
                F(int, p, 0x77c) = 0;
            } else {
                F(int, p, 0x944) = 1;
                F(int, p, 0x77c) = 1;
            }
        } else {
            float t = F(float, p, 0x948) + 0.4f;
            float zero = 0.0f;
            F(float, p, 0x948) = t;
            if (t >= zero) {
                F(float, p, 0x948) = -1.0f;
                fn_800B6808(p, 5);
                break;
            }
            Vec3f v = Vec3f(zero, zero, 2.2f);
            float r = fn_801CDFCC(&lbl_80405F88, zero, lbl_80406F6C);
            float s = fn_8018D424(r);
            float cs = fn_8018D25C(r);
            Vec3f w = Vec3f(v.x * cs + v.z * s, v.y, v.x * -s + v.z * cs);
            v = w;
            w = v + F(Vec3f, p, 0xa90);
            F(Vec3f, p, 0x978) = w;
            fn_8023B8C8(p, 0x1300, 0, 0, 0);
            fn_800B6808(p, 3);
            F(int, p, 0x960) = 1;
            F(float, p, 0x964) = lbl_803D527C[0];
        }
        break;
    case 3: {
        F(float, p, 0xa30) = F(float, p, 0x91c);
        F(int, p, 0xa24) = 1;
        F(float, p, 0xa2c) = 0.0f;
        if (F(short, F(char*, F(char*, p, 0x80), 0xf0), 0xa) == 0x1301) {
            Vec3f d = F(Vec3f, p, 0x978) - F(Vec3f, p, 0x34);
            Vec3f v = d;
            v.y = 0.0f;
            v.Normalize();
            v = v + v;
            F(Vec3f, p, 0x64) = v;
        }
        if (F(short, F(char*, F(char*, p, 0x80), 0xf0), 0xa) == 0x1302) {
            fn_800B6808(p, 0);
            break;
        }
        Vec3f t = F(Vec3f, p, 0x978);
        if (fn_800D4CD4(p, &t) != 0) {
            Vec3f v = Vec3f(0.0f, 0.0f, 0.0f);
            F(Vec3f, p, 0x64) = v;
            fn_800B6808(p, 0);
        }
        break;
    }
    case 5:
        F(int, p, 0x944) = 0;
        fn_800B65C8(p, 2);
        break;
    default:
        break;
    }
}
