#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=0x8040505C=0
// ppcdiff-run: --sane PPC_POKE=0x8040505C=0 PPC_RET=fn_801BB8D8=0x92500000
// ppcdiff-run: --sane PPC_POKE=0x8040505C=0x92100000
#include "math/vec.h"
struct Gauge;
struct Mat3 {
    F32 m[9];
    Mat3& Ref() { return *this; }
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
extern GP(Gauge) lbl_8040505C;           // the gauge
void fn_8018453C(Gauge* g, Mat3* m, Vec3f* verts, Vec2f* uvs, float x, float y, float w, float h, float flip);   // in a2=9 out a3=12 a4=8
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
int fn_80273AA0(const char*, int, int);  // find resource
int fn_8029F1D4(int);
int fn_8029F2E4(int, int, U16, int, Vec3f*, Vec2f*, int*, int);   // in a5=12 a6=8   create a screen quad
}
static inline void SetRotZ(Mat3& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c;
    r.m[1] = s;
    r.m[2] = 0.0f;
    r.m[3] = -s;
    r.m[4] = c;
    r.m[5] = 0.0f;
    r.m[6] = 0.0f;
    r.m[7] = 0.0f;
    r.m[8] = 1.0f;
}
struct Gauge {
    F32 x, y, w, h;
    F32 speed, amp;      // 0x10
    F32 lo, hi;          // 0x18
    Vec3f pivot;         // 0x20
    S32 tex;             // 0x2c
    S32 quads[2];        // 0x30
    void Place(float aw, float ah, float margin)
    {
        w = aw;
        h = ah;
        x = 512.0f - aw - margin;
        y = 448.0f - ah - margin;
        pivot.Set((w * 0.4f + x) * 0.001953125f, (h * 0.6f + y) * 0.0022321429569274187f, 0.0f);
        speed = 5.0f;
        amp = 0.05f;
        lo = 0.265625f;
        hi = 0.8359375f;
    }
    void MakeQuads()
    {
        PORT_TEMP0(Mat3, rot);
        SetRotZ(rot.Ref(), fn_8018D424(lbl_803D527C[0] * speed) * amp);
        for (int i = 0; i < 2; i++) {
            PORT_TEMP0(Vec3f, verts[4]);
            PORT_TEMP0(Vec2f, uvs[4]);
            fn_8018453C(this, &rot, verts, uvs, x, y, w, h, 0.0f);
            quads[i] = fn_8029F2E4(i, 0x8000, i + 0x1ffe, 0x108, verts, uvs, 0, -1);
        }
    }
};
// Create the HUD gauge once (lbl_8040505C): a 64 x 128 quad at (416, 288) on the 512 x 448 screen with its pivot
// fractions, sway speed 5 and amplitude 0.05, its texture, and two screen quads built from the current sway
// rotation (sin(time * speed) * amplitude about the z axis).
extern "C" void fn_80097B6C(void)
{
    if (lbl_8040505C == 0) {
        Gauge* g = PORT_NEW(Gauge);
        g->Place(64.0f, 128.0f, 32.0f);
        g->tex = fn_80273AA0("fluff\\timer.dbl", 0, 0);
        fn_8029F1D4(g->tex);
        g->MakeQuads();
        lbl_8040505C = g;
    }
}
