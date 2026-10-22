#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+8=0,a1+0xc=0
// ppcdiff-run: PPC_POKE=a1+8=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=2 PPC_AFTER=fn_801FB248:a1+0x68=7 PPC_RET=fn_801FB248=0 PPC_POKE=a1+0x8c=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1 PPC_AFTER=fn_801FB248:a1+0x68=3 PPC_RET=fn_801FB248=0 PPC_POKE=a1+0x8c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=0 PPC_AFTER=fn_801FB248:a1+0x68=7 PPC_POKE=a1+0x8c=1,a1+0x9c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=0 PPC_AFTER=fn_801FB248:a1+0x68=4 PPC_POKE=a1+0x8c=1,a1+0x9c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=1 PPC_AFTER=fn_801FB248:a1+0x68=2 PPC_POKE=a1+0x8c=1,a1+0x9c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=0 PPC_AFTER=fn_801FB248:a1+0x68=1 PPC_POKE=a1+0x8c=1,a1+0x9c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=1 PPC_AFTER=fn_801FB248:a1+0x68=7 PPC_POKE=a1+0x8c=1,a1+0x9c=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern Vec3f lbl_803D5604;
extern const F32 lbl_8037CE20[];
extern const F32 lbl_8037CE24[];
extern const F32 lbl_8037CE28[];
extern const F32 lbl_8037CE2C[];
extern const F32 lbl_8037CE30[];
extern const F32 lbl_8037CE34[];
extern const F32 lbl_8037CE38[];
extern const F32 lbl_8037CE3C[];
extern const F32 lbl_8037CE40[];
extern const F32 lbl_8037CE44[];
extern float lbl_80406F68, lbl_80406F6C, lbl_80406F88;
float fn_8018CF54(float);
float fn_8018C24C(float, float);
float fn_801FCC18(void*, float, float);
int fn_801FB248(void*, float, float, int);
void fn_801FBFEC(void*, float, float, int);
}
static inline Vec3f RowM(const Vec3f& u, const F32* M)
{
    float x = u.y * M[3];
    x = u.x * M[0] + x;
    x = u.z * M[6] + x;
    float y = u.y * M[4];
    y = u.x * M[1] + y;
    y = u.z * M[7] + y;
    float z = u.y * M[5];
    z = u.x * M[2] + z;
    z = u.z * M[8] + z;
    return Vec3f(x, y, z);
}
static inline float Wrap(float a)
{
    float pi = lbl_80406F68;
    while (a < -pi)
        a += lbl_80406F6C;
    while (a > pi)
        a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_801FAA04(char* o)
{
    Vec3f v;
    char* A = F(char*, o, 8);
    Vec3f u = F(Vec3f, o, 0x28);
    if (A) {
        Vec3f w = RowM(u, (F32*)(A + 0x40));
        Vec3f B = F(Vec3f, A, 0x34);
        v = Vec3f(B.x + w.x, B.y + w.y, B.z + w.z);
    } else if (F(char*, o, 0xc)) {
        Vec3f B = *F(Vec3f*, o, 0xc);
        v = Vec3f(B.x + u.x, B.y + u.y, B.z + u.z);
    } else {
        Vec3f B = F(Vec3f, o, 0x1c);
        v = Vec3f(B.x + u.x, B.y + u.y, B.z + u.z);
    }
    lbl_803D5604 = v;
    A = F(char*, o, 8);
    if (A && F(int, o, 0x9c) != 0) {
        Vec3f* Q = (Vec3f*)(A + 0x64);
        if (Q->x * Q->x + Q->z * Q->z > lbl_8037CE20[0]) {
            v = *Q;
            v.y = lbl_8037CE24[0];
            char* P = F(char*, o, 0);
            Vec3f d(F(float, P, 0x34) - lbl_803D5604.x, F(float, P, 0x38) - lbl_803D5604.y, F(float, P, 0x3c) - lbl_803D5604.z);
            float len = fn_8018CF54(d.x * d.x + d.z * d.z);
            float t = len / F(float, P, 0x4dc);
            float s = lbl_8037CE28[0];
            if (!(t >= s))
                s = t;
            Vec3f vs(v.x * s, v.y * s, v.z * s);
            Vec3f nG(lbl_803D5604.x + vs.x, lbl_803D5604.y + vs.y, lbl_803D5604.z + vs.z);
            lbl_803D5604 = nG;
            v = nG;
        }
    }
    if (F(int, o, 0x8c) != 0) {
        char* P = F(char*, o, 0);
        Vec3f d(F(float, P, 0x34) - lbl_803D5604.x, F(float, P, 0x38) - lbl_803D5604.y, F(float, P, 0x3c) - lbl_803D5604.z);
        v = d;
        float sq = d.x * d.x + d.z * d.z;
        if (sq > lbl_8037CE20[0]) {
            float len = fn_8018CF54(sq);
            float f30 = fn_801FCC18(P, len, F(float, o, 0x34));
            F(int, o, 0x68) = 0;
            F(int, o, 0x6c) = 0;
            float f31;
            float dz = lbl_803D5604.z - F(float, P, 0x3c);
            float dx = lbl_803D5604.x - F(float, P, 0x34);
            if (dz == lbl_8037CE24[0]) {
                if (dx == lbl_8037CE24[0])
                    f31 = lbl_8037CE24[0];
                else if (dx > lbl_8037CE24[0])
                    f31 = lbl_80406F68 * lbl_8037CE2C[0];
                else
                    f31 = -lbl_80406F68 * lbl_8037CE2C[0];
            } else {
                f31 = fn_8018C24C(dx, dz);
            }
            fn_801FB248(o, f31, f30, 1);
            if ((F(int, o, 0x68) & 7) != 0) {
                float diff = F(float, P, 0x2a4) - f31;
                if (diff > lbl_8037CE30[0] || !(diff >= lbl_8037CE34[0]))
                    diff = lbl_8037CE24[0];
                diff = Wrap(diff);
                float diff2 = F(float, P, 0x2a4) - f31;
                int r11 = diff <= lbl_8037CE24[0];
                if (diff2 > lbl_8037CE30[0] || !(diff2 >= lbl_8037CE34[0]))
                    diff2 = lbl_8037CE24[0];
                diff2 = Wrap(diff2);
                float f9 = lbl_80406F88;
                if (__builtin_fabsf(diff2) < f9 * lbl_8037CE38[0]) {
                    int m6 = F(int, o, 0x68) & 6;
                    if (m6 == 2)
                        r11 = 1;
                    else if (m6 == 4)
                        r11 = 0;
                }
                float fl[4];
                int in[8];
                if (r11) {
                    float k6 = f9 * lbl_8037CE3C[0];
                    float k7 = f9 * lbl_8037CE40[0];
                    fl[0] = -k6;
                    fl[1] = k6;
                    fl[2] = -k7;
                    fl[3] = k7;
                    in[0] = 0x200; in[1] = 8; in[2] = 0x1000; in[3] = 0x40;
                    in[4] = 0xe00; in[5] = 0x38; in[6] = 0x7000; in[7] = 0x1c0;
                } else {
                    float k6 = f9 * lbl_8037CE3C[0];
                    float k7 = f9 * lbl_8037CE40[0];
                    fl[1] = -k6;
                    fl[3] = -k7;
                    in[0] = 8; in[1] = 0x200; in[2] = 0x40; in[3] = 0x1000;
                    in[4] = 0x38; in[5] = 0xe00; in[6] = 0x1c0; in[7] = 0x7000;
                    fl[0] = k6;
                    fl[2] = k7;
                }
                float last;
                int i = 0;
                int found = 0;
                for (; i <= 3; i++) {
                    if (fn_801FB248(o, f31 + fl[i], f30, in[i]) != 0) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    fn_801FBFEC(o, f31 + fl[i], f30, in[i]);
                    last = fl[i];
                } else {
                    int idx = 2;
                    int ok = 0;
                    for (int j = 0; j < 2; j++) {
                        int e = in[6 + j];
                        if ((F(int, o, 0x68) & e) != e) {
                            fn_801FBFEC(o, f31 + fl[idx], f30, in[idx]);
                            last = fl[idx];
                            ok = 1;
                            break;
                        }
                        idx++;
                    }
                    if (!ok) {
                        fn_801FBFEC(o, f31 + fl[2], f30, in[2]);
                        last = fl[2];
                    }
                }
                F(int, o, 0x94) = last > lbl_8037CE24[0];
                return;
            }
        }
    }
    F(int, o, 0x98) = 0;
    if (F(int, o, 0x90) != 0)
        F(int, o, 0x98) = 1;
    F(int, o, 0x90) = 0;
    char* P = F(char*, o, 0);
    if (F(float, P, 0x4dc) != F(float, o, 0x50))
        F(int, o, 0x98) = 1;
    Vec3f d(lbl_803D5604.x - F(float, o, 0x10), lbl_803D5604.y - F(float, o, 0x14), lbl_803D5604.z - F(float, o, 0x18));
    float n = (d * d).Ref().Sum();
    if (n > lbl_8037CE44[0])
        F(int, o, 0x98) = 1;
    F(Vec3f, o, 0x10) = lbl_803D5604;
}
