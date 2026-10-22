#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038A878[];
extern const F32 lbl_8038A888[];
extern const F32 lbl_8038A88C[];
extern const F32 lbl_8038A890[];
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8000FBA0(F32*, F32*);  // out a1=16 in a2=16
int fn_8020E6CC(F32*, F32*);  // in a1=16 out a2=16
int fn_802FD2C8(void*, int, void*, void*, int, int);
unsigned fn_80190E70(const char*);
char* fn_80190DEC(char*, const char*);
}
static inline void Mul4(F32* C, const F32* X, const F32* Y, float zero, float one)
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
static inline void Id4(F32* M, float zero, float one)
{
    for (int i = 0; i < 16; i++)
        M[i] = zero;
    M[0] = one;
    M[5] = one;
    M[10] = one;
    M[15] = one;
}
extern "C" int fn_802FD370(char* o, char* src, const char* name)
{
    float one = lbl_8038A878[0];
    float zero = lbl_8038A890[0];
    float a = F(float, src, 4);
    F(float, o, 0x15c) = a;
    float b = F(float, src, 8);
    F(float, o, 0x160) = b;
    F(float, o, 0x164) = one / a;
    F(float, o, 0x168) = one / b;
    F(Vec3f, o, 0x16c) = F(Vec3f, src, 0x410);
    float ang = F(float, src, 0x41c);
    F(float, o, 0x178) = ang;
    float ha = a * lbl_8038A888[0];
    float hb = b * lbl_8038A888[0];
    F(float, o, 0x14c) = (-F(float, src, 0x30)) * a;
    F(float, o, 0x150) = (-F(float, src, 0x34)) * b;
    F(float, o, 0x28c) = F(float, src, 0x1c);
    F(float, o, 0x290) = F(float, src, 0x20);
    float fb0 = (float)F(unsigned char, src, 0x40c) * ha;
    float fb1 = (float)F(unsigned char, src, 0x40d) * hb;
    Vec3f V14(fb0, lbl_8038A88C[0], fb1);
    Vec3f V8(-V14.x, -V14.y, -V14.z);
    float sa = fn_8018D424(ang);
    float ca = fn_8018D25C(ang);
    F32* R = (F32*)(o + 0x40);
    R[0] = ca;
    R[8] = ca;
    R[7] = zero;
    R[1] = zero;
    R[2] = -sa;
    R[3] = zero;
    R[5] = zero;
    R[4] = one;
    R[6] = sa;
    float rz = V14.z * ca;
    rz = V14.x * -sa + rz;
    float rx = V14.z * sa;
    rx = V14.x * ca + rx;
    Vec3f pos = F(Vec3f, o, 0x16c);
    Vec3f P64(pos.x + rx, pos.y, pos.z + rz);
    F(Vec3f, o, 0x64) = P64;
    F(Vec3f, o, 0x1c) = V8;
    F(Vec3f, o, 0x28) = V14;
    F(float, o, 0x34) = F(Vec3f, o, 0x28).Length();
    F(Vec3f, o, 0x74) = F(Vec3f, o, 0x1c);
    F(Vec3f, o, 0x80) = F(Vec3f, o, 0x28);
    F(float, o, 0x8c) = F(float, o, 0x34);
    for (int i = 0; i < 9; i++)
        F(float, o, 0x98 + i * 4) = R[i];
    F(Vec3f, o, 0xbc) = F(Vec3f, o, 0x64);
    F(int, o, 0x29c) = 0;
    F(float, o, 0x114) = F(float, src, 0x82c);
    F(float, o, 0x118) = F(float, src, 0x830);
    F(float, o, 0x11c) = F(float, src, 0x834);
    F(float, o, 0x120) = F(float, src, 0x838);
    F(float, o, 0x124) = F(float, src, 0x83c);
    F(float, o, 0x128) = F(float, src, 0x840);
    F(float, o, 0x12c) = F(float, src, 0x844);
    F(float, o, 0x130) = F(float, src, 0x84c);
    F(float, o, 0x134) = F(float, src, 0x848);
    for (int i = 0; i < 3; i++) {
        float s = F(float, o, 0x114) + F(float, o, 0x118);
        s = s + F(float, o, 0x11c);
        s = s + one;
        F(float, o, 0xf8 + i * 12) = -s;
    }
    F32* A = (F32*)(o + 0x23c);
    F32* B = (F32*)(o + 0x1bc);
    Id4(A, zero, one);
    float D[16];
    for (int i = 0; i < 16; i++)
        D[i] = zero;
    D[0] = a;
    D[5] = one;
    D[10] = b;
    D[15] = one;
    float E[16];
    Mul4(E, A, D, zero, one);
    fn_8000FBA0(A, E);
    float s1 = fn_8018D424(F(float, o, 0x178));
    float c1 = fn_8018D25C(F(float, o, 0x178));
    float Ry[16];
    Id4(Ry, zero, one);
    Ry[0] = c1;
    Ry[2] = -s1;
    Ry[8] = s1;
    Ry[10] = c1;
    float P1[16];
    Mul4(P1, A, Ry, zero, one);
    fn_8000FBA0(A, P1);
    F(Vec3f, A, 0x30) = F(Vec3f, o, 0x16c);
    Id4(B, zero, one);
    float s2 = fn_8018D424(F(float, o, 0x178));
    float c2 = fn_8018D25C(F(float, o, 0x178));
    Id4(Ry, zero, one);
    Ry[0] = c2;
    Ry[2] = -s2;
    Ry[8] = s2;
    Ry[10] = c2;
    Mul4(P1, B, Ry, zero, one);
    fn_8000FBA0(B, P1);
    F(Vec3f, B, 0x30) = F(Vec3f, o, 0x16c);
    fn_8020E6CC(A, (F32*)(o + 0x1fc));
    fn_8020E6CC(B, (F32*)(o + 0x17c));
    int ok = 1;
    for (int i = 0; i < F(unsigned char, src, 0x40c); i++) {
        int m = F(unsigned char, src, 0x40d);
        unsigned char* p = (unsigned char*)(src + 0x420 + i * 0x64);
        for (int j = 0; j < m; j++) {
            unsigned char c = *p;
            p += 10;
            if (c != 0) {
                int r = 0;
                if (ok) {
                    if (fn_802FD2C8(o, 1, src, (void*)name, i, j) != 0)
                        r = 1;
                }
                m = F(unsigned char, src, 0x40d);
                ok = r;
            }
        }
    }
    F(Vec3f, o, 0x27c) = F(Vec3f, src, 0x850);
    F(float, o, 0x288) = F(float, src, 0x85c);
    unsigned len = fn_80190E70(name);
    char* buf = new char[len + 1];
    F(char*, o, 0x2cc) = buf;
    fn_80190DEC(buf, name);
    return 1;
}
