#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037DC94[];
extern const F32 lbl_8037DC98[];
void fn_8000FBA0(F32* dst, F32* src);
}
extern "C" void fn_80209328(char* o)
{
    if (F(int, o, 0x21c)) {
        float zero = lbl_8037DC94[0];
        float one = lbl_8037DC98[0];
        float A[16];
        float D[16];
        F32* M = (F32*)(F(char*, o, 0x80) + 0x10);
        A[0] = F(float, o, 0x2c4);
        A[1] = zero; A[2] = zero; A[3] = zero; A[4] = zero;
        A[5] = F(float, o, 0x2c8);
        A[6] = zero; A[7] = zero; A[8] = zero; A[9] = zero;
        A[10] = F(float, o, 0x2cc);
        A[11] = zero; A[12] = zero; A[13] = zero; A[14] = zero;
        A[15] = one;
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) {
                float t = A[r * 4 + 1] * M[4 + c];
                t = A[r * 4] * M[c] + t;
                D[r * 4 + c] = A[r * 4 + 2] * M[8 + c] + t;
            }
        D[3] = zero; D[7] = zero; D[11] = zero;
        for (int c = 0; c < 3; c++) {
            float t = A[13] * M[4 + c];
            t = A[12] * M[c] + t;
            t = A[14] * M[8 + c] + t;
            D[12 + c] = t + M[12 + c];
        }
        D[15] = one;
        fn_8000FBA0(M, D);
    }
    if (F(int, o, 0x23c)) {
        F32* m = (F32*)(F(char*, o, 0x80) + 0x10);
        Vec3f t(m[12], m[13], m[14]);
        Vec3f v = t;
        if (F(int, o, 0x240)) {
            Vec3f u = F(Vec3f, o, 0x308);
            Vec3f r = u * F(Mtx33, o, 0x40);
            Vec3f s(v.x + r.x, v.y + r.y, v.z + r.z);
            v = s;
        } else {
            Vec3f s(v.x + F(float, o, 0x308), v.y + F(float, o, 0x30c), v.z + F(float, o, 0x310));
            v = s;
        }
        m = (F32*)(F(char*, o, 0x80) + 0x10);
        m[12] = v.x; m[13] = v.y; m[14] = v.z;
    }
}
