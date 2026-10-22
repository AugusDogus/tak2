#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_801AFCF0(char*);
void fn_800ED93C(char*);
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
void fn_802AEC24(char*, F32*);   // in a2=16
extern F32 lbl_8035D96C[], lbl_8035D970[];
}
struct V3 { F32 x, y, z; };
struct M33 { F32 m[9]; };
struct M44 { F32 m[16]; };

static inline void Mul(M33& o, const F32* a, const F32* b) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            o.m[r * 3 + c] = a[r * 3 + 0] * b[0 * 3 + c] + a[r * 3 + 1] * b[1 * 3 + c] + a[r * 3 + 2] * b[2 * 3 + c];
        }
    }
}

// Vehicle wheel/leg pose update: for each of the 2 axles (records of 0x1160 bytes at o+0x5c0) and each of its 2 wheels
// (0x8ac bytes): rotation about z by the wheel angle (negated for the second wheel) times the wheel basis (+0xe50), the
// attachment basis (+0x624) and the body basis o[0x590]; the wheel position (offset vector scaled by radius, plus +0x618)
// relative to o+0x5b4 is mapped through the body basis, and the 4x4 pose goes to fn_802AEC24 together with the wheel object.
extern "C" void fn_800E5700(char* o) {
    F32* Mo = (F32*)(o + 0x590);
    fn_801AFCF0(o);
    float zero = lbl_8035D96C[0];
    for (int i = 0; i < 2; i++) {
        char* rec = o + i * 0x1160;
        for (int j = 0; j < 2; j++) {
            char* sub = rec + j * 0x8ac;
            fn_800ED93C(sub + 0x5c0 + 0xc);
            float ang;
            if (j == 0) ang = F(float, sub, 0x664);
            else ang = -F(float, sub, 0x664);
            float s = fn_8018D424(ang);
            float c = fn_8018D25C(ang);
            float one = lbl_8035D970[0];
            PORT_TEMP0(M33, R);
            R.m[2] = zero; R.m[5] = zero; R.m[8] = one;
            R.m[0] = c; R.m[1] = s; R.m[3] = -s; R.m[4] = c; R.m[6] = zero; R.m[7] = zero;
            PORT_TEMP0(V3, v);
            v = F(V3, sub, 0x630);
            float sc = F(float, rec, 0x5c0) + F(float, sub, 0x708);
            V3 v2;
            v2.x = v.x * sc; v2.y = v.y * sc; v2.z = v.z * sc;
            V3 v3;
            v3.x = v2.x + F(float, sub, 0x618); v3.y = v2.y + F(float, sub, 0x61c); v3.z = v2.z + F(float, sub, 0x620);
            v = v3;
            PORT_TEMP0(M33, S);
            Mul(S, R.m, (F32*)(sub + 0xe50));
            PORT_TEMP0(M33, T1);
            T1 = S;
            Mul(S, T1.m, (F32*)(sub + 0x624));
            PORT_TEMP0(M33, T2);
            T2 = S;
            Mul(S, T2.m, Mo);
            PORT_TEMP0(M33, T3);
            T3 = S;
            PORT_TEMP0(M44, W);
            W.m[0] = T3.m[0]; W.m[1] = T3.m[1]; W.m[2] = T3.m[2]; W.m[3] = zero;
            W.m[4] = T3.m[3]; W.m[5] = T3.m[4]; W.m[6] = T3.m[5]; W.m[7] = zero;
            W.m[8] = T3.m[6]; W.m[9] = T3.m[7]; W.m[10] = T3.m[8]; W.m[11] = zero;
            W.m[15] = one;
            V3 d;
            d.x = v.x - F(float, o, 0x5b4); d.y = v.y - F(float, o, 0x5b8); d.z = v.z - F(float, o, 0x5bc);
            V3 t;
            t.x = d.z * Mo[6] + (d.x * Mo[0] + d.y * Mo[3]);
            t.y = d.z * Mo[7] + (d.x * Mo[1] + d.y * Mo[4]);
            t.z = d.z * Mo[8] + (d.x * Mo[2] + d.y * Mo[5]);
            W.m[12] = t.x; W.m[13] = t.y; W.m[14] = t.z;
            fn_802AEC24(F(char*, o + 0x5c8, j * 0x8ac + i * 0x1160), W.m);
        }
    }
    if (F(int, o, 0x2bb8) != 0) F(int, o, 0x2bb8) = 0;
}
