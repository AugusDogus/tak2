#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80383160[], lbl_80383164[], lbl_80383168[], lbl_8038316C[], lbl_80383170[];
extern F32 lbl_80406F88[1];
extern F32 lbl_80406F70[1];
float fn_8018D424(float);
float fn_8018D25C(float);
float fn_8018D500(float);
float fn_8018D04C(float);
void fn_802709EC(void*, float, float, void*);
}
static inline void Corners(char* o, int base, float x, float y, float z)
{
    F(float, o, base) = x;
    F(float, o, base + 4) = y;
    F(float, o, base + 8) = z;
    F(float, o, base + 0xc) = -F(float, o, base);
    F(float, o, base + 0x14) = z;
    F(float, o, base + 0x10) = y;
    F(float, o, base + 0x18) = -F(float, o, base);
    F(float, o, base + 0x1c) = -F(float, o, base + 4);
    F(float, o, base + 0x20) = F(float, o, base + 8);
    F(float, o, base + 0x24) = F(float, o, base);
    F(float, o, base + 0x2c) = F(float, o, base + 8);
    F(float, o, base + 0x28) = -F(float, o, base + 4);
}
extern "C" void fn_802706B4(char* o, void* arg, float A, float B, float C, float D, float E, float G)
{
    float z = lbl_80383164[0];
    float f26 = E * lbl_80383160[0];
    float f28 = lbl_80406F70[0];
    f26 = f26 * lbl_80406F88[0];
    F(float, o, 8) = lbl_80383168[0];
    F(float, o, 0) = z;
    F(float, o, 4) = z;
    float f27 = f28 - f26;
    F(float, o, 0xc) = A;
    F(float, o, 0x10) = z;
    F(float, o, 0x18) = lbl_8038316C[0];
    F(float, o, 0x14) = z;
    F(float, o, 0x1c) = -B;
    float s = fn_8018D424(f27);
    float c = fn_8018D25C(f27);
    F(float, o, 0x20) = z;
    F(float, o, 0x28) = c;
    F(float, o, 0x24) = s;
    F(float, o, 0x2c) = z;
    F(float, o, 0x30) = z;
    F(float, o, 0x38) = F(float, o, 0x28);
    F(float, o, 0x34) = -F(float, o, 0x24);
    F(float, o, 0x3c) = z;
    float t0 = fn_8018D500(f26) * G;
    f27 = fn_8018D04C(t0);
    f28 = f28 - f27;
    float s2 = fn_8018D424(f28);
    float c2 = fn_8018D25C(f28);
    F(float, o, 0x40) = s2;
    F(float, o, 0x48) = c2;
    F(float, o, 0x44) = z;
    F(float, o, 0x4c) = z;
    F(float, o, 0x50) = -F(float, o, 0x40);
    F(float, o, 0x58) = F(float, o, 0x48);
    F(float, o, 0x54) = z;
    F(float, o, 0x5c) = z;
    fn_802709EC(o, C, D, arg);
    float t = fn_8018D500(f26);
    float t2 = fn_8018D500(f27);
    A = -A;
    Corners(o, 0x100, t2 * A, t * A, A);
    int r7 = 1;
    if (F(int, o, 0x1c0) != 0)
        r7 = 6;
    float d = *(F32*)(o + 0xc + r7 * 16);
    Corners(o, 0x130, t2 * d, t * d, d);
    float k4 = lbl_80383170[0];
    Corners(o, 0x160, t2 * k4, t * k4, k4);
}
