#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802595E4(void*, Vec3f*, Vec3f*, int);  // in a2=3 a3=3
}
static inline void Union(Vec3f* bmin, Vec3f* bmax, char* n)
{
    float lx = F(float, n, 0x1c);
    float x = lx;
    if (!(bmin->x >= lx))
        x = bmin->x;
    float ly = F(float, n, 0x20);
    float y = ly;
    if (!(bmin->y >= ly))
        y = bmin->y;
    float lz = F(float, n, 0x24);
    float z = lz;
    if (!(bmin->z >= lz))
        z = bmin->z;
    Vec3f a(x, y, z);
    *bmin = a;
    float hx = F(float, n, 0x28);
    float x2 = hx;
    if (!(bmax->x <= hx))
        x2 = bmax->x;
    float hy = F(float, n, 0x2c);
    float y2 = hy;
    if (!(bmax->y <= hy))
        y2 = bmax->y;
    float hz = F(float, n, 0x30);
    float z2 = hz;
    if (!(bmax->z <= hz))
        z2 = bmax->z;
    Vec3f b(x2, y2, z2);
    *bmax = b;
}
extern "C" void fn_80239E6C(char* o, Vec3f* bmin, Vec3f* bmax, int flag)
{
    char* n = F(char*, o, 0);
    if (!n)
        return;
    if (F(void*, n, 0)) {
        fn_802595E4(F(void*, n, 0), bmin, bmax, flag);
        flag = 1;
    }
    if (flag)
        Union(bmin, bmax, n);
    else {
        *bmin = F(Vec3f, n, 0x1c);
        *bmax = F(Vec3f, n, 0x28);
    }
    for (char* p = F(char*, F(char*, o, 0), 0x17c); p; p = F(char*, p, 0x17c)) {
        if (F(void*, p, 0))
            fn_802595E4(F(void*, p, 0), bmin, bmax, 1);
        Union(bmin, bmax, p);
    }
}
