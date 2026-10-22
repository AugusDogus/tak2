// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-plain: off random inputs alias the world, the config and the body object
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern float lbl_80389BDC[], lbl_80389BE0[], lbl_80389BE4[];
extern float lbl_80406F88;
int fn_802DDA8C(char*, char*);
void* fn_801BB8D8(int);
char* fn_802E0784(void*);
char* fn_802E631C(void*);
int fn_802DF2E0(char*, char*, char*);
int fn_80307FE8(char*, char*, char*, ...);
int fn_802E0DF4(char*, int, int, float, float, int, int, int, int, int, char*);
int fn_802DF6A0(char*, char*, char*);
float fn_8018D424(float);   // sin
float fn_8018D25C(float);   // cos
void fn_8000FBA0(void* dst, void* src);   // in a2=16
void fn_802E1AA0(char*, float*);          // in a2=16
int fn_802DF3BC(char*, char*, char*);
int fn_802DF448(char*, char*, char*);
int fn_802DF510(char*, char*, char*);
int fn_802DF544(char*, char*, char*);
void fn_802DF724(char*, char*, char*);
void fn_802E0290(char*, char*, char*);
}
struct Dtor0 { virtual ~Dtor0(); };

// Product of two 4x4 affine matrices (rows of 4 floats): middle term first, then first and third fused; the translation row adds B's.
template <class O, class T, class U> static inline void Mul4(O* out, const T* A, const U* B) {   // local floats or guest-stack F32 cells
    for (int i = 0; i < 4; i++) {
        const T* a = A + i * 4;
        for (int j = 0; j < 3; j++) {
            float t = a[1] * B[4 + j];
            t = a[0] * B[j] + t;
            t = a[2] * B[8 + j] + t;
            out[i * 4 + j] = (i == 3) ? t + B[12 + j] : t;
        }
        out[i * 4 + 3] = (i == 3) ? lbl_80389BDC[0] : lbl_80389BE0[0];
    }
}

// Create and place a rigid body object from a config block (cfg): kind from fn_802DDA8C, allocate (0x3b8 or 0x3c0 bytes), fill from the
// config, build its world matrix from the Euler angles cfg+0xc/0x10/0x14 (X, Y, Z product) and position cfg+0..8, then run the
// per-kind setup checks. Returns the object, or 0 (destroying it) when any step fails.
extern "C" char* fn_802DDAD0(char* world, char* cfg, int flag) {
    int k = fn_802DDA8C(world, cfg);
    if (k == 0) return 0;
    char* obj;
    if (k != 2) obj = fn_802E0784(fn_801BB8D8(0x3b8));
    else obj = fn_802E631C(fn_801BB8D8(0x3c0));
    if (obj == 0) return 0;
    if (flag != 0) F(int, obj, 0x44) = F(int, cfg, 0x748);
    int ok = fn_802DF2E0(world, obj, cfg);
    int built = 0;
    if (ok) {
        if (flag == 0) F(int, obj, 0x44) = F(int, cfg, 0x748);
        char tmp[0x40];
        fn_80307FE8(tmp, world, cfg + 0x90);
        ok = fn_802E0DF4(obj, F(int, cfg, 0x58), F(int, cfg, 0x5c), F(float, cfg, 0x60), F(float, cfg, 0x64),
                         F(int, cfg, 0x78), F(int, cfg, 0x7c), F(int, cfg, 0x88), F(int, cfg, 0x80), F(int, cfg, 0x84), tmp);
        if (ok) {
            if (k != 2) {
                float one = lbl_80389BDC[0], zero = lbl_80389BE0[0];
                float Rx[16];
                float Ry[16];
                float Rz[16];
                float s;
                float c;
                float a = F(float, cfg, 0xc) * lbl_80406F88;
                s = fn_8018D424(a); c = fn_8018D25C(a);
                float t0[16] = { one, zero, zero, zero, zero, c, s, zero, zero, -s, c, zero, zero, zero, zero, one };
                for (int i = 0; i < 16; i++) Rx[i] = t0[i];
                a = F(float, cfg, 0x10) * lbl_80406F88;
                s = fn_8018D424(a); c = fn_8018D25C(a);
                float t1[16] = { c, zero, -s, zero, zero, one, zero, zero, s, zero, c, zero, zero, zero, zero, one };
                for (int i = 0; i < 16; i++) Ry[i] = t1[i];
                a = F(float, cfg, 0x14) * lbl_80406F88;
                s = fn_8018D424(a); c = fn_8018D25C(a);
                float t2[16] = { c, s, zero, zero, -s, c, zero, zero, zero, zero, one, zero, zero, zero, zero, one };
                for (int i = 0; i < 16; i++) Rz[i] = t2[i];
                float P1[16];
                float T1[16];
                float P2[16];
                float Rm[16];
                float Tm[16];
                float P3[16];
                Mul4(P1, Rx, Ry);
                fn_8000FBA0(T1, P1);
                Mul4(P2, Rz, T1);
                fn_8000FBA0(Rm, P2);
                float tt[16] = { one, zero, zero, zero, zero, one, zero, zero, zero, zero, one, zero,
                                 F(float, cfg, 0), F(float, cfg, 4), F(float, cfg, 8), one };
                for (int i = 0; i < 16; i++) Tm[i] = tt[i];
                Mul4(P3, Rm, Tm);
                fn_8000FBA0(Rm, P3);
                fn_802E1AA0(obj, Rm);
                built = 1;
            } else {
                built = fn_802DF6A0(world, obj, cfg) != 0;
            }
        }
    }
    if (!(ok && built)) {
        delete (Dtor0*)obj;
        return 0;
    }
    char* p = F(char*, obj, 0x8c);
    float f13 = F(float, p, 0x64);
    if (!OGe(__builtin_fabsf(F(float, p, 0x70) - f13), lbl_80389BE4[0])) F(float, p, 0x70) = f13 + lbl_80389BE4[0];
    if (fn_802DF3BC(world, obj, cfg) && fn_802DF448(world, obj, cfg) && fn_802DF510(world, obj, cfg) && fn_802DF544(world, obj, cfg)) {
        if (F(int, cfg, 0x8c) != 0 && F(int, cfg, 0x88) != 0) fn_802DF724(world, obj, cfg);
        if (F(int, cfg, 0xd0) != 0 && F(int, cfg, 0xc4) != 0) fn_802E0290(world, obj, cfg);
        return obj;
    }
    delete (Dtor0*)obj;
    return 0;
}
