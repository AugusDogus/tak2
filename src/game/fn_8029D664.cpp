// ppcdiff-run: PPC_ARGS=a1=0x00000005,a2=0x82000000,f1=1.0 PPC_POKE=0x82000000=4,0x803D6D1C=0x81000000,0x81000090=5,0x81000018=1,0x81000008=0x83000000
// ppcdiff-run: PPC_ARGS=a1=0x00000005,a2=0x82000000,f1=2.0 PPC_POKE=0x82000000=4,0x803D6D1C=0x81000000,0x81000090=5,0x81000018=0
// ppcdiff-run: PPC_ARGS=a1=0x00000005,a2=0x82000000 PPC_POKE=0x82000000=4,0x803D6D1C=0x81000000,0x81000090=5,0x81000018=4
// ppcdiff-run: PPC_ARGS=a1=0x00000005,a2=0x82000000 PPC_POKE=0x82000000=4,0x803D6D1C=0x81000000,0x81000090=5,0x81000018=1,0x81000008=0x82000000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_803D6D1C;
extern const float lbl_80383F28[];
extern const float lbl_80383F2C[];
extern const float lbl_80383F30[];
extern const float lbl_80383F34[];
extern const float lbl_80383F38[];
extern const float lbl_80383F3C[];
extern const float lbl_80383F40[];
extern const float lbl_80406F68[];
extern const float lbl_80406F88[];
extern const float lbl_80406F8C[];
int fn_802B8C74(int i);
int fn_8028BBA0(int, int);
int fn_8028B9C8(void*, int);
void fn_8029E934(void*, int);   // r4 = rec->0x18 on every path (PORT proto_asm 2026-10-06)
float fn_8018D04C(float);
float fn_8018D500(float);
float fn_8018C24C(float, float);
void fn_802706B4(void*, int, float, float, float, float, float, float);
void fn_802BA2C4(int);
void fn_802BA170(void);
void fn_802B96B4(void);
void fn_802B9C4C(float, float, float, float);
float* fn_802BA2CC(int);
void fn_802BA254(void);
}
extern "C" int fn_8029D664(unsigned h, char* obj, float f31)
{
    if (!(F(unsigned, obj, 0) & 4))
        return 0;
    char* rec = lbl_803D6D1C + (h >> 16) * 0x98;
    if (F(unsigned, rec, 0x90) != h)
        return 0;
    int cnt = F(int, rec, 0x18);
    for (int i = 0; i < F(int, rec, 0x18); i++)
        if (F(char*, rec + 8, i * 4) == obj)
            return 1;
    if (cnt == 4)
        return 0;
    F(char*, rec + 8, cnt * 4) = obj;
    F(int, rec + 0x7c, F(int, rec, 0x18) * 4) = 0;
    F(int, rec + 0x1c, F(int, rec, 0x18) * 4) = 0;
    F(int, rec + 0x5c, F(int, rec, 0x18) * 4) = 0;
    F(int, rec + 0x6c, F(int, rec, 0x18) * 4) = 0;
    int a = fn_802B8C74(0);
    F(int, rec + 0x7c, F(int, rec, 0x18) * 4) = a;
    int ok = 0;
    if (F(int, rec + 0x7c, F(int, rec, 0x18) * 4)) {
        int b = fn_8028BBA0(a, F(int, rec, 0x18));
        F(int, rec + 0x1c, F(int, rec, 0x18) * 4) = b;
        if (F(int, rec + 0x1c, F(int, rec, 0x18) * 4)) {
            int c = fn_8028B9C8(rec, F(int, rec, 0x18));
            F(int, rec + 0x5c, F(int, rec, 0x18) * 4) = c;
            if (F(int, rec + 0x5c, F(int, rec, 0x18) * 4)) {
                int d = fn_8028B9C8(rec, F(int, rec, 0x18));
                F(int, rec + 0x6c, F(int, rec, 0x18) * 4) = d;
                if (F(int, rec + 0x6c, F(int, rec, 0x18) * 4))
                    ok = 1;
            }
        }
    }
    if (!ok) {
        fn_8029E934(rec, F(int, rec, 0x18));
        return 0;
    }
    char* R = F(char*, rec, 4);
    float f1 = F(float, R, 0x5c);
    float f29 = lbl_80383F28[0] - f1;
    float f28 = lbl_80383F2C[0];
    float t = f1 + f1;
    t = t * f31;
    t = t * lbl_80383F30[0];
    float f30 = fn_8018D04C(t) * lbl_80406F8C[0];
    fn_802706B4(F(char*, rec + 0x1c, F(int, rec, 0x18) * 4) + 4, 0, f29, f28, lbl_80383F34[0], lbl_80383F34[0], f30, lbl_80383F38[0]);
    Vec3f v(F(float, obj, 4), F(float, obj, 8), F(float, obj, 0xc));
    float len = fn_8018CF54(v.x * v.x + v.z * v.z);
    float ang;
    float zero = lbl_80383F34[0];
    if (len == zero) {
        if (v.y == zero)
            ang = zero;
        else if (v.y > zero)
            ang = lbl_80406F68[0] * lbl_80383F3C[0];
        else
            ang = -lbl_80406F68[0] * lbl_80383F3C[0];
    } else
        ang = fn_8018C24C(v.y, len);
    float lim = lbl_80406F88[0] * lbl_80383F40[0];
    if (!(ang >= lim))
        v.y = len * fn_8018D500(lim);
    float l2 = v.Length();
    float inv = lbl_80383F38[0] / l2;
    Vec3f nv(v.x * inv, v.y * inv, v.z * inv);
    float s2 = lbl_80383F28[0];
    Vec3f sc(nv.x * s2, nv.y * s2, nv.z * s2);
    F(Vec3f, rec + F(int, rec, 0x18) * 0xc, 0x2c) = sc;
    fn_802BA2C4(0);
    fn_802BA170();
    fn_802B96B4();
    fn_802B9C4C(f30, lbl_80383F38[0], f29, f28);
    char* dst = F(char*, rec + 0x5c, F(int, rec, 0x18) * 4);
    float* src = fn_802BA2CC(0);
    for (int i = 0; i < 16; i++)
        F(float, dst, 0xc + i * 4) = src[i];
    fn_802BA254();
    F(int, rec, 0x18) = F(int, rec, 0x18) + 1;
    return 1;
}
