// ppcdiff-run: PPC_RET=fn_80202138=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8035B494[], lbl_8035B49C[], lbl_8035B4AC[], lbl_8035B4BC[], lbl_8035B4C4[], lbl_8035B4DC[], lbl_8035B4EC[], lbl_8035B500[], lbl_8035B50C[], lbl_8035B520[], lbl_8035B52C[], lbl_80355340[], lbl_8035B53C[], lbl_8035B550[], lbl_8035B55C[], lbl_8035B574[], lbl_8035B584[], lbl_8035B594[], lbl_8035B59C[], lbl_8035B5B0[], lbl_8035B5BC[], lbl_8035B5D0[], lbl_8035ABA8[], lbl_8035ABB0[], lbl_8035B5DC[], lbl_803D55F4[], lbl_803D53E4[];
extern char* lbl_803A1390[];
extern F32 lbl_8035B5E4[], lbl_8035B5E8[], lbl_8035B5EC[], lbl_8035B5F0[], lbl_8035B5F4[], lbl_8035B5F8[], lbl_8035B5FC[];
extern F32 lbl_80406F68;
extern unsigned lbl_80405BD8, lbl_80405C00, lbl_80405BE8;
int fn_80202138(char*);
void fn_8020B34C(char*);
void fn_800AEC94(char*, char*, const char*, char*);   // 4th argument: the original passes 0
void fn_801E1DFC(char*);
void fn_801E1E00(char*, const char*);
const char* fn_801E1E58(char*, const char*, const char*);   // config string
float fn_801E1E30(char*, const char*, const char*);         // config float
int fn_80190D44(const char*, const char*);                  // strcmp
int fn_80190C20(const char*, const char*);                  // strcmp
float* fn_801CC020(char*, const char*, int);
char* fn_801CBA50(char*, const char*, int, int);
void fn_800AEEE8(char*, char*, float*);          // in a3=3
void fn_8023F858(char*);
void fn_802ADA04(char*);
float fn_8018CF54(float);                        // sqrt
float fn_8018C24C(float, float);                 // atan2f(y, x)
float fn_8018D424(float);                        // sinf
float fn_8018D25C(float);                        // cosf
void fn_80207D58(char*, const char*, int);
void fn_80252418(char*);
}
struct V3 { F32 x, y, z; };
#define FLT(k, d) fn_801E1E30(cfg, k, d)

