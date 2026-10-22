#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff_c: frange=3
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F70;   // pi, 2 pi, pi / 2
extern F32 lbl_80406F88;                              // degrees -> radians
extern GP(char) lbl_80404F64;
extern Mtx33 lbl_803D60B8;
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
float fn_8018CF54(float);
void fn_8010F210(char*, F32*, F32*);   // out a2=1 a3=1
}
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Bend the path point of the camera rail: swing the segment at the current index towards the pull
// direction (angle from the first point), scaled by how far inside the 25 degree cone it is.
extern "C" void fn_80145E04(char* p) {
    if (F(int, p, 8) == 0) return;
    char* o = F(char*, p, 0xc);
    char* P = F(char*, o, 0x7c);
    int idx = F(short, o, 0x64);
    Vec3f A = F(Vec3f, F(char*, P, 0x418), 0x28);
    Vec3f B = F(Vec3f, F(char*, P, 0x418) + idx * 0x34, 0x28);
    Vec3f d = A - B;
    float len = fn_8018CF54(d.x * d.x + d.z * d.z);
    float ang = Atan2(len, d.y);
    float thr = lbl_80406F88 * 25.0f;
    if (!(ang < thr)) return;
    float t = ang / thr;
    char* P2 = F(char*, F(char*, p, 0xc), 0x7c) + 0x40c;
    int idx2 = F(short, F(char*, p, 0xc), 0x64);
    float s = (1.0f - t) * 160.0f;
    Vec3f T;
    Vec3f tmp;
    if (IsZero(F(float, P2, 0x6c), 1.0f)) {
        T = F(Vec3f, F(char*, P2, 0x3c) + idx2 * 0x6c, 0x24);
    } else {
        float inv = 1.0f / F(float, P2, 0x6c);
        tmp = F(Vec3f, F(char*, P2, 0xc) + idx2 * 0x34, 0x28) - F(Vec3f, F(char*, P2, 0x3c) + idx2 * 0x6c, 0x18);
        T = tmp * inv;
    }
    char* o2 = F(char*, p, 0xc);
    char* P3 = F(char*, o2, 0x7c);
    float a;
    if (F(int, P3, 0x614) != 0) {
        char* g = F(char*, p, 0);
        float dd = fabsf(F(float, g, 0x36c) - F(float, P3, 0x618));
        float h = lbl_80406F70 * 3.0f;
        if (dd > h) dd = lbl_80406F6C - dd;
        else if (dd > lbl_80406F68) dd = dd - lbl_80406F68;
        else if (dd > lbl_80406F70) dd = lbl_80406F6C - dd;
        if (dd >= F(float, o2, 0x5c)) a = F(float, g, 0x36c);
        else a = F(float, F(char*, o2, 0x7c), 0x618);
    } else {
        float s80;
        float s84;
        fn_8010F210(F(char*, p, 0), &s80, &s84);
        if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) == 0x1c) a = s80 * lbl_80406F70;
        else a = F(float, F(char*, p, 0), 0x36c);
    }
    float sn = fn_8018D424(a);
    float cs = fn_8018D25C(a);
    Vec3f R = Vec3f(sn, 0.0f, cs);
    Vec3f W = Vec3f(R.x * s, R.y * s, R.z * s);
    if (!((W * T).Ref().Sum() >= 0.0f)) W = Vec3f(-W.x, -W.y, -W.z);
    Vec3f Rg = R * lbl_803D60B8;
    float dot = (Rg.x * T.x + Rg.z * T.z) * 0.8f;
    Vec3f V = Rg * dot;
    W = W - V;
    char* o3 = F(char*, p, 0xc);
    char* Pn = F(char*, F(char*, o3, 0x7c), 0x448) + F(short, o3, 0x64) * 0x6c;
    Vec3f W2 = W + F(Vec3f, Pn, 0x48);
    W = W2;
    F(Vec3f, F(char*, F(char*, F(char*, p, 0xc), 0x7c), 0x448) + F(short, F(char*, p, 0xc), 0x64) * 0x6c, 0x48) = W;
}
