#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS8(f8)
    VS8(f9)
    VS8(f10)
    VS8(f11)
    VS6(f12)
    virtual void s102(float f);
    virtual void s103(float f);
};
struct O : Ov { char z[0x18]; S32 v1b4; };
extern "C" int fn_802C792C(void);
extern "C" void fn_802D94B0(O* o, int p, float a, float b)
{
    o->v1b4 = p;
    if (p == 0) o->v1b4 = fn_802C792C();
    o->s102(a);
    o->s103(b);
}
