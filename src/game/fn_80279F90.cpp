#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_803833C0[];
char* fn_802AE24C(char*);
void fn_8027B60C(void*, void*, int);
}
static inline Vec3f Xf(const Vec3f& v, const F32* m)
{
    return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                 v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                 v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}
extern "C" void fn_80279F90(char* o)
{
    unsigned i = 0;
    int vo = 0;
    int eo = 0;
    while (i < F(unsigned short, F(char*, o, 4), 0x28)) {
        char* e = F(char*, o, 0xc) + eo;
        char* P = F(char*, e, 0);
        char* Q = F(char*, F(char*, P, 0), 0);
        int idx = F(int, P, 4);
        int n24 = F(int, Q, 0x24);
        char* base = F(char*, Q, 0x2c);
        int off = idx * n24;
        char* dest = base + off;
        char* src = e + 0x20;
        if (F(char*, e, 0x20)) {
            char* vp = F(char*, F(char*, o, 4), 4);
            char* W = fn_802AE24C(F(char*, e, 0x20));
            Vec3f w = Xf(F(Vec3f, vp, vo), (F32*)W);
            Vec3f r = Xf(w, (F32*)(F(char*, o, 8) + 0x10));
            F(Vec3f, base, off) = r;
        } else {
            char* vp = F(char*, F(char*, o, 4), 4);
            Vec3f r = Xf(F(Vec3f, vp, vo), (F32*)(F(char*, o, 8) + 0x10));
            F(Vec3f, base, off) = r;
            char* ee = F(char*, o, 0xc) + eo;
            float z = lbl_803833C0[0];
            F(float, ee, 0x10) = z;
            F(float, ee, 0x18) = z;
            F(float, ee, 0x14) = z;
        }
        fn_8027B60C(o, dest, i != 0);
        i++;
        vo += 0x1c;
        eo += 0x24;
    }
}
