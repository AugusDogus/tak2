// ppcdiff-run: --sane PPC_POKE=0x8040505C=0
// ppcdiff-run: --sane PPC_POKE=0x8040505C=0 PPC_RET=fn_801BB8D8=0x92500000
// ppcdiff-run: --sane PPC_POKE=0x8040505C=0x92100000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern float lbl_803D527C[];             // game time
extern char* lbl_8040505C;               // the gauge
extern char lbl_803586B8[];              // texture name
void fn_8018453C(char* g, F32* m, F32* verts, F32* uvs, float x, float y, float w, float h, float z);   // in a2=9 out a3=12 a4=8
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
void* fn_801BB8D8(int);                  // new
void* fn_80273AA0(const char*, int, int);   // find resource
void fn_8029F1D4(void*);
void* fn_8029F2E4(int, int, int, int, F32*, F32*, int*, int);   // in a5=12 a6=8   create a screen quad
}
// Create the HUD gauge once (lbl_8040505C): a 64 x 128 quad at (416, 288) on the 512 x 448 screen with its pivot
// fractions, sway speed 5 and amplitude 0.05, its texture, and two screen quads built from the current sway
// rotation (sin(time * speed) * amplitude about the z axis).
extern "C" void fn_80097B6C(void)
{
    if (lbl_8040505C != 0) return;
    char* g = (char*)fn_801BB8D8(0x38);
    volatile float sw = 512.0f, w = 64.0f, h = 128.0f, margin = 32.0f;
    float left = sw - w;
    float y = left - h;
    float x = left - margin;
    y = y - margin;
    float px = (w * 0.4f + x) * 0.001953125f;
    float py = (h * 0.6f + y) * 0.0022321429569274187f;
    F(F32, g, 0x20) = px;
    F(F32, g, 8) = w;
    F(F32, g, 0xc) = h;
    F(F32, g, 4) = y;
    F(F32, g, 0) = x;
    F(F32, g, 0x24) = py;
    F(F32, g, 0x28) = 0.0f;
    F(F32, g, 0x1c) = 0.8359375f;
    F(F32, g, 0x10) = 5.0f;
    F(F32, g, 0x14) = 0.05f;
    F(F32, g, 0x18) = 0.265625f;
    void* tex = fn_80273AA0(lbl_803586B8, 0, 0);
    F(GP(void), g, 0x2c) = tex;
    fn_8029F1D4(tex);
    float a = fn_8018D424(lbl_803D527C[0] * F(F32, g, 0x10)) * F(F32, g, 0x14);
    float sn = fn_8018D424(a);
    float cs = fn_8018D25C(a);
    PORT_TEMP0(F32, m[9]);
    PORT_TEMP0(F32, verts[12]);
    PORT_TEMP0(F32, uvs[8]);
    m[0] = cs; m[1] = sn; m[2] = 0.0f;
    m[3] = -sn; m[4] = cs; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    for (int i = 0; i <= 1; i++) {
        fn_8018453C(g, m, verts, uvs, F(F32, g, 0), F(F32, g, 4), F(F32, g, 8), F(F32, g, 0xc), 0.0f);
        F(GP(void), g, 0x30 + i * 4) =
            fn_8029F2E4(i, 0x8000, (i + 0x1ffe) & 0xffff, 0x108, verts, uvs, 0, -1);
    }
    lbl_8040505C = g;
}
