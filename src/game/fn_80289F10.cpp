// ppcdiff-run: PPC_POKE=0x803D6EB8=0x91500000,0x91500000=0x00000200,0x91500084=0x91501000,0x91501000=0x00010200,0x91501084=0x91502000,0x91502000=0x00020200,0x91502084=0x91503000,0x91503000=0x00030200,0x91503084=0x91504000,0x91504000=0x00040200,0x91504084=0x91505000,0x91505000=0x00050200,0x91505084=0x91506000,0x91506000=0x00060200,0x91506084=0x91507000,0x91507000=0x00070200,0x91507084=0x91508000,0x91508000=0x00080200,0x91508084=0x00000000
// ppcdiff-run: PPC_POKE=0x803D6EB8=0x91500000,0x91500000=0x00000240,0x91500084=0x91501000,0x91501000=0x00010240,0x91501084=0x91502000,0x91502000=0x00020240,0x91502084=0x91503000,0x91503000=0x00030240,0x91503084=0x91504000,0x91504000=0x00040240,0x91504084=0x91505000,0x91505000=0x00050240,0x91505084=0x91506000,0x91506000=0x00060240,0x91506084=0x91507000,0x91507000=0x00070240,0x91507084=0x91508000,0x91508000=0x00080240,0x91508084=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0 PPC_POKE=0x803D6EB8=0x91500000,0x91500000=0x00000200,0x91500084=0x91501000,0x91501000=0x00010200,0x91501084=0x91502000,0x91502000=0x00020200,0x91502084=0x91503000,0x91503000=0x00030200,0x91503084=0x91504000,0x91504000=0x00040200,0x91504084=0x91505000,0x91505000=0x00050200,0x91505084=0x91506000,0x91506000=0x00060200,0x91506084=0x91507000,0x91507000=0x00070200,0x91507084=0x91508000,0x91508000=0x00080200,0x91508084=0x00000000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_803D6EB8;
extern const float lbl_80383A70[];
extern const float lbl_80383A74[];
void fn_8000FBA0(float*, float*);
}
// Row-vector point transform by a 4x4 matrix; term order of the original (middle term first).
static inline Vec3f Xf(const float* M, float vx, float vy, float vz)
{
    float x = vy * M[4];
    x = vx * M[0] + x;
    x = vz * M[8] + x;
    float y = vy * M[5];
    y = vx * M[1] + y;
    y = vz * M[9] + y;
    float z = vy * M[6];
    z = vx * M[2] + z;
    z = vz * M[10] + z;
    return Vec3f(x + M[12], y + M[13], z + M[14]);
}
static inline void Mul4(float* C, const float* X, const float* Y, float zero, float one)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float t = X[r * 4 + 1] * Y[4 + c];
            t = X[r * 4] * Y[c] + t;
            C[r * 4 + c] = X[r * 4 + 2] * Y[8 + c] + t;
        }
        C[r * 4 + 3] = zero;
    }
    for (int c = 0; c < 3; c++) {
        float t = X[13] * Y[4 + c];
        t = X[12] * Y[c] + t;
        t = X[14] * Y[8 + c] + t;
        C[12 + c] = t + Y[12 + c];
    }
    C[15] = one;
}
extern "C" void fn_80289F10(float* M, float* M2)
{
    char* n = lbl_803D6EB8;
    if (!n)
        return;
    float zero = lbl_80383A70[0];
    do {
        char* nx = F(char*, n, 0x84);
        unsigned flags = F(unsigned short, n, 2);
        if (flags & 0x200) {
            int type = F(unsigned char, n, 1);
            int raw = (M == 0) || (flags & 0x40);
            if (type != 4) {
                switch (type) {
                case 0:
                    if (raw) {
                        F(Vec3f, n, 0x18) = F(Vec3f, n, 0xc);
                        F(Vec3f, n, 0x48) = F(Vec3f, n, 0x3c);
                    } else {
                        Vec3f a = F(Vec3f, n, 0xc);
                        F(Vec3f, n, 0x18) = Xf(M, a.x, a.y, a.z);
                        if (F(unsigned char, n, 0x58) & 1)
                            F(Vec3f, n, 0x48) = F(Vec3f, n, 0x3c);
                    }
                    break;
                case 1:
                    if (raw)
                        F(Vec3f, n, 0x18) = F(Vec3f, n, 0xc);
                    break;
                case 2:
                case 6:
                case 7:
                    if (raw)
                        F(Vec3f, n, 0x18) = F(Vec3f, n, 0xc);
                    else {
                        Vec3f a = F(Vec3f, n, 0xc);
                        F(Vec3f, n, 0x18) = Xf(M, a.x, a.y, a.z);
                    }
                    break;
                case 3:
                    if (raw) {
                        F(Vec3f, n, 0x48) = F(Vec3f, n, 0xc);
                        F(Vec3f, n, 0x54) = F(Vec3f, n, 0x3c);
                    } else {
                        Vec3f a = F(Vec3f, n, 0xc);
                        F(Vec3f, n, 0x48) = Xf(M, a.x, a.y, a.z);
                    }
                    break;
                case 5: {
                    Vec3f* p = F(Vec3f*, n, 0xc);
                    if (raw)
                        F(Vec3f, n, 0x1c) = *p;
                    else
                        F(Vec3f, n, 0x1c) = Xf(M, p->x, p->y, p->z);
                    break;
                }
                case 8:
                    if (raw) {
                        F(Vec3f, n, 0x18) = F(Vec3f, n, 0xc);
                        char* src = F(char*, n, 0x54) + 0xc;
                        char* dst = F(char*, n, 0x58) + 0xc;
                        for (int i = 0; i < 16; i++)
                            ((int*)dst)[i] = ((int*)src)[i];
                    } else {
                        Vec3f a = F(Vec3f, n, 0xc);
                        F(Vec3f, n, 0x18) = Xf(M, a.x, a.y, a.z);
                        float C[16];
                        Mul4(C, (float*)(F(char*, n, 0x54) + 0xc), M2, zero, lbl_80383A74[0]);
                        fn_8000FBA0((float*)(F(char*, n, 0x58) + 0xc), C);
                    }
                    break;
                default:
                    break;
                }
            }
        }
        n = nx;
    } while (n);
}
