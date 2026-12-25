#include "port/types.h"
#include "game/vtab.h"
struct O {
    char a[0x2c];
    VS8(a) VS2(b)
    virtual void s10(float x, float y);
    VS3(c)
    virtual void s14(float x, float y);
};
extern "C" void UiAnimator__SetHoldRange(O* o, float a, float b, float c)
{
    o->s14(a, b);
    o->s10(a, c);
    o->s10(b, c);
}
