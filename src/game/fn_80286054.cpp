#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383968[];
extern const F32 lbl_8038396C[];
char* fn_8028435C(void*);
Vec3f fn_8023BF5C(void*, int);
Vec3f fn_8023BE98(void*, int);
void fn_8000FBA0(F32*, F32*);
int fn_8020E6CC(F32*, F32*);  // in a1=16 out a2=16
int fn_80293088(void*, void*, void*, int, int, int, int, int, int);
void fn_8028734C(void*);
}
extern "C" int fn_80286054(void* o, char* obj, char* b, float f, float t)
{
    char* n = fn_8028435C(o);
    if (!n)
        return 0;
    Vec3f p0 = fn_8023BF5C(obj, F(unsigned char, b, 0xde));
    Vec3f p1 = fn_8023BE98(obj, F(unsigned char, b, 0xde));
    Vec3f d(p1.x - p0.x, p1.y - p0.y, p1.z - p0.z);
    Vec3f s(d.x * t, d.y * t, d.z * t);
    Vec3f L(p0.x + s.x, p0.y + s.y, p0.z + s.z);
    F(Vec3f, n, 0x10) = L;
    F(char*, n, 0x34) = b;
    const F32* M = (const F32*)(F(char*, obj, 0x80) + 0x10);
    const F32* B = (const F32*)b;
    float C[16];
    float D1[16];
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) {
            float x = B[r * 4 + 1] * M[4 + c];
            x = B[r * 4] * M[c] + x;
            C[r * 4 + c] = B[r * 4 + 2] * M[8 + c] + x;
        }
    float zero = lbl_80383968[0];
    float one = lbl_8038396C[0];
    C[3] = zero; C[7] = zero; C[11] = zero;
    for (int c = 0; c < 3; c++) {
        float x = B[13] * M[4 + c];
        x = B[12] * M[c] + x;
        x = B[14] * M[8 + c] + x;
        C[12 + c] = x + M[12 + c];
    }
    C[15] = one;
    fn_8000FBA0(D1, C);
    if (fn_8020E6CC(D1, C)) {
        for (int i = 0; i < 16; i++)
            D1[i] = C[i];
    }
    Vec3f v = F(Vec3f, n, 0x10);
    volatile float wxt = v.y * D1[4];
    float wx = v.x * D1[0] + wxt;
    wx = v.z * D1[8] + wx;
    volatile float wyt = v.y * D1[5];
    float wy = v.x * D1[1] + wyt;
    wy = v.z * D1[9] + wy;
    volatile float wzt = v.y * D1[6];
    float wz = v.x * D1[2] + wzt;
    wz = v.z * D1[10] + wz;
    Vec3f W(wx + D1[12], wy + D1[13], wz + D1[14]);
    F(Vec3f, n, 0x1c) = W;
    int r = fn_80293088(o, n + 0x10, obj + 0x64, 0, 0, 0, 0, 0, -1);
    F(int, n, 0x4c) = r;
    if (r) {
        F(char*, n, 8) = obj;
        F(short, n, 0x38) = 2;
        F(float, n, 0xc) = f;
        return F(int, n, 0);
    }
    fn_8028734C(n);
    return 0;
}
