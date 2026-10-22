#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim { VS5(a) virtual void Go(void*); };
extern "C" {
extern const F32 lbl_8038A0B8[];
extern const F32 lbl_8038A0BC[];
extern const F32 lbl_8038A0C8[];
void* fn_801BA0CC(int, int);
void fn_801BD8DC(void*, void*, void*, int);
Vec3f fn_8026FCB8(void*);
void fn_8026FF48(void*, void*, void*);
float fn_8018CF54(float);
}
extern "C" int fn_802E4618(char* o, int p1, int p2)
{
    F(void*, o, 0x8c) = fn_801BA0CC(0xb0, 8);
    F(void*, o, 0xcc) = fn_801BA0CC(0x40, 8);
    float zero = lbl_8038A0B8[0];
    F(float, o, 0x14) = zero;
    F(float, o, 0x1c) = lbl_8038A0BC[0];
    F(float, o, 0x18) = zero;
    float one = lbl_8038A0C8[0];
    F(float, o, 0x20) = (float)F(int, o, 0x94) * F(float, o, 0x9c);
    F(float, o, 0x28) = one;
    F(float, o, 0x24) = (float)F(int, o, 0x98) * F(float, o, 0xa0);
    Vec3f c = fn_8026FCB8(o + 0x14);
    F(Vec3f, o, 4) = c;
    float fx = (float)F(int, o, 0x94) * F(float, o, 0x9c);
    float fy = (float)F(int, o, 0x98) * F(float, o, 0xa0);
    float m = fy;
    if (fx > fy)
        m = fx;
    F(float, o, 0x10) = m;
    fn_801BD8DC(o, F(char*, o, 0x8c), F(char*, o, 0xcc), 1);
    F(unsigned char, F(char*, o, 0x8c), 1) |= 1;
    F(unsigned short, F(char*, o, 0x8c), 2) |= 0x2000;
    if (p1) {
        F(unsigned short, F(char*, o, 0x8c), 2) |= 8;
        F(unsigned char, F(char*, o, 0x8c), 1) |= 0x82;
        F(unsigned short, F(char*, o, 0x8c), 2) |= 0x400;
    }
    if (!p2)
        F(unsigned short, F(char*, o, 0x8c), 2) |= 1;
    if (F(int, o, 0xd0) == 0)
        F(unsigned short, F(char*, o, 0x8c), 2) |= 0x80;
    F32* M = (F32*)(F(char*, o, 0x8c) + 0x10);
    M[0] = one;
    M[15] = one;
    M[1] = zero; M[2] = zero; M[3] = zero; M[4] = zero;
    M[5] = one;
    M[6] = zero; M[7] = zero; M[8] = zero; M[9] = zero;
    M[10] = one;
    M[11] = zero; M[12] = zero; M[13] = zero; M[14] = zero;
    char* e = F(char*, o, 0x8c);
    if (F(unsigned char, e, 1) & 0x20) {
        F(Anim*, e, 0x78)->Go(e);
    } else {
        char* t;
        if (!(F(unsigned short, e, 2) & 4))
            t = F(char*, e, 0x78);
        else {
            char* mm = F(char*, e, 0x78);
            if (!(zero >= F(float, mm, 8)))
                t = F(char*, mm, 0);
            else if (!(zero >= F(float, mm, 0xc)))
                t = F(char*, mm, 4);
            else
                t = F(char*, mm, 8);
        }
        if (t) {
            fn_8026FF48(t + 0x14, e + 0x60, e + 0x10);
            Vec3f c2 = fn_8026FCB8(e + 0x60);
            F(Vec3f, e, 0x50) = c2;
            Vec3f d2(F(float, e, 0x50) - F(float, e, 0x60), F(float, e, 0x54) - F(float, e, 0x64), F(float, e, 0x58) - F(float, e, 0x68));
            Vec3f s2(d2.x * d2.x, d2.y * d2.y, d2.z * d2.z);
            F(float, e, 0x5c) = fn_8018CF54(s2.x + s2.y + s2.z);
        }
    }
    return 1;
}
