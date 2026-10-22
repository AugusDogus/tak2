#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80384318[], lbl_8038431C[], lbl_80384320[];
void fn_8000FBA0(void*, void*);  // out a1=16
}
extern "C" void fn_802AD530(char* o)
{
    float a = (float)(int)F(unsigned char, o, 0xdc) * lbl_80384318[0];
    float z = lbl_8038431C[0];
    float M[16];
    M[0] = a;
    M[5] = a;
    M[10] = a;
    M[1] = z; M[2] = z; M[3] = z; M[4] = z; M[6] = z; M[7] = z; M[8] = z; M[9] = z;
    M[11] = z; M[12] = z; M[13] = z; M[14] = z;
    M[15] = lbl_80384320[0];
    char* par = F(char*, o, 0xd8);
    Vec3f v(F(float, par, 0x30), F(float, par, 0x34), F(float, par, 0x38));
    Vec3f w = v;
    Vec3f t(w.x * a, w.y * a, w.z * a);
    Vec3f u(w.x - t.x, w.y - t.y, w.z - t.z);
    M[12] = u.x;
    M[13] = u.y;
    M[14] = u.z;
    F32* O = (F32*)o;
    float P[16];
    for (int i = 0; i < 3; i++) {
        P[i * 4 + 0] = M[i * 4] * O[0] + M[i * 4 + 1] * O[4] + M[i * 4 + 2] * O[8];
        P[i * 4 + 1] = M[i * 4] * O[1] + M[i * 4 + 1] * O[5] + M[i * 4 + 2] * O[9];
        P[i * 4 + 2] = M[i * 4] * O[2] + M[i * 4 + 1] * O[6] + M[i * 4 + 2] * O[10];
        P[i * 4 + 3] = z;
    }
    P[12] = M[12] * O[0] + M[13] * O[4] + M[14] * O[8] + O[12];
    P[13] = M[12] * O[1] + M[13] * O[5] + M[14] * O[9] + O[13];
    P[14] = M[12] * O[2] + M[13] * O[6] + M[14] * O[10] + O[14];
    P[15] = lbl_80384320[0];
    fn_8000FBA0(o, P);
    F(int, F(char*, o, 0xd0), 0x18) = 1;
}
