#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80380A3C[];
extern unsigned lbl_80407058[1];
extern unsigned lbl_80407054[1];
float* fn_802AE24C(char*);
void fn_8024C648(void*, int, int);
void fn_8023F858(void*);
}
static inline Vec3f Xf(const Vec3f& v, const float* m)
{
    return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                 v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                 v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}
extern "C" void fn_8024FBB0(char* o, Vec3f* pts, int arg)
{
    int i;
    float K = lbl_80380A3C[0];
    for (i = 0; i < F(int, o, 8); i++, pts++) {
        char* E = F(char*, o, 0x3c) + i * 0x6c;
        char* I = F(char*, o, 0xc) + i * 0x34;
        unsigned fl = F(unsigned, E, 4);
        int cond = 0;
        if ((fl & lbl_80407058[0]) == 0)
            if (fl & lbl_80407054[0])
                cond = 1;
        if (cond) {
            F(float, E, 0x58) = K;
            if (F(char*, F(char*, o, 0x3c) + i * 0x6c, 8)) {
                float* W = fn_802AE24C(F(char*, F(char*, o, 0x3c) + i * 0x6c, 8));
                Vec3f p = Xf(F(Vec3f, F(char*, o, 0x3c) + i * 0x6c, 0xc), W);
                Vec3f r = Xf(p, F(float*, o, 0x10));
                F(Vec3f, I, 0x28) = r;
            } else
                F(Vec3f, I, 0x28) = F(Vec3f, E, 0xc);
        } else {
            F(float, E, 0x58) = F(float, E, 0x54);
            F(Vec3f, I, 0x28) = *pts;
        }
    }
    F(int, o, 0xf4) = 0;
    fn_8024C648(o, 0, arg);
    for (i = 0; i < F(int, o, 8); i++) {
        char* I = F(char*, o, 0xc) + i * 0x34;
        char* E = F(char*, o, 0x3c) + i * 0x6c;
        F(Vec3f, E, 0x18) = F(Vec3f, I, 0x28);
        F(Vec3f, F(char*, o, 0x3c) + i * 0x6c, 0x3c) = F(Vec3f, F(char*, o, 0x3c) + i * 0x6c, 0x18);
        F(Vec3f, F(char*, o, 0x3c) + i * 0x6c, 0x30) = F(Vec3f, F(char*, o, 0x3c) + i * 0x6c, 0x3c);
        F(Vec3f, F(char*, o, 0x3c) + i * 0x6c, 0x24) = Vec3f(K, K, K);
    }
    fn_8023F858(o);
}
