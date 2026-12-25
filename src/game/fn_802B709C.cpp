#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802BA2C4(int a);
void MatrixStack__Push(void);
void MatrixStack__LoadIdentity(void);
void MatrixStack__Perspective(float a, float b, float c, float d);
F32* fn_802BA2CC(int a);
void MatrixStack__Pop(void);
}
struct Q { F32 f0, f4, f8, fc; char a[0x18]; F32 m[16]; S32 v68; };
extern "C" F32* View__ApplyProjection(Q* o)
{
    if (o->v68) {
        fn_802BA2C4(0);
        MatrixStack__Push();
        MatrixStack__LoadIdentity();
        MatrixStack__Perspective(o->f8, o->fc, o->f0, o->f4);
        F32* s = fn_802BA2CC(0);
        F32* d = o->m;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];
        d[5] = s[5];
        d[6] = s[6];
        d[7] = s[7];
        d[8] = s[8];
        d[9] = s[9];
        d[10] = s[10];
        d[11] = s[11];
        d[12] = s[12];
        d[13] = s[13];
        d[14] = s[14];
        d[15] = s[15];
        MatrixStack__Pop();
        o->v68 = 0;
    }
    return o->m;
}
