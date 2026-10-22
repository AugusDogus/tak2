// ppcdiff_c: frange=4
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_804055D0;
float fn_8018CF54(float);
int fn_800E9310(char*);
int fn_800E9350(char*);
int fn_800E93D0(char*, int);
}
struct World { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void s17(); };
static inline void CopyM(Mtx33* d, Mtx33* s) {
    d->m[0] = s->m[0]; d->m[1] = s->m[1]; d->m[2] = s->m[2];
    d->m[3] = s->m[3]; d->m[4] = s->m[4]; d->m[5] = s->m[5];
    d->m[6] = s->m[6]; d->m[7] = s->m[7]; d->m[8] = s->m[8];
}
#define ELEM(i, j) ((char*)p + 0x5cc + (i) * 0x1160 + (j) * 0x8ac)

// Set up the camera frustum block p from its extents (+0x43c..+0x44c), the half sizes and scale
// matrices, then the per-side plane tables of both views (0x1160 bytes each).
extern "C" void fn_800E37E8(char* p) {
    float a = F(F32, p, 0x43c), b = F(F32, p, 0x440), c = F(F32, p, 0x444), d = F(F32, p, 0x448), e = F(F32, p, 0x44c);
    PORT_TEMP0(Mtx33, I);
    I.m[0] = 1.0f; I.m[4] = 1.0f; I.m[8] = 1.0f;
    I.m[1] = 0.0f; I.m[2] = 0.0f; I.m[3] = 0.0f; I.m[5] = 0.0f; I.m[6] = 0.0f; I.m[7] = 0.0f;
    Vec3f w(0.0f, (e + d) * 0.5f, (b - c) * 0.5f);
    Vec3f h(a * 0.5f, (e - d) * 0.5f, (b + c) * 0.5f);
    Vec3f hn = Vec3f(-h.x, -h.y, -h.z);
    F(Vec3f, p, 0x13c) = hn;
    F(Vec3f, p, 0x148) = h;
    F(F32, p, 0x154) = F(Vec3f, p, 0x148).Length();
    F(Vec3f, p, 0x2dc) = w;
    CopyM(&F(Mtx33, p, 0x2e8), &I);
    ((World*)p)->s17();
    F(Vec3f, p, 0x1ec) = F(Vec3f, p, 0x474);
    CopyM(&F(Mtx33, p, 0x1f8), &I);
    ((World*)p)->s17();
    float s0 = F(F32, p, 0x480), s1 = F(F32, p, 0x484), s2 = F(F32, p, 0x488), s3 = F(F32, p, 0x48c);
    F(F32, p, 0x19c) = s0;
    F(F32, p, 0x1a4) = s1;
    F(F32, p, 0x1a0) = 1.0f / s0;
    F(F32, p, 0x1b4) = s2;
    F(F32, p, 0x1c4) = s3;
    F(F32, p, 0x1a8) = 0.0f; F(F32, p, 0x1ac) = 0.0f; F(F32, p, 0x1b0) = 0.0f; F(F32, p, 0x1b8) = 0.0f; F(F32, p, 0x1bc) = 0.0f; F(F32, p, 0x1c0) = 0.0f;
    F(F32, p, 0x1c8) = 1.0f / s1;
    F(F32, p, 0x1cc) = 0.0f; F(F32, p, 0x1d0) = 0.0f; F(F32, p, 0x1d4) = 0.0f; F(F32, p, 0x1dc) = 0.0f; F(F32, p, 0x1e0) = 0.0f; F(F32, p, 0x1e4) = 0.0f;
    F(F32, p, 0x1d8) = 1.0f / s2;
    F(F32, p, 0x1e8) = 1.0f / s3;
    F(S32, p, 0x424) = fn_800E9310(p + 0x438);
    F(S32, p, 0x428) = fn_800E9350(p + 0x438);
    for (int i = 0; i < 2; i++) {
        F32* g = (F32*)(p + 0x4dc + i * 0x40);
        for (int j = 0; j < 2; j++) {
            char* s = ELEM(i, j);
            float x0 = g[-6], x1 = g[-5], x2 = g[-4], x3 = g[-3], x4 = g[-2];
            F(F32, s, 0x14) = x2 * x0;
            F(F32, s, 0x20) = x3 * x1;
            F(F32, s, 0x1c) = x3 * x3 - x1 * x1;
            F(F32, s, 0x10) = x2 * x2 - x0 * x0;
            F(F32, s, 0x40) = x4;
            F(F32, s, 0xc) = x0 * x0;
            F(F32, s, 0x18) = x1 * x1;
            int r = fn_800E93D0(p + 0x438, i);
            F(F32, s, 0x24) = F(F32, p, 0x5c0 + i * 0x1160);
            F(F32, s, 0x28) = g[0];
            F(S32, s, 0x30) = r;
            F(F32, s, 0x2c) = 1.0f / g[-1];
        }
    }
    float A[2], B[2], C[2];
    for (int q = 0; q < 2; q++) {
        A[q] = F(F32, p, 0x5cc + q * 0x1160 + 0x68);
        B[q] = F(F32, p, 0x5cc + q * 0x1160 + 0x54) - F(F32, p, 0x1f4);
    }
    float hh = lbl_804055D0 * 0.5f;
    hh = F(F32, p, 0x480) * hh / (B[0] - B[1]);
    C[0] = (-B[1] * hh) / A[0];
    C[1] = (B[0] * hh) / A[1];
    for (int i = 0; i < 2; i++) {
        float n0 = -C[i] / F(F32, p, 0x4c4 + i * 0x40);
        float n1 = -F(F32, p, 0x450) / A[i];
        float n2 = (F(F32, p, 0x448) + 0.1f) / A[i];
        float mx = OLt(n1, n0) ? n0 : n1;
        for (int j = 0; j < 2; j++) {
            char* s = ELEM(i, j);
            F(F32, s, 0) = n0;
            F(F32, s, 4) = n2;
            F(F32, s, 8) = mx;
        }
    }
}
