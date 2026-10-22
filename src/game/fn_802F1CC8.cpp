#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038A348[];
extern const F32 lbl_8038A34C[];
extern const F32 lbl_8038A358[];
extern const F32 lbl_8038A35C[];
extern const F32 lbl_8038A360[];
extern const F32 lbl_8038A364[];
extern F32 lbl_803E0350[];
extern U32 lbl_803D5268[];
void fn_8029F578(int, int, int, int, int, int, void*);
}
extern "C" void fn_802F1CC8(char* o, float cx, float cy, float s, float c, float scale, float dt)
{
    float hx = F(float, o, 4) * scale;
    float hy = F(float, o, 8) * scale;
    float Z = lbl_8038A348[0];
    F(float, o, 0x38) = cx - hx;
    F(float, o, 0x3c) = cy - hy;
    F(float, o, 0x40) = Z;
    F(float, o, 0x44) = cx + hx;
    F(float, o, 0x48) = cy - hy;
    F(float, o, 0x4c) = Z;
    F(float, o, 0x50) = cx + hx;
    F(float, o, 0x54) = cy + hy;
    F(float, o, 0x58) = Z;
    F(float, o, 0x5c) = cx - hx;
    F(float, o, 0x60) = cy + hy;
    F(float, o, 0x64) = Z;
    if (F(int, o, 0x10)) {
        float K = lbl_8038A34C[0];
        float a = c * K;
        float b = s * K;
        float d1 = a - b;
        float d2 = -(a + b);
        F32* t = lbl_803E0350;
        F32* out = (F32*)(o + 0x68);
        for (int i = 0; i < 4; i++) {
            float X = t[0], Y = t[1];
            t += 2;
            float v = c * X + s * Y;
            float u = s * X - c * Y;
            out[0] = u + d1 + K;
            out[1] = v + d2 + K;
            out += 2;
        }
    }
    if (!(dt >= F(float, o, 0x30)))
        dt = lbl_8038A348[0];
    float cur = F(float, o, 0x2c);
    if (cur != dt) {
        float n = (float)lbl_803D5268[0];
        float d = dt - cur;
        float q = n * lbl_8038A358[0];
        float r = d / q;
        if (r > lbl_8038A35C[0])
            d = q * lbl_8038A35C[0];
        else if (r < lbl_8038A360[0])
            d = q * lbl_8038A360[0];
        else
            d = d;
        float nv = cur + d;
        F(float, o, 0x2c) = nv;
        unsigned char bv = (int)(nv * lbl_8038A364[0]);
        F(unsigned char, o, 0x8b) = bv;
        F(unsigned char, o, 0x97) = bv;
        F(unsigned char, o, 0x93) = bv;
        F(unsigned char, o, 0x8f) = bv;
    }
    fn_8029F578(F(int, o, 0x34), 0x44, 0x8000, 0x123, 0, 0, o + 0x88);
}
