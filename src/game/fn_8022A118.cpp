#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8022A744(void*, Vec3f*, Vec3f*, int, int);  // in a2=3 a3=3
}
extern "C" void fn_8022A118(char* a, char* m, F32* ext, int r6, int r7)
{
    Vec3f X = F(Vec3f, m, 0);
    Vec3f Y = F(Vec3f, m, 0x10);
    Vec3f Z = F(Vec3f, m, 0x20);
    X = X * ext[0];
    Y = Y * ext[1];
    Z = Z * ext[2];
    Vec3f C = F(Vec3f, m, 0x30);
    Vec3f t;
    Vec3f p;
    t = C + Y;
    p = t + Z;
    fn_8022A744(a, &p, &X, r6, r7);
    p = t - Z;
    fn_8022A744(a, &p, &X, r6, r7);
    t = C - Y;
    p = t + Z;
    fn_8022A744(a, &p, &X, r6, r7);
    p = t - Z;
    fn_8022A744(a, &p, &X, r6, r7);
    t = C + X;
    p = t + Z;
    fn_8022A744(a, &p, &Y, r6, r7);
    p = t - Z;
    fn_8022A744(a, &p, &Y, r6, r7);
    p = t + Y;
    fn_8022A744(a, &p, &Z, r6, r7);
    p = t - Y;
    fn_8022A744(a, &p, &Z, r6, r7);
    t = C - X;
    p = t + Z;
    fn_8022A744(a, &p, &Y, r6, r7);
    p = t - Z;
    fn_8022A744(a, &p, &Y, r6, r7);
    p = t + Y;
    fn_8022A744(a, &p, &Z, r6, r7);
    p = t - Y;
    fn_8022A744(a, &p, &Z, r6, r7);
}
