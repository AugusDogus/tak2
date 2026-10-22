#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_80406F88[1];
extern const float lbl_8037F1E8[], lbl_8037F1EC[];
extern char lbl_803D6148[];
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8000FBA0(void*, void*);  // out a1=16
void fn_8021428C(void*, void*, void*, void*);
}
extern "C" void fn_802170AC(char* o, void* arg)
{
    PORT_TEMP0(F32, M1[16]);   // passed by address to guest code (guest stack on the host)
    PORT_TEMP0(F32, M2[16]);
    PORT_TEMP0(F32, P[16]);
    float a = F(float, o, 0x1c) * lbl_80406F88[0];
    float sa = fn_8018D424(a);
    float ca = fn_8018D25C(a);
    float one = lbl_8037F1E8[0];
    float z = lbl_8037F1EC[0];
    float b = F(float, o, 0x20) * lbl_80406F88[0];
    for (int i = 0; i < 16; i++)
        M1[i] = z;
    M1[0] = one;
    M1[9] = -sa;
    M1[10] = ca;
    M1[5] = ca;
    M1[6] = sa;
    M1[15] = one;
    float sb = fn_8018D424(b);
    float cb = fn_8018D25C(b);
    for (int i = 0; i < 16; i++)
        M2[i] = z;
    M2[0] = cb;
    M2[2] = -sb;
    M2[10] = cb;
    M2[8] = sb;
    M2[5] = one;
    M2[15] = one;
    P[0] = M1[2] * sb + M1[0] * cb;
    P[1] = M1[1];
    P[2] = M1[2] * cb + M1[0] * -sb;
    P[3] = z;
    P[4] = M1[6] * sb + M1[4] * cb;
    P[5] = M1[5];
    P[6] = M1[6] * cb + M1[4] * -sb;
    P[7] = z;
    P[8] = M1[10] * sb + M1[8] * cb;
    P[9] = M1[9];
    P[10] = M1[10] * cb + M1[8] * -sb;
    P[11] = z;
    P[12] = M1[14] * sb + M1[12] * cb;
    P[13] = M1[13];
    P[14] = M1[14] * cb + M1[12] * -sb;
    P[15] = one;
    fn_8000FBA0(M1, P);
    Vec3f v(z, z, one);
    Vec3f p(v.x * M1[0] + v.y * M1[4] + v.z * M1[8] + M1[12],
            v.x * M1[1] + v.y * M1[5] + v.z * M1[9] + M1[13],
            v.x * M1[2] + v.y * M1[6] + v.z * M1[10] + M1[14]);
    Vec3f& base = F(Vec3f, o, 0x10);
    Vec3f q(p.x + base.x, p.y + base.y, p.z + base.z);
    fn_8021428C(&base, &q, lbl_803D6148, arg);
}
