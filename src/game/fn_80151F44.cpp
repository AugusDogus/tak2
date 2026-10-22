#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F68;         // pi
extern const F32 lbl_80406F6C;         // 2 pi
extern const F32 lbl_80406F70;         // pi / 2
float fn_80152A04(char*, float cur, float target, float rate, float dt);   // approach
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
}
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline float W(float a)
{
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f))
        a = 0.0f;
    float pi = lbl_80406F68;
    if (!OGe(a, -pi)) {
        do {
            a += lbl_80406F6C;
        } while (OLt(a, -pi));
    }
    if (!OLe(a, pi)) {
        do {
            a -= lbl_80406F6C;
        } while (OGt(a, pi));
    }
    return a;
}
// One axis that is either driven to an angle (rate output = change / dt) or driven as a rate (angle integrated and
// clamped to +-pi/2, rate zeroed at the stop).
static inline void Axis(char* s, float dt, int byAngle, int ang, int rate, int curA, int curR, int tgt, int k)
{
    if (byAngle) {
        float r = fn_80152A04(s, F(F32, s, curA), F(F32, s, tgt), F(F32, s, k), dt);
        float d = r - F(F32, s, curA);
        F(F32, s, ang) = r;
        float v;
        if (!Tiny(dt, d))
            v = d / dt;
        else
            v = 0.0f;
        F(F32, s, rate) = v;
    } else {
        float r = fn_80152A04(s, F(F32, s, curR), F(F32, s, tgt), F(F32, s, k), dt);
        float lim = lbl_80406F70;
        F(F32, s, rate) = r;
        float x = r * dt + F(F32, s, curA);
        F(F32, s, ang) = x;
        if (!OGe(x, -lim)) {
            F(F32, s, ang) = -lim;
            F(F32, s, rate) = 0.0f;
        } else if (!OLe(x, lim)) {
            F(F32, s, ang) = lim;
            F(F32, s, rate) = 0.0f;
        }
    }
}
// Flight model step (glider / flying mount): heading, pitch and bank each approach their targets, the body matrix is
// rebuilt as Rz(bank - turn rate) * Rx(pitch) * Ry(heading), the angular velocity is set from the pitch rate and the
// turn rate, and the velocity approaches forward * speed before the position is advanced.
extern "C" void fn_80151F44(char* s, float dt)
{
    float step;
    if (F(S32, s, 0x6ac) != 0) {
        float d = W(F(F32, s, 0x6b0) - F(F32, F(GP(char), s, 0), 0x370));
        float r = fn_80152A04(s, 0.0f, d, F(F32, s, 0x6b4), dt);
        step = r;
        if (!Tiny(dt, r))
            F(F32, s, 0x684) = r / dt;
        else
            F(F32, s, 0x684) = 0.0f;
    } else {
        float r = fn_80152A04(s, F(F32, s, 0x698), F(F32, s, 0x6b0), F(F32, s, 0x6b4), dt);
        F(F32, s, 0x684) = r;
        step = Mulf(r, dt);
    }
    char* own = F(GP(char), s, 0);
    F(F32, own, 0x36c) = W(F(F32, own, 0x370) + step);
    Axis(s, dt, F(S32, s, 0x6b8), 0x688, 0x68c, 0x69c, 0x6a0, 0x6bc, 0x6c0);
    Axis(s, dt, F(S32, s, 0x6d4), 0x690, 0x694, 0x6a4, 0x6a8, 0x6d8, 0x6dc);
    float a1 = F(F32, s, 0x690) - F(F32, s, 0x684);
    float s1 = fn_8018D424(a1), c1 = fn_8018D25C(a1);
    F32 m1s[9], m2s[9];
    m1s[3] = -s1; m1s[4] = c1; m1s[0] = c1; m1s[1] = s1; m1s[2] = 0.0f; m1s[5] = 0.0f; m1s[6] = 0.0f; m1s[7] = 0.0f; m1s[8] = 1.0f;
    float a2 = F(F32, F(GP(char), s, 0), 0x36c);
    float s2 = fn_8018D424(a2), c2 = fn_8018D25C(a2);
    m2s[0] = c2; m2s[2] = -s2; m2s[6] = s2; m2s[8] = c2; m2s[1] = 0.0f; m2s[3] = 0.0f; m2s[4] = 1.0f; m2s[5] = 0.0f; m2s[7] = 0.0f;
    float a3 = F(F32, s, 0x688);
    float s3 = fn_8018D424(a3), c3 = fn_8018D25C(a3);
    // the original multiplies with the stored zeros (not folded), so read the two matrices back from memory
    const volatile F32* M1 = m1s;
    const volatile F32* M2 = m2s;
    float n3 = -s3;
    float P[9];
    {
        float x2 = M1[2], x5 = M1[5], x8 = M1[8], x1 = M1[1], x4 = M1[4], x7 = M1[7], x0 = M1[0], x3 = M1[3], x6 = M1[6];
        P[0] = x0;
        P[1] = x1 * c3 + Mulf(x2, n3);
        P[2] = x1 * s3 + Mulf(x2, c3);
        P[3] = x3;
        P[4] = x4 * c3 + Mulf(x5, n3);
        P[5] = x4 * s3 + Mulf(x5, c3);
        P[6] = x6;
        P[7] = x7 * c3 + Mulf(x8, n3);
        P[8] = x7 * s3 + Mulf(x8, c3);
    }
    float R[9];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            R[i * 3 + j] = P[i * 3 + 2] * M2[6 + j] + (P[i * 3] * M2[j] + Mulf(P[i * 3 + 1], M2[3 + j]));
    own = F(GP(char), s, 0);
    for (int i = 0; i < 9; i++)
        F(F32, own, 0x40 + i * 4) = R[i];
    float tx = M2[0], ty = M2[1], tz = M2[2];
    own = F(GP(char), s, 0);
    F(F32, own, 0x70) = tx;
    F(F32, own, 0x78) = tz;
    F(F32, own, 0x74) = ty;
    own = F(GP(char), s, 0);
    float k = F(F32, s, 0x68c);
    float wx = F(F32, own, 0x70) * k, wy = F(F32, own, 0x74) * k, wz = F(F32, own, 0x78) * k;
    F(F32, own, 0x70) = wx;
    F(F32, own, 0x78) = wz;
    F(F32, own, 0x74) = wy;
    F32 us[3];
    us[1] = F(F32, s, 0x684);
    us[0] = 0.0f;
    us[2] = 0.0f;
    const volatile F32* U = us;
    own = F(GP(char), s, 0);
    {
        float uy = U[1], ux = U[0], uz = U[2];
        char* m = own + 0x40;
        float v0 = uz * F(F32, m, 0x08) + (ux * F(F32, m, 0x00) + Mulf(uy, F(F32, m, 0x04)));
        float v1 = uz * F(F32, m, 0x14) + (ux * F(F32, m, 0x0c) + Mulf(uy, F(F32, m, 0x10)));
        float v2 = uz * F(F32, m, 0x20) + (ux * F(F32, m, 0x18) + Mulf(uy, F(F32, m, 0x1c)));
        float ox = F(F32, own, 0x70) + v0, oy = F(F32, own, 0x74) + v1, oz = F(F32, own, 0x78) + v2;
        F(F32, own, 0x70) = ox;
        F(F32, own, 0x78) = oz;
        F(F32, own, 0x74) = oy;
    }
    if (F(S32, s, 0x6e0) != 0) {
        own = F(GP(char), s, 0);
        U32 x = F(U32, s, 0x6e4), z = F(U32, s, 0x6ec), y = F(U32, s, 0x6e8);
        F(U32, own, 0x64) = x;
        F(U32, own, 0x6c) = z;
        F(U32, own, 0x68) = y;
        float r = fn_80152A04(s, F(F32, F(GP(char), s, 0), 0x3a8), F(F32, s, 0x6cc), F(F32, s, 0x6d0), dt);
        F(F32, F(GP(char), s, 0), 0x68) = r;
    } else {
        float spd = F(F32, s, 0x6c4);
        float fx = M2[6], fz = M2[8];
        float vz = Mulf(fz, spd), vx = Mulf(fx, spd);
        float r = fn_80152A04(s, F(F32, F(GP(char), s, 0), 0x3a4), vx, F(F32, s, 0x6c8), dt);
        F(F32, F(GP(char), s, 0), 0x64) = r;
        r = fn_80152A04(s, F(F32, F(GP(char), s, 0), 0x3a8), F(F32, s, 0x6cc), F(F32, s, 0x6d0), dt);
        F(F32, F(GP(char), s, 0), 0x68) = r;
        r = fn_80152A04(s, F(F32, F(GP(char), s, 0), 0x3ac), vz, F(F32, s, 0x6c8), dt);
        F(F32, F(GP(char), s, 0), 0x6c) = r;
    }
    own = F(GP(char), s, 0);
    float dx = Mulf(F(F32, own, 0x64), dt), dz = Mulf(F(F32, own, 0x6c), dt), dy = Mulf(F(F32, own, 0x68), dt);
    float px = F(F32, own, 0x34) + dx, py = F(F32, own, 0x38) + dy, pz = F(F32, own, 0x3c) + dz;
    F(F32, own, 0x34) = px;
    F(F32, own, 0x3c) = pz;
    F(F32, own, 0x38) = py;
}
