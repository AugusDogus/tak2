#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
F32* fn_8000FBA0(F32* d, const F32* s);   // 4x4 matrix copy
void fn_802AD2A8(char*);
}

struct M4 { F32 m[16]; };

static inline void CopyM(F32* d, const F32* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
    d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
    d[8] = s[8]; d[9] = s[9]; d[10] = s[10]; d[11] = s[11];
    d[12] = s[12]; d[13] = s[13]; d[14] = s[14]; d[15] = s[15];
}

// Set an object's world matrix (+0x40) to inverse(parent-ish matrix at +0xd8) * a, optionally
// concatenated with the matrix of the object at +0xc0, then refresh it.
extern "C" void fn_802AEC24(char* o, const F32* a) {
    if (o == 0) return;
    const F32* pm = F(const F32*, o, 0xd8);
    M4 W;
    W.m[0] = pm[0] * a[0] + pm[4] * a[4] + pm[8] * a[8];
    W.m[1] = pm[0] * a[1] + pm[4] * a[5] + pm[8] * a[9];
    W.m[2] = pm[0] * a[2] + pm[4] * a[6] + pm[8] * a[10];
    W.m[3] = 0.0f;
    W.m[4] = pm[1] * a[0] + pm[5] * a[4] + pm[9] * a[8];
    W.m[5] = pm[1] * a[1] + pm[5] * a[5] + pm[9] * a[9];
    W.m[6] = pm[1] * a[2] + pm[5] * a[6] + pm[9] * a[10];
    W.m[7] = 0.0f;
    W.m[8] = pm[2] * a[0] + pm[6] * a[4] + pm[10] * a[8];
    W.m[9] = pm[2] * a[1] + pm[6] * a[5] + pm[10] * a[9];
    W.m[10] = pm[2] * a[2] + pm[6] * a[6] + pm[10] * a[10];
    W.m[11] = 0.0f;
    float t0 = pm[12] * pm[0] + pm[13] * pm[1] + pm[14] * pm[2];
    float t1 = pm[12] * pm[4] + pm[13] * pm[5] + pm[14] * pm[6];
    float t2 = pm[12] * pm[8] + pm[13] * pm[9] + pm[14] * pm[10];
    W.m[12] = a[12] - t0 * a[0] - t1 * a[4] - t2 * a[8];
    W.m[13] = a[13] - t0 * a[1] - t1 * a[5] - t2 * a[9];
    W.m[14] = a[14] - t0 * a[2] - t1 * a[6] - t2 * a[10];
    W.m[15] = 1.0f;
    M4 S = W;
    CopyM((F32*)(o + 0x40), S.m);
    if (F(char*, o, 0xc0)) {
        const F32* q = F(const F32*, F(char*, o, 0xc0), 0xd8);
        {
            float x = S.m[0], y = S.m[1], z = S.m[2];
            S.m[0] = x * q[0] + y * q[4] + z * q[8];
            S.m[1] = x * q[1] + y * q[5] + z * q[9];
            S.m[2] = x * q[2] + y * q[6] + z * q[10];
            S.m[3] = 0.0f;
        }
        {
            float x = S.m[4], y = S.m[5], z = S.m[6];
            S.m[4] = x * q[0] + y * q[4] + z * q[8];
            S.m[5] = x * q[1] + y * q[5] + z * q[9];
            S.m[6] = x * q[2] + y * q[6] + z * q[10];
            S.m[7] = 0.0f;
        }
        {
            float x = S.m[8], y = S.m[9], z = S.m[10];
            S.m[8] = x * q[0] + y * q[4] + z * q[8];
            S.m[9] = x * q[1] + y * q[5] + z * q[9];
            S.m[10] = x * q[2] + y * q[6] + z * q[10];
            S.m[11] = 0.0f;
        }
        {
            float x = S.m[12], y = S.m[13], z = S.m[14];
            S.m[12] = x * q[0] + y * q[4] + z * q[8] + q[12];
            S.m[13] = x * q[1] + y * q[5] + z * q[9] + q[13];
            S.m[14] = x * q[2] + y * q[6] + z * q[10] + q[14];
            S.m[15] = 1.0f;
        }
        fn_8000FBA0((F32*)(o + 0x40), S.m);
    }
    fn_802AD2A8(o);
}
