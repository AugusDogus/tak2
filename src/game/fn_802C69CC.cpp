#include "port/types.h"
#include "game/vtab.h"
struct O {
    char a[0x10];
    U8 b10;
    S8 b11;
    U8 b12;
    U8 b13;
    S32 v14;
    S32 v18;
    S32 v1c;
    S32 v20;
    S32 v24;
    S32 v28;
    VS8(a) VS2(b)
    virtual void s10(float x, float y);
    VS3(c)
    virtual void s14(float x, float y);
    virtual void s15();
};
extern "C" void fn_802C69CC(O* o)
{
    o->s15();
    int z = 0;
    unsigned char zz = 0;
    int four = 4;
    o->v28 = z;
    o->b10 = four;
    o->b13 = zz;
    o->b12 = zz;
    o->v14 = z;
    o->v18 = z;
    o->v20 = z;
    o->v24 = z;
}