// Vehicle setup from its config and body: read the tuning floats and the pivot name, orient the rail frame (pitch from the segment's
// slope, yaw from +0x4bc) in the 3x3 at +0x4e0, derive the centre, half length and the swept box of the two end points, and register it.
extern "C" int fn_800AD794(char* self) {
    if (!fn_80202138(self)) return 0;
    unsigned fl = lbl_80405BD8 | lbl_80405C00;
    F(unsigned, self, 0x10) = F(unsigned, self, 0x10) | fl;
    F(unsigned, self, 0x10) = F(unsigned, self, 0x10) | lbl_80405BE8;
    if (F(int, self, 0x24c) == 0) {
        F(int, self, 0x250) = 1;
        fn_8020B34C(self);
    }
    float zero = lbl_8035B5E4[0];
    F(float, self, 0x64) = zero; F(float, self, 0x6c) = zero; F(float, self, 0x68) = zero;
    F(float, self, 0x70) = zero; F(float, self, 0x78) = zero; F(float, self, 0x74) = zero;
    F(int, self, 0x40c) = -1;
    char* b = self + 0x410;
    fn_800AEC94(b, F(char*, self, 0x80), lbl_8035B494, 0);
    F32* a0 = (F32*)(self + 0x4a0);
    F32* a1 = (F32*)(self + 0x4ac);
    char* cfg = lbl_803D55F4;
    if (F(int, self, 0x264) != 0) {
        fn_801E1DFC(cfg);
        fn_801E1E00(cfg, lbl_8035B49C);
        float unset = lbl_8035B5E8[0];
        float v;
        v = FLT(lbl_8035B4AC, lbl_8035B4BC); if (v != unset) F(float, b, 0x38) = v * lbl_8035B5EC[0];
        v = FLT(lbl_8035B4C4, lbl_8035B4DC); if (v != unset) F(float, b, 0x3c) = v;
        v = FLT(lbl_8035B4EC, lbl_8035B500); if (v != unset) F(float, b, 0x40) = v;
        v = FLT(lbl_8035B50C, lbl_8035B520); if (v != unset) F(float, b, 0x48) = v;
        v = FLT(lbl_8035B52C, lbl_80355340); if (v != unset) F(float, b, 0x4c) = v;
        v = FLT(lbl_8035B53C, lbl_8035B550); if (v != unset) F(float, b, 0x50) = v * lbl_8035B5F0[0];
        v = FLT(lbl_8035B55C, lbl_8035B574); if (v != unset) F(float, b, 0xbc) = v * lbl_8035B5F4[0];
        const char* s = fn_801E1E58(cfg, lbl_8035B584, lbl_8035B594);
        if (s) {
            int i = 0;
            for (;; i++) {
                char* p = lbl_803A1390[i];
                if (F(char, p, 0) == 0) break;
                if (fn_80190D44(s, p) == 0) break;
            }
            if (i == 0) F(int, self, 0x40c) = -1;
        }
    }
    PORT_TEMP0(V3, u);
    u.x = lbl_8035B5E8[0]; u.y = lbl_8035B5E8[0]; u.z = lbl_8035B5E8[0];
    if (F(int, self, 0x264) != 0) {
        fn_801E1DFC(cfg);
        fn_801E1E00(cfg, lbl_8035B49C);
        const char* nA = fn_801E1E58(cfg, lbl_8035B59C, lbl_8035B5B0);
        const char* nB = fn_801E1E58(cfg, lbl_8035B5BC, lbl_8035B5D0);
        if (nA && F(char, nA, 0) != 0 && nB && F(char, nB, 0) != 0) {
            if (fn_80190C20(nA, lbl_8035ABA8) == 0) {
                float* p = fn_801CC020(lbl_803D53E4, nB, 0);
                if (p) { u.x = p[0]; u.y = p[1]; u.z = p[2]; }
            } else if (fn_80190C20(nA, lbl_8035ABB0) == 0) {
                char* p = fn_801CBA50(lbl_803D53E4, nB, 0, 0);
                if (p) {
                    F32* q = (F32*)(p + 0x10);
                    PORT_TEMP0(V3, w);
                    w.x = q[12]; w.y = q[13]; w.z = q[14];
                    u.x = w.x; u.y = w.y; u.z = w.z;
                }
            }
        }
    }
    fn_800AEEE8(b, self + 0x34, &u.x);
    fn_8023F858(b);
    fn_802ADA04(F(char*, F(char*, self, 0x80), 0xc));
    {
        float dyv = a0[1] - a1[1];
        unsigned w = F(unsigned, self, 0x504);
        int bit = OLt(__builtin_fabsf(dyv), lbl_8035B5F8[0]);
        F(unsigned, self, 0x504) = (w & 0x7fffffffu) | ((unsigned)bit << 31);
    }
    float one = lbl_8035B5FC[0];
    F(float, self, 0x40) = one;
    float zero2 = lbl_8035B5E4[0];
    F(float, self, 0x60) = one; F(float, self, 0x44) = zero2; F(float, self, 0x48) = zero2; F(float, self, 0x4c) = zero2;
    F(float, self, 0x50) = one; F(float, self, 0x54) = zero2; F(float, self, 0x58) = zero2; F(float, self, 0x5c) = zero2;
    F(char*, self, 0x158) = self + 0x4e0;
    F(char*, self, 0x15c) = self + 0x27c;
    float pitch;
    {
        float dz = a1[2] - a0[2];
        float dy = a1[1] - a0[1];
        float dx = a1[0] - a0[0];
        float xz = fn_8018CF54(dz * dz + dx * dx);
        float x = -xz;
        if (x == zero2) {
            if (dy == zero2) pitch = zero2;
            else if (!OLe(dy, zero2)) pitch = lbl_80406F68 * lbl_8035B5F0[0];
            else pitch = -lbl_80406F68 * lbl_8035B5F0[0];
        } else {
            pitch = fn_8018C24C(dy, x);
        }
    }
    float s1 = fn_8018D424(pitch);
    float c1 = fn_8018D25C(pitch);
    F32* M = (F32*)(self + 0x4e0);
    M[0] = one; M[7] = -s1; M[8] = c1; M[1] = zero2; M[2] = zero2; M[3] = zero2; M[4] = c1; M[6] = zero2; M[5] = s1;
    float yaw = F(float, b, 0xac);
    float s2 = fn_8018D424(yaw);
    float c2 = fn_8018D25C(yaw);
    float N[9];
    N[0] = c2; N[2] = -s2; N[7] = zero2; N[8] = c2; N[1] = zero2; N[4] = one; N[3] = zero2; N[5] = zero2; N[6] = s2;
    float P[9];
    P[0] = M[2] * s2 + M[0] * c2;
    P[1] = M[1] * N[4] + M[0] * N[1] + M[2] * N[7];
    P[2] = M[1] * N[5] + M[0] * N[2] + M[2] * N[8];
    P[3] = M[4] * N[3] + M[3] * N[0] + M[5] * N[6];
    P[4] = M[4] * N[4] + M[3] * N[1] + M[5] * N[7];
    P[5] = M[4] * N[5] + M[3] * N[2] + M[5] * N[8];
    P[6] = M[7] * N[3] + M[6] * N[0] + M[8] * N[6];
    P[7] = M[7] * N[4] + M[6] * N[1] + M[8] * N[7];
    P[8] = M[7] * N[5] + M[6] * N[2] + M[8] * N[8];
    M[0] = P[0]; M[1] = P[1]; M[2] = P[2]; M[3] = P[3]; M[4] = P[4]; M[5] = P[5]; M[6] = P[6]; M[7] = P[7]; M[8] = P[8];
    float half = lbl_8035B5F0[0];
    {
        PORT_TEMP0(V3, sum);
        sum.x = a1[0] + a0[0]; sum.y = a1[1] + a0[1]; sum.z = a1[2] + a0[2];
        PORT_TEMP0(V3, c);
        c.x = sum.x * half; c.y = sum.y * half; c.z = sum.z * half;
        F(float, self, 0x27c) = c.x; F(float, self, 0x280) = c.y; F(float, self, 0x284) = c.z;
    }
    {
        PORT_TEMP0(V3, d);
        d.x = a1[0] - a0[0]; d.y = a1[1] - a0[1]; d.z = a1[2] - a0[2];
        PORT_TEMP0(V3, dq);
        dq.x = d.x * d.x; dq.y = d.y * d.y; dq.z = d.z * d.z;
        F(float, self, 0x150) = fn_8018CF54(dq.x + dq.y + dq.z) * half;
    }
    F(float, self, 0x148) = F(float, b, 0x50);
    F(float, self, 0x14c) = F(float, b, 0x50);
    {
        PORT_TEMP0(V3, n);
        n.y = -F(float, self, 0x14c);
        n.z = -F(float, self, 0x150);
        n.x = -F(float, self, 0x148);
        F(float, self, 0x13c) = n.x; F(float, self, 0x140) = n.y; F(float, self, 0x144) = n.z;
        PORT_TEMP0(V3, sq);
        sq.z = F(float, self, 0x150) * F(float, self, 0x150);
        sq.x = F(float, self, 0x148) * F(float, self, 0x148);
        sq.y = F(float, self, 0x14c) * F(float, self, 0x14c);
        F(float, self, 0x154) = fn_8018CF54(sq.x + sq.y + sq.z);
    }
    char* B = F(char*, self, 0x80);
    {
        PORT_TEMP0(V3, sum);
        sum.x = a1[0] + a0[0]; sum.y = a1[1] + a0[1]; sum.z = a1[2] + a0[2];
        PORT_TEMP0(V3, c);
        c.x = sum.x * half; c.y = sum.y * half; c.z = sum.z * half;
        F(float, B, 0x50) = c.x; F(float, B, 0x54) = c.y; F(float, B, 0x58) = c.z;
    }
    {
        PORT_TEMP0(V3, d);
        d.x = a1[0] - a0[0]; d.y = a1[1] - a0[1]; d.z = a1[2] - a0[2];
        PORT_TEMP0(V3, dq);
        dq.x = d.x * d.x; dq.y = d.y * d.y; dq.z = d.z * d.z;
        F(float, B, 0x5c) = fn_8018CF54(dq.x + dq.y + dq.z) * half;
    }
    float r = F(float, b, 0x38);
    float mx = OGe(a0[0], a1[0]) ? a1[0] : a0[0];
    float my = OGe(a0[1], a1[1]) ? a1[1] : a0[1];
    float mz = OGe(a0[2], a1[2]) ? a1[2] : a0[2];
    F(float, B, 0x60) = mx - r; F(float, B, 0x68) = mz - r; F(float, B, 0x64) = my - r;
    float Mx = OLe(a0[0], a1[0]) ? a1[0] : a0[0];
    float My = OLe(a0[1], a1[1]) ? a1[1] : a0[1];
    float Mz = OLe(a0[2], a1[2]) ? a1[2] : a0[2];
    F(float, B, 0x6c) = Mx + r; F(float, B, 0x74) = Mz + r; F(float, B, 0x70) = My + r;
    fn_80207D58(self, lbl_8035B5DC, 0);
    fn_80252418(self);
    return 1;
}
