#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
struct Fl { F32 v; };
extern "C" {
extern char lbl_80379368[], lbl_80379390[], lbl_803793C4[], lbl_803793EC[], lbl_80379414[];
void fn_801B77D8(const char*, ...);                   // assert message (format, file, line)
void fn_801B1F34(char*, Fl* s, Fl* c, float ang);     // out a2=1 a3=1
void fn_801B05A4(char*);
float fn_8018CF54(float);                             // sqrtf
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// inf or NaN (exponent all ones)
static inline int Bad(float f) { return (*(unsigned*)&f & 0x7f800000u) == 0x7f800000u; }
// row vector times the 3x3 at m (middle product rounded first, as the original does)
static inline void VM(F32* r, char* m, float x, float y, float z)
{
    r[0] = x * F(F32, m, 0x00) + Mulf(y, F(F32, m, 0x0c)) + z * F(F32, m, 0x18);
    r[1] = x * F(F32, m, 0x04) + Mulf(y, F(F32, m, 0x10)) + z * F(F32, m, 0x1c);
    r[2] = x * F(F32, m, 0x08) + Mulf(y, F(F32, m, 0x14)) + z * F(F32, m, 0x20);
}
static inline void St(char* p, float x, float y, float z)
{
    F(F32, p, 0) = x;
    F(F32, p, 4) = y;
    F(F32, p, 8) = z;
}
// Rigid body: first half of the integration step. Linear: acceleration from the summed forces through the world matrix and
// the inverse mass, mid-step velocity. Angular: Euler's equations in body space, mid-step angular velocity, orientation
// advanced by the three small angles, body-space angular velocity carried into the new frame (capped at 50). Each result
// is checked for inf/NaN and reset with an assert message.
extern "C" void fn_801AF16C(char* b, float dt)
{
    float half = dt * 0.5f;
    float a[3];
    VM(a, b + 0x270, F(F32, b, 0x30c) + F(F32, b, 0x324), F(F32, b, 0x310) + F(F32, b, 0x328), F(F32, b, 0x314) + F(F32, b, 0x32c));
    float k = Mulf(half, F(F32, b, 0x1a0));
    float a1x = Mulf(a[0], k), a1y = Mulf(a[1], k), a1z = Mulf(a[2], k);
    float a2x = a1x + F(F32, b, 0x294), a2y = a1y + F(F32, b, 0x298), a2z = a1z + F(F32, b, 0x29c);
    St(b + 0x24c, a1x + a2x, a1y + a2y, a1z + a2z);
    if (Bad(F(F32, b, 0x24c)) || Bad(F(F32, b, 0x250)) || Bad(F(F32, b, 0x254))) {
        St(b + 0x24c, 0.0f, 0.0f, 0.0f);
        fn_801B77D8(lbl_80379368, lbl_80379390, 0x73);
    }
    St(b + 0x21c, F(F32, b, 0x264) + Mulf(a2x, dt), F(F32, b, 0x268) + Mulf(a2y, dt), F(F32, b, 0x26c) + Mulf(a2z, dt));
    if (Bad(F(F32, b, 0x21c)) || Bad(F(F32, b, 0x220)) || Bad(F(F32, b, 0x224))) {
        St(b + 0x21c, 0.0f, 0.0f, 0.0f);
        fn_801B77D8(lbl_803793C4, lbl_80379390, 0x80);
    }
    float wx = F(F32, b, 0x2a0), wy = F(F32, b, 0x2a4), wz = F(F32, b, 0x2a8);
    float gx = Mulf(-wy, wz), gy = Mulf(wx, wz), gz = Mulf(wx, wy);
    float tx = F(F32, b, 0x318) + F(F32, b, 0x330), ty = F(F32, b, 0x31c) + F(F32, b, 0x334), tz = F(F32, b, 0x320) + F(F32, b, 0x338);
    float h[3];
    float L[3];
    float al[3];
    VM(h, b + 0x1a4, gx, gy, gz);
    float ux = tx - h[0], uy = ty - h[1], uz = tz - h[2];
    VM(L, b + 0x1a4, wx, F(F32, b, 0x2a4), F(F32, b, 0x2a8));
    float cx = F(F32, b, 0x2a4) * L[2] - Mulf(L[1], F(F32, b, 0x2a8));
    float cy = L[0] * F(F32, b, 0x2a8) - Mulf(wx, L[2]);
    float cz = wx * L[1] - Mulf(L[0], F(F32, b, 0x2a4));
    VM(al, b + 0x1c8, ux - cx, uy - cy, uz - cz);
    float alx = Mulf(al[0], half), aly = Mulf(al[1], half), alz = Mulf(al[2], half);
    float nx = alx + wx, ny = aly + F(F32, b, 0x2a4), nz = alz + F(F32, b, 0x2a8);
    float rx = Mulf(nx, dt), ry = Mulf(ny, dt), rz = Mulf(nz, dt);
    PORT_TEMP0(Fl, pa);
    PORT_TEMP0(Fl, pb);
    PORT_TEMP0(Fl, pc);
    PORT_TEMP0(Fl, pd);
    PORT_TEMP0(Fl, pe);
    PORT_TEMP0(Fl, pf);
    fn_801B1F34(b, &pa, &pb, rx);
    fn_801B1F34(b, &pc, &pd, ry);
    fn_801B1F34(b, &pe, &pf, rz);
    float A = pa.v, B = pb.v, C = pc.v, D = pd.v, E = pe.v, Fv = pf.v;
    float Rm[9];
    float ac = Mulf(A, C), ad = Mulf(A, D);
    Rm[0] = D * Fv - Mulf(ac, E);
    Rm[1] = D * E - Mulf(ac, Fv);
    Rm[2] = Mulf(-B, C);
    Rm[3] = Mulf(-B, E);
    Rm[4] = Mulf(B, Fv);
    Rm[5] = A;
    Rm[6] = C * Fv + Mulf(ad, E);
    Rm[7] = C * E - Mulf(ad, Fv);
    Rm[8] = Mulf(B, D);
    float N[9];
    char* M = b + 0x270;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            float s = Rm[i * 3] * F(F32, M, j * 4) + Mulf(Rm[i * 3 + 1], F(F32, M, 0xc + j * 4));
            N[i * 3 + j] = Rm[i * 3 + 2] * F(F32, M, 0x18 + j * 4) + s;
        }
    int bad = 0;
    for (int n = 0; n < 9; n++)
        F(F32, b, 0x228 + n * 4) = N[n];
    for (int n = 0; n < 9; n++)
        if (Bad(N[n]))
            bad = 1;
    if (bad) {
        for (int n = 0; n < 9; n++)
            F(F32, b, 0x228 + n * 4) = (n % 4 == 0) ? 1.0f : 0.0f;
        fn_801B77D8(lbl_803793EC, lbl_80379390, 0xc3);
    }
    float sx = alx + nx, sy = aly + ny, sz = alz + nz;
    float zb = Mulf(sz, B);
    float ox = sx * D - Mulf(zb, C);
    float oy = sz * A + sy;
    float oz = zb * D + Mulf(sx, C);
    St(b + 0x258, ox, oy, oz);
    if (Bad(F(F32, b, 0x258)) || Bad(oy) || Bad(oz)) {
        St(b + 0x258, 0.0f, 0.0f, 0.0f);
        fn_801B77D8(lbl_80379414, lbl_80379390, 0xdc);
    } else {
        float qx = F(F32, b, 0x258), qy = F(F32, b, 0x25c), qz = F(F32, b, 0x260);
        float m2 = Mulf(qx, qx) + Mulf(qy, qy) + Mulf(qz, qz);
        if (!OLe(m2, 2500.0f)) {
            float kk = 50.0f / fn_8018CF54(m2);
            St(b + 0x258, F(F32, b, 0x258) * kk, F(F32, b, 0x25c) * kk, F(F32, b, 0x260) * kk);
        }
    }
    fn_801B05A4(b);
    F(F32, b, 0x33c) = dt;
}
