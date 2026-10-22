#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
struct M44 { F32 m[16]; };
struct Pts { F32 f[39]; };
extern "C" {
extern const F32 lbl_80406F68;     // pi
extern const F32 lbl_80406F70;     // pi / 2
extern const F32 lbl_80384828[];   // 1 / 6
extern char lbl_803DA624[];          // unit circle, 12 points
float fn_8018CF54(float);            // sqrtf
float fn_8018D424(float);            // sinf
float fn_8018D25C(float);            // cosf
void fn_8000FBA0(M44* dst, M44* src);                       // out a1=16 in a2=16
void fn_8020EF38(M44* m, char* pts, Pts* out, int n);       // in a1=16 out a3=36
void fn_802B5854(F32* a, F32* b, void* c);                  // in a1=3 a2=3
void fn_802B58C4(F32* o, void* arg, float s);               // in a1=3
}
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Fabs(float x)
{
    unsigned b = *(unsigned*)&x & 0x7fffffffu;
    return *(float*)&b;
}
static inline void Scale(M44* S, float r)
{
    for (int k = 0; k < 16; k++)
        S->m[k] = 0.0f;
    S->m[0] = r;
    S->m[5] = r;
    S->m[10] = r;
    S->m[15] = 1.0f;
}
// P = A * B, affine (rows 0..2 rotate, row 3 also adds B's translation; last column 0,0,0,1)
static inline void Mul(M44* P, const M44* A, const M44* B)
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            float s = A->m[i * 4 + 1] * B->m[4 + j] + A->m[i * 4] * B->m[j] + A->m[i * 4 + 2] * B->m[8 + j];
            if (i == 3)
                s = s + B->m[12 + j];
            P->m[i * 4 + j] = s;
        }
        P->m[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
    }
}
static inline void Shift(Pts* C, int k, float x, float y, float z)
{
    float a = C->f[k * 3] + x;
    float b = C->f[k * 3 + 1] + y;
    float c = C->f[k * 3 + 2] + z;
    C->f[k * 3] = a;
    C->f[k * 3 + 1] = b;
    C->f[k * 3 + 2] = c;
}
// Debug draw: wireframe capsule from a to b with radius r (six longitudinal rings split at the equator, two end circles).
struct TmpF3 { F32 f[3]; };   // named: an unnamed struct cannot be a PORT_TEMP0 type on the host
extern "C" void fn_802B5C64(F32* a, F32* b, void* col, float r)
{
    PORT_TEMP0(TmpF3, mid);
    float dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];
    mid.f[0] = (a[0] + b[0]) * 0.5f;
    mid.f[1] = (a[1] + b[1]) * 0.5f;
    mid.f[2] = (a[2] + b[2]) * 0.5f;
    float len = fn_8018CF54(dx * dx + dy * dy + dz * dz);
    if (Tiny(len, 1.0f)) {
        fn_802B58C4(mid.f, col, r);
        return;
    }
    float inv = 1.0f / len;
    dx = dx * inv;
    dy = dy * inv;
    dz = dz * inv;
    float ax = Fabs(dx), ay = Fabs(dy), az = Fabs(dz);
    float px, py, pz;
    int pick;
    if (!OGe(ax, ay))
        pick = !OGe(ax, az) ? 0 : 2;
    else
        pick = !OGe(ay, az) ? 1 : 2;
    if (pick == 0) {
        px = 0.0f;
        py = dz;
        pz = -dy;
    } else if (pick == 1) {
        px = -dz;
        py = 0.0f;
        pz = dx;
    } else {
        px = dy;
        py = -dx;
        pz = 0.0f;
    }
    float pinv = 1.0f / fn_8018CF54(px * px + py * py + pz * pz);
    px = px * pinv;
    py = py * pinv;
    pz = pz * pinv;
    M44 M;
    M.m[0] = px; M.m[1] = py; M.m[2] = pz; M.m[3] = 0.0f;
    M.m[4] = dx; M.m[5] = dy; M.m[6] = dz; M.m[7] = 0.0f;
    M.m[8] = py * dz - dy * pz;
    M.m[9] = dx * pz - px * dz;
    M.m[10] = px * dy - dx * py;
    M.m[11] = 0.0f;
    M.m[12] = mid.f[0]; M.m[13] = mid.f[1]; M.m[14] = mid.f[2]; M.m[15] = 1.0f;
    float ex = b[0] - mid.f[0], ey = b[1] - mid.f[1], ez = b[2] - mid.f[2];
    float tx = ex + ex, ty = ey + ey, tz = ez + ez;
    PORT_TEMP0(M44, A);
    PORT_TEMP0(M44, D);
    PORT_TEMP0(M44, T);
    PORT_TEMP0(Pts, C);
    M44 S;
    for (int i = 0; i <= 5; i++) {
        float ang = lbl_80406F68 * (float)i * lbl_80384828[0];
        float s = fn_8018D424(ang);
        float c = fn_8018D25C(ang);
        float ns = -s;
        Scale(&S, r);
        // rotation about Y times the scale; the original folds the rotation's constant zeros and ones away
        D.m[0] = c * S.m[0] + ns * S.m[8];
        D.m[1] = c * S.m[1] + ns * S.m[9];
        D.m[2] = c * S.m[2] + ns * S.m[10];
        D.m[3] = 0.0f;
        D.m[4] = S.m[4]; D.m[5] = S.m[5]; D.m[6] = S.m[6]; D.m[7] = 0.0f;
        D.m[8] = s * S.m[0] + c * S.m[8];
        D.m[9] = s * S.m[1] + c * S.m[9];
        D.m[10] = s * S.m[2] + c * S.m[10];
        D.m[11] = 0.0f;
        D.m[12] = S.m[12]; D.m[13] = S.m[13]; D.m[14] = S.m[14]; D.m[15] = 1.0f;
        fn_8000FBA0(&A, &D);
        Mul(&D, &A, &M);
        fn_8000FBA0(&T, &D);
        A = T;
        fn_8020EF38(&A, lbl_803DA624, &C, 12);
        Shift(&C, 0, ex, ey, ez);
        for (int k = 0; k <= 5; k++) {
            Shift(&C, k + 1, ex, ey, ez);
            fn_802B5854(&C.f[k * 3], &C.f[k * 3 + 3], col);
        }
        C.f[36] = C.f[18];
        C.f[37] = C.f[19];
        C.f[38] = C.f[20];
        Shift(&C, 6, -tx, -ty, -tz);
        fn_802B5854(&C.f[36], &C.f[18], col);
        for (int k = 6; k <= 10; k++) {
            Shift(&C, k + 1, -ex, -ey, -ez);
            fn_802B5854(&C.f[k * 3], &C.f[k * 3 + 3], col);
        }
        float qx = C.f[0] - tx, qy = C.f[1] - ty, qz = C.f[2] - tz;
        C.f[36] = qx;
        C.f[37] = qy;
        C.f[38] = qz;
        fn_802B5854(&C.f[33], &C.f[36], col);
        fn_802B5854(&C.f[36], &C.f[0], col);
    }
    {
        float s = fn_8018D424(lbl_80406F70);
        float c = fn_8018D25C(lbl_80406F70);
        float ns = -s;
        Scale(&S, r);
        D.m[0] = r; D.m[1] = S.m[1]; D.m[2] = S.m[2]; D.m[3] = 0.0f;
        D.m[4] = c * S.m[4] + s * S.m[8];
        D.m[5] = c * S.m[5] + s * S.m[9];
        D.m[6] = c * S.m[6] + s * S.m[10];
        D.m[7] = 0.0f;
        D.m[8] = ns * S.m[4] + c * S.m[8];
        D.m[9] = ns * S.m[5] + c * S.m[9];
        D.m[10] = ns * S.m[6] + c * S.m[10];
        D.m[11] = 0.0f;
        D.m[12] = S.m[12]; D.m[13] = S.m[13]; D.m[14] = S.m[14]; D.m[15] = 1.0f;
        fn_8000FBA0(&A, &D);
        Mul(&T, &A, &M);
        fn_8000FBA0(&D, &T);
        A = D;
        fn_8020EF38(&A, lbl_803DA624, &C, 12);
        Shift(&C, 0, ex, ey, ez);
        for (int k = 0; k <= 10; k++) {
            Shift(&C, k + 1, ex, ey, ez);
            fn_802B5854(&C.f[k * 3], &C.f[k * 3 + 3], col);
        }
        fn_802B5854(&C.f[33], &C.f[0], col);
        Shift(&C, 0, -tx, -ty, -tz);
        for (int k = 0; k <= 10; k++) {
            Shift(&C, k + 1, -tx, -ty, -tz);
            fn_802B5854(&C.f[k * 3], &C.f[k * 3 + 3], col);
        }
        fn_802B5854(&C.f[33], &C.f[0], col);
    }
}
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
