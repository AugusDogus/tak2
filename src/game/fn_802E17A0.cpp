#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim { VS5(a) virtual void Go(void*); };
extern "C" {
extern const F32 lbl_8038A054[];
void fn_801BCD70(int);
void fn_801BCE44(int);
void fn_8026F9E0(void*);
void fn_8026FA30(void*, void*);
Vec3f fn_8026FCB8(void*);
void fn_8026FF48(void*, void*, void*);
float fn_8018CF54(float);
}
extern "C" void fn_802E17A0(char* o)
{
    fn_801BCD70(0xf);
    fn_8026F9E0(o + 0x14);
    for (int i = 1; i < F(int, o, 0x94) * F(int, o, 0x98); i++)
        fn_8026FA30(o + 0x14, F(char*, o, 0x90) + i * 0xe0 + 0x4c);
    Vec3f c = fn_8026FCB8(o + 0x14);
    F(Vec3f, o, 4) = c;
    Vec3f d(F(float, o, 4) - F(float, o, 0x14), F(float, o, 8) - F(float, o, 0x18), F(float, o, 0xc) - F(float, o, 0x1c));
    Vec3f sq(d.x * d.x, d.y * d.y, d.z * d.z);
    F(float, o, 0x10) = fn_8018CF54(sq.x + sq.y + sq.z);
    char* e = F(char*, o, 0x8c);
    Vec3f v = F(Vec3f, o, 4);
    F32* M = (F32*)(e + 0x10);
    Vec3f r(v.x * M[0] + v.y * M[4] + v.z * M[8] + M[12],
            v.x * M[1] + v.y * M[5] + v.z * M[9] + M[13],
            v.x * M[2] + v.y * M[6] + v.z * M[10] + M[14]);
    F(Vec3f, e, 0x50) = r;
    e = F(char*, o, 0x8c);
    if (F(unsigned char, e, 1) & 0x20) {
        F(Anim*, e, 0x78)->Go(e);
    } else {
        float K = lbl_8038A054[0];
        char* t;
        if (!(F(unsigned short, e, 2) & 4))
            t = F(char*, e, 0x78);
        else {
            char* mm = F(char*, e, 0x78);
            if (!(K >= F(float, mm, 8)))
                t = F(char*, mm, 0);
            else if (!(K >= F(float, mm, 0xc)))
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
    fn_801BCE44(0xf);
}
