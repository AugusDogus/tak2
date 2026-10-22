#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D62B4[];
extern char lbl_803D6710[];
extern const F32 lbl_80383AC4[];
char* fn_801BBBB8(void*);
void fn_8028DBDC(void);
void fn_801BBC00(void*, void*);
float fn_8029243C(void*, float);
}
// skip a12 a13 a14 a15
extern "C" void fn_8028D870(int a, int b, Vec3f* p, Vec3f* q, F32* r, Vec3f* s, void* obj, int c,
                            float f1, float f2, float f3, float f4, int st1, int st2, int st3, int st4)
{
    char* G = lbl_803D62B4;
    int old21 = F(int, G, 0x58c);
    int old20 = F(int, G, 0x590);
    F(int, G, 0x590) = 0;
    F(int, G, 0x58c) = 0;
    if (F(int, G, 0x52c) && f2 != lbl_80383AC4[0] && f3 != lbl_80383AC4[0]) {
        char* n = fn_801BBBB8(G + 0x450);
        if (!n) {
            fn_8028DBDC();
            n = fn_801BBBB8(G + 0x450);
        }
        F(int, n, 4) = a;
        F(int, n, 0x4c) = st1;
        F(int, n, 8) = b;
        if (p) {
            F(Vec3f, n, 0xc) = *p;
            F(void*, n, 0x18) = n + 0xc;
        } else
            F(void*, n, 0x18) = p;
        if (q) {
            F(Vec3f, n, 0x1c) = *q;
            F(void*, n, 0x28) = n + 0x1c;
            Vec3f sq(q->x * q->x, q->y * q->y, q->z * q->z);
            if (sq.x + sq.y + sq.z == lbl_80383AC4[0])
                F(void*, n, 0x28) = 0;
        } else
            F(void*, n, 0x28) = q;
        if (r) {
            F(float, n, 0x2c) = *r;
            F(void*, n, 0x30) = n + 0x2c;
        } else
            F(void*, n, 0x30) = r;
        if (s) {
            F(Vec3f, n, 0x34) = *s;
            F(void*, n, 0x40) = n + 0x34;
        } else
            F(void*, n, 0x40) = s;
        F(float, n, 0x44) = f1;
        F(int, n, 0x58) = c;
        if (obj)
            F(float, n, 0x48) = fn_8029243C(obj, f2);
        else
            F(float, n, 0x48) = f2;
        F(float, n, 0x50) = f3;
        F(float, n, 0x54) = f4;
        F(int, n, 0x5c) = old21;
        F(int, n, 0x60) = old20;
        F(int, n, 0x64) = st2;
        F(int, n, 0x68) = st4;
        F(int, n, 0x6c) = st3;
        fn_801BBC00(lbl_803D6710, n);
    }
}
