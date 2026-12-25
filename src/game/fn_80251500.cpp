#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int CActor_GetBoneMatrix(void* o, int a, unsigned char* out);
int fn_8023B9D0(void* o, int b);
int fn_8025155C(void* o, int h, int v);
}
// Looks up the byte value and, when found, applies it through the handle; else 0.
extern "C" int fn_80251500(char* o, int a)
{
    unsigned char b;
    int r;
    if (CActor_GetBoneMatrix(o, a, &b)) r = fn_8025155C(o, fn_8023B9D0(o, b), 0);
    else r = 0;
    return r;
}
