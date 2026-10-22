#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80383988[], lbl_8038398C[];
void fn_8000FBA0(void*, void*);  // out a1=16
}
extern "C" int fn_80286FFC(char* o, F32* E, char* out, float t)
{
    F(F32*, out, 0x34) = E;
    char* p = F(char*, (char*)E, 0xd8);
    Vec3f A = F(Vec3f, p, 0x94);
    Vec3f B = F(Vec3f, p, 0xa0);
    Vec3f d(B.x - A.x, B.y - A.y, B.z - A.z);
    Vec3f s(d.x * t, d.y * t, d.z * t);
    Vec3f pt(F(float, p, 0x94) + s.x, F(float, p, 0x98) + s.y, F(float, p, 0x9c) + s.z);
    F(Vec3f, out, 0x1c) = pt;
    F32* M = (F32*)(F(char*, o, 0x80) + 0x10);
    float C[16];
    float z = lbl_80383988[0];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            C[i * 4 + j] = E[i * 4] * M[j] + E[i * 4 + 1] * M[4 + j] + E[i * 4 + 2] * M[8 + j];
        C[i * 4 + 3] = z;
    }
    for (int j = 0; j < 3; j++)
        C[12 + j] = E[12] * M[j] + E[13] * M[4 + j] + E[14] * M[8 + j] + M[12 + j];
    C[15] = lbl_8038398C[0];
    float D[16];
    fn_8000FBA0(D, C);
    Vec3f v = F(Vec3f, out, 0x1c);
    Vec3f r(v.x * D[0] + v.y * D[4] + v.z * D[8] + D[12],
            v.x * D[1] + v.y * D[5] + v.z * D[9] + D[13],
            v.x * D[2] + v.y * D[6] + v.z * D[10] + D[14]);
    F(Vec3f, out, 0x10) = r;
    return 1;
}
