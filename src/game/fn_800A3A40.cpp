#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
void fn_801C9980(char*, F32*, int, float);   // spline sample: curve, out pos, 0, parameter
void fn_8000FBA0(F32*, const F32*);   // 16-word copy
extern F32 lbl_803C6E88[];    // [2][20] keyframe time tables
extern F32 lbl_803BF73C[];    // 4 camera roll angles
extern S32 lbl_80405B90;      // guard for lbl_803BF73C
extern F32 lbl_80406F88[];
extern F32 lbl_8035A5A8[], lbl_8035A5AC[], lbl_8035A5B0[], lbl_8035A5B4[];
extern F32 lbl_8035A5B8[], lbl_8035A5BC[], lbl_8035A5C0[];
}
struct V3 { F32 x, y, z; };
struct M44 { F32 m[16]; };

// Camera path update: samples the position spline (p+0x448 + side*0x90) and the look-at offset track (pointer p+0x57c) at
// parameter t = p+0x40c, builds the camera matrix at p+0x594 (identity with a lift, rolled by the table angle, then translated).
extern "C" void fn_800A3A40(char* p) {
    int side = (F(unsigned, p, 0x768) & 0x20000000) == 0;
    float t = F(float, p, 0x40c);
    PORT_TEMP0(V3, pos);
    {
        int n = F(int, p, 0x440);
        int idx = (int)(t * (float)n);
        if (idx >= n) {
            pos = F(V3, p, 0x46c + side * 0x90);
        } else {
            float a = (float)idx / (float)n;
            float b = (float)(idx + 1) / (float)n;
            float u = (t - a) / (b - a);
            float lo = lbl_803C6E88[side * 20 + idx];
            float hi = lbl_803C6E88[side * 20 + idx + 1];
            fn_801C9980(p + side * 0x90 + 0x448, &pos.x, 0, u * (hi - lo) + lo);
        }
    }
    {
        int n = F(int, p, 0x590);
        int idx = (int)(t * (float)n);
        char* base = F(char*, p, 0x57c) + side * 0xc0;
        if (idx >= n - 1) {
            V3 e = F(V3, base + n * 0xc, 0x47c);
            V3 r;
            r.x = pos.x + e.x; r.y = pos.y + e.y; r.z = pos.z + e.z;
            pos = r;
        } else {
            V3 e0 = F(V3, base + idx * 0xc, 0x488);
            V3 e1 = F(V3, base + idx * 0xc, 0x494);
            float a = (float)idx / (float)n;
            float b = (float)(idx + 1) / (float)n;
            float u = (t - a) / (b - a);
            V3 d;
            d.x = e1.x - e0.x; d.y = e1.y - e0.y; d.z = e1.z - e0.z;
            V3 q;
            q.x = e0.x + d.x * u; q.y = e0.y + d.y * u; q.z = e0.z + d.z * u;
            V3 r;
            r.x = pos.x + q.x; r.y = pos.y + q.y; r.z = pos.z + q.z;
            pos = r;
        }
    }
    if (lbl_80405B90 == 0) {
        float s = lbl_80406F88[0];
        PORT_TEMP0(M44, tmp);
        tmp.m[0] = s * lbl_8035A5A8[0];
        tmp.m[1] = s * lbl_8035A5AC[0];
        tmp.m[3] = s * lbl_8035A5B4[0];
        tmp.m[2] = s * lbl_8035A5B0[0];
        lbl_803BF73C[0] = tmp.m[0];
        lbl_803BF73C[1] = tmp.m[1];
        lbl_803BF73C[2] = tmp.m[2];
        lbl_803BF73C[3] = tmp.m[3];
        lbl_80405B90 = 1;
    }
    float one = lbl_8035A5C0[0];
    float zero = lbl_8035A5B8[0];
    F32* O = (F32*)(p + 0x594);
    O[0] = one;
    O[13] = lbl_8035A5BC[0];
    O[1] = zero; O[2] = zero; O[3] = zero; O[4] = zero; O[5] = one; O[6] = zero; O[7] = zero;
    O[8] = zero; O[9] = zero; O[10] = one; O[11] = zero; O[12] = zero; O[14] = zero; O[15] = one;
    float ang = lbl_803BF73C[side + F(int, p, 0x578) * 2];
    float sn = fn_8018D424(ang);
    float cs = fn_8018D25C(ang);
    PORT_TEMP0(M44, R);
    R.m[0] = cs; R.m[4] = -sn; R.m[5] = cs; R.m[1] = sn; R.m[15] = one;
    R.m[2] = zero; R.m[3] = zero; R.m[6] = zero; R.m[7] = zero; R.m[8] = zero; R.m[9] = zero;
    R.m[10] = one; R.m[11] = zero; R.m[12] = zero; R.m[13] = zero; R.m[14] = zero;
    PORT_TEMP0(M44, T1);
    for (int r = 0; r < 4; r++) {
        F32* o = O + r * 4;
        F32* t1 = T1.m + r * 4;
        t1[0] = o[0] * R.m[0] + o[1] * R.m[4];
        t1[1] = o[0] * R.m[1] + o[1] * R.m[5];
        t1[2] = o[2];
        t1[3] = (r == 3) ? one : zero;
    }
    fn_8000FBA0(O, T1.m);
    PORT_TEMP0(M44, M);
    for (int i = 0; i < 16; i++) M.m[i] = zero;
    M.m[0] = one; M.m[5] = one; M.m[10] = one; M.m[15] = one;
    M.m[12] = pos.x; M.m[13] = pos.y; M.m[14] = pos.z;
    PORT_TEMP0(M44, T2);
    for (int r = 0; r < 3; r++) {
        F32* o = O + r * 4;
        F32* t2 = T2.m + r * 4;
        t2[0] = o[1] * M.m[4] + o[0] + o[2] * M.m[8];
        t2[1] = o[1] * M.m[5] + o[0] * M.m[1] + o[2] * M.m[9];
        t2[2] = o[1] * M.m[6] + o[0] * M.m[2] + o[2] * M.m[10];
        t2[3] = zero;
    }
    {
        F32* o = O + 12;
        F32* t2 = T2.m + 12;
        t2[0] = (o[2] * M.m[8] + (o[1] * M.m[4] + o[0])) + M.m[12];
        t2[1] = (o[2] * M.m[9] + (o[0] * M.m[1] + o[1] * M.m[5])) + M.m[13];
        t2[2] = (o[2] * M.m[10] + (o[0] * M.m[2] + o[1] * M.m[6])) + M.m[14];
        t2[3] = one;
    }
    fn_8000FBA0(O, T2.m);
}
