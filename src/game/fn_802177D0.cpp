#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pad { VS8(a) VS2(b) virtual char* Get(int idx); };
extern "C" {
extern GP(Pad) lbl_804055C4;
extern const F32 lbl_8037F238[];
extern const F32 lbl_8037F23C[];
extern const F32 lbl_8037F240[];
extern const F32 lbl_803D5278[];
extern char lbl_803D6148[];
void fn_80217BAC(void*, Vec3f*);  // out a2=3
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8021428C(Vec3f*, Vec3f*, void*, void*);  // in a1=3 a2=3
}
extern "C" void fn_802177D0(char* o, void* arg)
{
    if (F(int, o, 0x38) != -1) {
        char* P = lbl_804055C4->Get(F(int, o, 0x38));
        float v1, v2;
        if (F(int, P, 0xdc))
            v1 = F(float, P, 0xa4);
        else
            v1 = lbl_8037F238[0];
        if (F(int, P, 0xdc))
            v2 = F(float, P, 0xa8);
        else
            v2 = lbl_8037F238[0];
        float dt = lbl_803D5278[0];
        F(float, o, 0x28) = v2 * dt + F(float, o, 0x28);
        if (F(float, o, 0x28) < F(float, o, 0x2c))
            F(float, o, 0x28) = F(float, o, 0x2c);
        if (F(float, o, 0x28) > F(float, o, 0x30))
            F(float, o, 0x28) = F(float, o, 0x30);
        F(float, o, 0x24) = v1 * dt + F(float, o, 0x24);
    }
    Vec3f p;
    fn_80217BAC(o, &p);
    float pitch = -F(float, o, 0x28);
    float s1 = fn_8018D424(pitch);
    float c1 = fn_8018D25C(pitch);
    float one = lbl_8037F23C[0];
    float zero = lbl_8037F238[0];
    float A[9] = { one, zero, zero, zero, c1, s1, zero, -s1, c1 };
    float yaw = F(float, o, 0x24);
    float s2 = fn_8018D424(yaw);
    float c2 = fn_8018D25C(yaw);
    float B[9] = { c2, zero, -s2, zero, one, zero, s2, zero, c2 };
    float C[9];
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            C[r * 3 + c] = A[r * 3] * B[c] + A[r * 3 + 1] * B[3 + c] + A[r * 3 + 2] * B[6 + c];
    Vec3f V = F(Vec3f, o, 0x3c);
    float K = lbl_8037F240[0];
    Vec3f W(V.x * C[0] + V.y * C[3] + V.z * C[6], V.x * C[1] + V.y * C[4] + V.z * C[7], V.x * C[2] + V.y * C[5] + V.z * C[8]);
    Vec3f S(W.x * K, W.y * K, W.z * K);
    Vec3f q(p.x + S.x, p.y + S.y, p.z + S.z);
    fn_8021428C(&q, &p, lbl_803D6148, arg);
    F(Vec3f, o, 0x48) = q;
    F(Vec3f, o, 0x54) = p;
}
