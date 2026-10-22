#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Pads {
    VS8(a) VS2(b)
    virtual char* Pad(int i);            // slot 10
};
extern "C" {
extern GP(char) lbl_804055C4;            // pad manager
extern F32 lbl_803D5278;                 // frame time
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
void fn_8021428C(void* eye, Vec3f* at, Vec3f* up, void* out);   // look-at; in a2=3 a3=3
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// Free camera driven by pad 0: the right stick turns the view direction (c+0x1c) by yaw and pitch steps, the
// trigger axis moves the eye (c+0x10) along it (4 units per second at full deflection), then the look-at is set.
extern "C" void fn_80100A30(char* c, void* out)
{
    float dt = lbl_803D5278;
    char* pad = ((Pads*)lbl_804055C4)->Pad(0);
    float sx = F(S32, pad, 0xdc) != 0 ? (float)F(F32, pad, 0x9c) : 0.0f;
    float sy = F(S32, pad, 0xdc) != 0 ? (float)F(F32, pad, 0xa0) : 0.0f;
    float tr = F(S32, pad, 0xdc) != 0 ? (float)F(F32, pad, 0xa8) : 0.0f;
    float a = Mulf(-sx, dt);
    float sA = fn_8018D424(a);
    float b = Mulf(sy, dt);
    float cA = fn_8018D25C(a);
    F32 as[9], bs[9];
    as[0] = cA; as[2] = -sA; as[8] = cA; as[6] = sA; as[1] = 0.0f; as[3] = 0.0f; as[4] = 1.0f; as[5] = 0.0f; as[7] = 0.0f;
    float sB = fn_8018D424(b), cB = fn_8018D25C(b);
    bs[0] = 1.0f; bs[7] = -sB; bs[1] = 0.0f; bs[4] = cB; bs[8] = cB; bs[2] = 0.0f; bs[3] = 0.0f; bs[5] = sB; bs[6] = 0.0f;
    // yaw * pitch; the original multiplies with the stored zeros except in the first element
    const volatile F32* A = as;
    const volatile F32* B = bs;
    float T[9];
    {
        float b0 = B[0], a0 = A[0];
        T[0] = Mulf(a0, b0);
    }
    for (int n = 1; n < 9; n++) {
        int i = n / 3, j = n % 3;
        T[n] = A[i * 3 + 2] * B[6 + j] + (A[i * 3] * B[j] + Mulf(A[i * 3 + 1], B[3 + j]));
    }
    float dx = F(F32, c, 0x1c), dy = F(F32, c, 0x20), dz = F(F32, c, 0x24);
    float speed = Mulf(tr, Mulf(dt, 4.0f));
    float nx = dz * T[6] + (dx * T[0] + Mulf(dy, T[3]));
    float nz = dz * T[8] + (dx * T[2] + Mulf(dy, T[5]));
    float ny = dz * T[7] + (dx * T[1] + Mulf(dy, T[4]));
    F(F32, c, 0x1c) = nx;
    F(F32, c, 0x20) = ny;
    F(F32, c, 0x24) = nz;
    float my = Mulf(F(F32, c, 0x20), speed), mz = Mulf(F(F32, c, 0x24), speed), mx = Mulf(F(F32, c, 0x1c), speed);
    float px = F(F32, c, 0x10) + mx, py = F(F32, c, 0x14) + my, pz = F(F32, c, 0x18) + mz;
    F(F32, c, 0x10) = px;
    F(F32, c, 0x14) = py;
    F(F32, c, 0x18) = pz;
    PORT_TEMP(Vec3f, at)(F(F32, c, 0x10) + F(F32, c, 0x1c), F(F32, c, 0x14) + F(F32, c, 0x20), F(F32, c, 0x18) + F(F32, c, 0x24));
    PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
    fn_8021428C(c + 0x10, &at, &up, out);
}
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=0x80404000=0,0x926000dc=0,0x803D5278=0x3c888889
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=0x80404000=0,0x926000dc=1,0x803D5278=0x3c888889
